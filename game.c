/* Zahnputzzeit. GBA mode 0, one tiled background and 8-bit sprites. */
#include "build/art.h"

typedef unsigned short u16;
typedef unsigned int u32;
#define REG(a) (*(volatile u16 *)(0x04000000 + (a)))
#define BG ((volatile u16*)0x05000000)
enum { A=1, START=8, RIGHT=16, LEFT=32, UP=64, DOWN=128, DIRECTIONS=240 };
enum { READY, CHOOSE, RUN, PAUSE, DONE };
/* One tick is 64 CPU cycles. A frame is exactly 280896 cycles. */
enum { FRAME=4389, SECOND=1<<18, AREA=25*SECOND, TOTAL=6*AREA, ALL=63 };
typedef struct { u16 y,x,tile,pad; } Object;
static Object oam[128];
static unsigned used;

// Zero means an empty tooth. Each of the five characters has its own ID.
static unsigned char kind[24], resistance[24];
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
        unsigned strength=12;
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
                // Two or three residents leave on separate return strokes.
                resistance[i]=strength;
                strength-=2;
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
static void timer(unsigned remaining) {
    unsigned s=(remaining+SECOND-1)>>18;
    unsigned mins=0, tens=0;
    while(s>=60){s-=60;mins++;}
    while(s>=10){s-=10;tens++;}
    put(GLASS+8*(remaining?4-((s+4)%5):4),5,4,S16,0);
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
// A pass is one continuous trip across all four teeth. The centres are
// at 512, 1536, 2560 and 3584. The extra space lets the brush turn around.
enum { PASS=4096, PASSES=12 };
static int path_position(unsigned phase) {
    int pos=phase%PASS;
    return (phase/PASS)&1 ? PASS-1-pos : pos;
}
// Scale in two steps to keep all products in 32 bits.
static unsigned sweep_phase(unsigned ticks) {
    return (ticks*(PASSES*32))/(AREA/128);
}
static void residents(int area,unsigned clean,int state,unsigned frame,unsigned ticks) {
    unsigned phase=sweep_phase(ticks);
    for(int i=0;i<24;i++) {
        int x=positions[2*i],y=positions[2*i+1];
        unsigned t=frame+i*37;
        if(clean&(1u<<(i/4))) {
            if(state==DONE && (i==1 || i==2)) sprite(SMILE,x-1,y-1);
            else sparkle(t&255,x-2,y-2);
            continue;
        }
        if(!kind[i]) continue;
        unsigned hits=0;
        if(i/4==area && (state==RUN || state==PAUSE)) {
            int centre=512+(i%4)*1024;
            int pos=path_position(phase);
            hits=phase/PASS;
            hits+=(hits&1)?pos<=centre:pos>=centre;
            if(hits>=resistance[i]){
                unsigned burst=phase-(resistance[i]*PASS-1-centre);
                if(burst<960) {
                    if(state==RUN && sweep_phase(ticks-FRAME)<phase-burst)
                        blip(1870,0x17,3);
                    int r=burst/32;
                    for(int j=-1;j<=1;j++)
                        sprite(FOAM+8*(3-r/8),x+j*(4+r/2),y+(area<3?-1:1)*r/2);
                    sparkle(r,x,y-2);
                } else sparkle(t&255,x,y);
                continue;
            }
        }
        int pose=(t&127)>119?2:(int)((t>>4)&1);
        if(hits>=2) pose=3;  // unimpressed
        if(hits>=4) pose=4;  // angry
        if(hits>=7) pose=5;  // dizzy
        int wiggle=hits>=7?tri(t>>1,2):0;
        int small=small_hole[i],flip=i%2?FLIPX:0;
        int bob=tri(t>>1,8)/5;
        put(BUGS+8*(6*(kind[i]-1)+pose),x-7+wiggle,y-12+bob,S16,flip);
        put(HOLE+8*small,x-7,y-4-small,S16,flip);
    }
}
static void scrub(int area,unsigned phase,unsigned frame) {
    int u=path_position(phase)-512;
    if(u<0) u=0;
    if(u>3072) u=3072;
    int segment=u==3072?2:u/1024;
    int f=u-segment*1024;
    const unsigned char *p=positions+8*area+2*segment;
    int x=p[0]+((p[2]-p[0])*f>>10);
    int y=p[1]+((p[3]-p[1])*f>>10);
    // Keep the handle on the same side throughout each pass.
    int down=area>=3?-1:1, right=area%3==2?-1:1;
    x+=tri(frame,8)/2;
    y+=tri(frame+4,8)/3-(down>0?4:0);
    for(int j=0;j<4;j++){
        int t=(frame*2+j*15)&63;
        int bx=x+((j*7+3)%19)-9+tri(t/2+j,4);
        int by=y+down*(9-t/5);
        sprite(FOAM+8*((t/16)%3),bx,by);
    }
    int fx=(right<0?FLIPX:0)|(down<0?FLIPY:0);
    int sx=x-(right>0?13:50),sy=y+(down>0?-1:-31);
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
// The displayed columns are left, front, right. Internal IDs are
// front, left, right in each jaw, matching the six palette banks.
static int move_cursor(int area,unsigned clean,unsigned key) {
    static const int grid[3]={1,0,2};
    int row=area/3,col=grid[area%3];
    if(key&(UP|DOWN)){
        row=(key&UP)?0:1;
        for(int dist=0;dist<3;dist++) {
            for(int c=0;c<3;c++) {
                int next=row*3+grid[c];
                if((c==col-dist || c==col+dist) && !(clean&(1u<<next))) return next;
            }
        }
    } else {
        for(int i=0;i<3;i++){
            col=(col+((key&LEFT)?2:1))%3;
            int next=row*3+grid[col];
            if(!(clean&(1u<<next))) return next;
        }
    }
    return area;
}
static void selector(int area,unsigned clean,unsigned frame) {
    static const int cx[3]={120,48,191};
    int n=0;
    for(unsigned m=clean;m;m>>=1) n+=m&1;
    int bounce=tri(frame>>2,4)/2;
    put(POINTER,cx[area%3]-7,area<3?70+bounce:74-bounce,S16,area<3?0:FLIPY);
    sprite(STAR,189,151);
    put(NUM+8*n,199,145,S16,0);
    put(NUM+48,221,145,S16,0);
}
static void draw(int state,int area,unsigned clean,unsigned ticks,unsigned frame) {
    unsigned phase=sweep_phase(ticks);
    used=0;
    timer(state==READY?TOTAL:state==DONE?0:AREA-ticks);
    if(state==READY) button(0,65+tri(frame>>2,4)/2);
    if(state==CHOOSE) selector(area,clean,frame);
    if(state==PAUSE) button(1,65);
    if(state==DONE) {button(2,65+tri(frame>>2,4)/2);celebration(frame);}
    if(state==RUN) scrub(area,phase,frame);
    residents(area,clean,state,frame,ticks);
    if(state!=CHOOSE) {
        for(int a=0;a<6;a++)
            if(clean&(1u<<a)) sprite(STAR,23+a*38,149);
    }
    for(unsigned j=used;j<128;j++) oam[j].y=0x200;
    unsigned header=state==READY?0:state==PAUSE?7:state==DONE?8:area+1;
    unsigned progress=ticks*16/AREA;

    vblank();
    copy(oam,0x07000000,sizeof(oam));
    static unsigned old_header;
    static int menu;
    if(REG(0)==0x80) {old_header=99; menu=0;}
    if(old_header!=header) {
        copy(headers+header*5760,0x06000000,5760);
        old_header=header;
    }
    if(menu!=(state==CHOOSE)) {
        menu=state==CHOOSE;
        copy(menu?choices:background+240*144,0x06000000+240*144,sizeof(choices));
    }
    for(int a=0;a<6;a++) {
        int finished=clean&(1u<<a);
        const u16 *bank=colors+(finished?12:a==area && state!=READY?6:0);
        for(int k=0;k<6;k++) BG[1+a*6+k]=bank[k];
        for(unsigned k=0;k<16;k++)
            BG[37+a*16+k]=colors[18+(finished?1:a==area && k<progress?2:0)];
    }
    REG(0)=0x1140;
}
void game(void) {
    init();
    rng=0;
    for(int i=0;i<24;i++) kind[i]=0;
    populate(0);
    unsigned ticks=0,frame=0,held=0,clean=0;
    int state=READY,area=0;
    while(1){
        unsigned key=(~REG(0x130))&0x3ff;
        unsigned pressed=key&~held;
        held=key;
        if((state==READY || state==DONE) && (pressed&(START|A|DIRECTIONS))) {
            populate(frame);
            ticks=frame=clean=0;
            area=0;
            if(pressed&DIRECTIONS) area=move_cursor(area,clean,pressed);
            state=CHOOSE;
            blip(1740,0x17,4);
        } else if(state==CHOOSE) {
            if(pressed&DIRECTIONS) {
                int next=move_cursor(area,clean,pressed);
                if(next!=area) blip(1850,0x17,3);
                area=next;
            }
            if(pressed&A) {
                state=RUN;
                frame=0;
                blip(1750,0x17,5);
            }
        } else if(pressed&START) {
            if(state==RUN) {
                state=PAUSE;
                REG(0x80)=0;
            } else if(state==PAUSE) {
                state=RUN;
                REG(0x80)=0x1166;
                blip(1750,0x17,5);
            }
        }
        draw(state,area,clean,ticks,frame);
        if(state!=PAUSE) frame++;
        if(state==RUN){
            ticks+=FRAME;
            if(ticks>=AREA) {
                clean|=1u<<area;
                ticks=frame=0;
                if(clean==ALL) {
                    state=DONE;
                    blip(1770,0x27,8);
                } else {
                    state=CHOOSE;
                    do {area=(area+1)%6;} while(clean&(1u<<area));
                    blip(1720,0x27,6);
                }
            }
        }
    }
}
