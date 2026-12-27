/* Zahnputzzeit. GBA mode 0, one tiled background and 8-bit sprites. */
#include "build/art.h"

typedef unsigned short u16;
typedef unsigned int u32;
#define REG(a) (*(volatile u16 *)(0x04000000 + (a)))
#define BG ((volatile u16*)0x05000000)
#define START 8
enum { READY, RUN, PAUSE, DONE };
/* One tick is 64 CPU cycles. A frame is exactly 280896 cycles. */
enum { FRAME=4389, SECOND=1<<18, AREA=25*SECOND, TOOTH=AREA/4, TOTAL=6*AREA };
typedef struct { u16 y,x,tile,pad; } Object;
static Object oam[128];
static unsigned used;

// Zero means an empty tooth. Each of the five characters has its own ID.
static unsigned char kind[24];
static unsigned rng;
static unsigned pick(unsigned limit) {
    rng ^= rng << 13;
    rng ^= rng >> 17;
    rng ^= rng << 5;
    return rng % limit;
}
static void populate(unsigned wait_frames) {
    // Keep one or more residents in each half of a group and leave a tooth free.
    static const unsigned char layouts[]={5,6,9,10,7,11,13,14};
    rng ^= wait_frames * 0x9e3779b9u;
    if(!rng) rng=0x75b176d1u;
    for(int base=0;base<24;base+=4) {
        unsigned old=0,used_kinds=0;
        for(int j=0;j<4;j++) if(kind[base+j]) old|=1u<<j;
        unsigned n=pick(8);
        if(layouts[n]==old) n=(n+1+pick(7))%8;
        for(int j=0;j<4;j++) {
            int i=base+j;
            unsigned next=0;
            if(layouts[n]&(1u<<j)) {
                // Pick a different character if this tooth is occupied again.
                unsigned blocked=used_kinds|(1u<<kind[i]);
                unsigned choices[5], count=0;
                for(unsigned id=1;id<=5;id++)
                    if(!(blocked&(1u<<id))) choices[count++]=id;
                next=choices[pick(count)];
                used_kinds|=1u<<next;
            }
            kind[i]=next;
        }
    }
}

static void copy(const void *src, unsigned dst, unsigned bytes) {
    volatile u32 *dma=(volatile u32*)0x040000d4;
    dma[0]=(u32)src;
    dma[1]=dst;
    dma[2]=0x80000000 | (bytes/2);
    __asm__ volatile ("nop\n nop" ::: "memory");
}
static void vblank(void) {
    while (REG(6)>=160) {}
    while (REG(6)<160) {}
}
static void init(void) {
    REG(0)=0x80;
    copy(background,0x06000000,sizeof(background));
    copy(sprites,0x06010000,sizeof(sprites));
    copy(palette,0x05000000,sizeof(palette));
    copy(palette,0x05000200,sizeof(palette));
    volatile u16 *map=(volatile u16*)0x0600f800;
    for(int y=0;y<20;y++)
        for(int x=0;x<30;x++) map[y*32+x]=y*30+x;
    REG(8)=0x1f83; // BG0, 256 colors, screen block 31
    REG(0x84)=128;
    REG(0x80)=0x1166;
    REG(0x82)=2;
}
static void blip(int pitch, int sweep, int level) {
    REG(0x60)=sweep;
    REG(0x62)=(level<<12)|0x180;
    REG(0x64)=0x8000|pitch;
}

enum { S8=0, S16=1, S32=2, WIDE=7, FLIPX=1<<12, FLIPY=1<<13 };
static void put(int tile,int x,int y,int size,int flip) {
    Object *obj=oam+used++;
    obj->y=(y&255)|0x2000|((size>>2)<<14);
    obj->x=(x&511)|(size<<14)|flip;
    obj->tile=tile;
}
static void sprite(int tile,int x,int y) {put(tile,x-7,y-7,S16,0);}
static int tri(unsigned frame,int scale) {
    int t=frame & (4*scale-1);
    return t<2*scale ? t-scale : 3*scale-t;
}
static void timer(unsigned ticks) {
    unsigned s=(TOTAL-ticks+SECOND-1)>>18;
    unsigned mins=0, tens=0;
    while(s>=60){s-=60;mins++;}
    while(s>=10){s-=10;tens++;}
    put(GLASS+8*(ticks==TOTAL?4:(ticks>>18)%5),5,4,S16,0);
    put(NUM+8*mins,26,4,S16,0);
    put(NUM+80,36,4,S16,0);
    put(NUM+8*tens,48,4,S16,0);
    put(NUM+8*s,61,4,S16,0);
}
static void button(unsigned n,int y) {
    put(BUTTON+128*n,56,y,WIDE,0);
    put(BUTTON+128*n+64,120,y,WIDE,0);
}
static void sparkle(unsigned t,int x,int y) {
    if(t<30) sprite(SHINE+8*(t<5||t>=25?0:(t<10||t>=20?1:2)),x,y);
}
static void residents(int index,int state,unsigned frame,unsigned sub) {
    for(int i=0;i<24;i++) {
        int x=positions[2*i],y=positions[2*i+1];
        unsigned t=frame+i*37;
        if(i<index || (i==index && sub>=TOOTH-SECOND/2)){
            if(state==DONE && (i==1 || i==2))
                sprite(SMILE,x-1,y-1);
            else sparkle(t&255,x-2,y-2);
            continue;
        }
        if(!kind[i]) continue;
        int pose=(t>>4)&1;
        int wiggle=0;
        if((t&127)>119) pose=2;
        if(i==index && state!=READY){
            if(sub>TOOTH-2*SECOND) pose=2;
            if(sub>TOOTH-SECOND) wiggle=tri(frame,2);
        }
        int small=small_hole[i];
        int flip=i%2?FLIPX:0;
        int bob=tri(t>>1,8)/5;
        put(BUGS+8*(3*(kind[i]-1)+pose),x-7+wiggle,y-12+bob,S16,flip);
        put(HOLE+8*small,x-7,y-4-small,S16,flip);
    }
}
static void scrub(int i,unsigned sub,unsigned frame) {
    int x=positions[2*i],y=positions[2*i+1];
    int down=i>=12? -1:1;
    int right=x<120?1:-1;
    // Glide within a group. At a change of side, start directly on the
    // newly highlighted teeth so the brush never sweeps across other zones.
    if(i%4!=0 && sub<SECOND/2) {
        int f=(sub>>10);
        x+=((positions[2*i-2]-x)*(128-f))>>7;
        y+=((positions[2*i-1]-y)*(128-f))>>7;
    }
    int dx=tri(frame,8)*3/4, dy=tri(frame+4,4)/2;
    // Finish each stroke across the centre of the tooth, then pull back.
    if(sub>TOOTH-SECOND) {
        int lift=(sub-(TOOTH-SECOND))>>14;
        dy-=down*(lift>8?16-lift:lift);
    }
    if(sub>=SECOND/2) {
        int count=2+(sub*4/TOOTH);
        for(int j=0;j<count;j++){
            int t=(frame*2+j*13)&63;
            int bx=x+((j*7+3)%19)-9+tri(t/2+j,4);
            int by=y+down*(7-t/4);
            sprite(FOAM+8*(t>>4),bx,by);
        }
        if(sub>=TOOTH-SECOND/2) {
            unsigned pop=(sub-TOOTH+SECOND/2)>>12;
            for(int j=-1;j<=1;j++){
                sprite(FOAM+8*(3-pop/8),x+j*(4+pop/2),y-down*(int)pop/2);
            }
            sparkle(pop,x,y-2);
        }
    }
    int fx=(right<0?FLIPX:0)|(down<0?FLIPY:0);
    int sx=x+dx-(right>0?13:50),sy=y+dy+(down>0?-1:-31);
    put(BRUSH,sx,sy,WIDE,fx);
    put(HANDLE,sx+(right>0?64:-32),sy,S32,fx);
}
static void celebration(unsigned t) {
    for(int i=0;i<24;i++) {
        unsigned y=(t*(1+(i%3))+i*97)%230;
        if(y<108)
            put(CONFETTI+(i%4)*2,4+(i*59)%224+tri((t>>2)+i,4),25+y,S8,i&2?FLIPX:0);
    }
}
static void draw(int state,unsigned ticks,unsigned frame) {
    unsigned area=ticks/AREA;
    unsigned i=ticks/TOOTH;
    unsigned sub=ticks-i*TOOTH;
    used=0;
    timer(ticks);
    if(state==READY) button(0,65+tri(frame>>2,4)/2);
    if(state==PAUSE) button(1,65);
    if(state==DONE) {button(2,65+tri(frame>>2,4)/2);celebration(frame);}
    if(state==RUN) scrub(i,sub,frame);
    residents(i,state,frame,sub);
    for(unsigned a=0;a<area;a++) sprite(STAR,23+a*38,149);
    for(unsigned j=used;j<128;j++) oam[j].y=0x200;
    unsigned header=state==READY?0:state==PAUSE?7:state==DONE?8:area+1;
    unsigned progress=((ticks-area*AREA)*16)/AREA;

    vblank();
    copy(oam,0x07000000,sizeof(oam));
    static unsigned old_header;
    if(REG(0)==0x80 || old_header!=header) {
        copy(headers+header*5760,0x06000000,5760);
        old_header=header;
    }
    for(unsigned a=0;a<6;a++) {
        const u16 *bank=colors+(a<area?12:a==area && state!=READY?6:0);
        for(int k=0;k<6;k++) BG[1+a*6+k]=bank[k];
        for(unsigned k=0;k<16;k++){
            // Each bar uses a private set of colors (see art.py).
            BG[37+a*16+k]=colors[18+(a<area?1:a==area && k<progress?2:0)];
        }
    }
    REG(0)=0x1140;
}
void game(void) {
    init();
    rng=0;
    for(int i=0;i<24;i++) kind[i]=0;
    populate(0);
    unsigned ticks=0,frame=0;
    int state=READY,held=0;
    while(1){
        int key=(~REG(0x130))&START;
        if(key && !held){
            if(state==RUN){
                state=PAUSE;
                REG(0x80)=0;
            }else{
                if(state!=PAUSE) {
                    populate(frame);
                    ticks=frame=0;
                }
                state=RUN;
                REG(0x80)=0x1166;
                blip(1750,0x17,5);
            }
        }
        held=key;
        draw(state,ticks,frame);
        if(state!=PAUSE) frame++;
        if(state==RUN) {
            unsigned before=ticks;
            ticks+=FRAME;
            if(ticks>=TOTAL) {
                ticks=TOTAL;
                state=DONE;
                frame=0;
                blip(1770,0x27,8);
            } else if(ticks/AREA!=before/AREA) blip(1720,0x27,6);
            else if((ticks+SECOND/2)/TOOTH!=(before+SECOND/2)/TOOTH)
                blip(1870,0x17,3);
        }
    }
}
