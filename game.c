/* Zahnputzzeit. GBA mode 0, one tiled background and 8-bit sprites. */
#include "build/art.h"

typedef unsigned short u16;
typedef unsigned int u32;
#define REG(a) (*(volatile u16 *)(0x04000000 + (a)))
#define BG ((volatile u16*)0x05000000)
enum { A=1, B=2, START=8, RIGHT=16, LEFT=32, UP=64, DOWN=128, DIRECTIONS=240 };
enum { READY, SETUP, CHOOSE, RUN, PAUSE, DONE };
/* One tick is 64 CPU cycles. A frame is exactly 280896 cycles. */
enum { FRAME=4389, SECOND=1<<18, ALL=63 };
typedef struct { u16 y,x,tile,pad; } Object;
static Object oam[128];
static unsigned used;

// Occupants can move. A hole belongs to the tooth where it was drilled.
static unsigned char kind[24],hole[24],resistance[24];
static unsigned rng,duration;
static int night,snacks,focus,king;
static unsigned pick(unsigned limit) {
    rng ^= rng << 13;
    rng ^= rng >> 17;
    rng ^= rng << 5;
    return rng % limit;
}
static int bonus(void) {return night+2*snacks;}
static void populate(unsigned wait_frames) {
    static const unsigned char layouts[]={1,2,4,8,5,6,9,10};
    rng^=wait_frames*0x9e3779b9u;
    if(!rng) rng=0x75b176d1u;
    duration=(25+bonus())*SECOND;
    // Shuffle the groups receiving a second resident.
    int order[6]={0,1,2,3,4,5};
    for(int i=5;i>0;i--) {
        int j=pick(i+1),t=order[i];
        order[i]=order[j];
        order[j]=t;
    }
    int royal=pick(100)<15?(int)pick(6+bonus()):-1;
    king=-1;
    for(int a=0;a<6;a++) {
        int base=4*order[a],old=0,used_kinds=0;
        for(int j=0;j<4;j++) if(kind[base+j]) old|=1<<j;
        int offset=a<bonus()?4:0;
        int n=pick(4);
        if(layouts[offset+n]==old) n=(n+1+pick(3))%4;
        for(int j=0;j<4;j++) {
            int i=base+j,id=0;
            if(layouts[offset+n]&(1<<j)) {
                int blocked=used_kinds|(1<<kind[i]);
                int choices[5],count=0;
                for(int k=1;k<=5;k++) if(!(blocked&(1<<k))) choices[count++]=k;
                id=choices[pick(count)];
                used_kinds|=1<<id;
                if(royal--==0) king=i;
            }
            kind[i]=id;
            hole[i]=0;
        }
    }
}

enum { IDLE, BORE, HOP, CLIMB, DESCEND, REPEL };
static struct { int type,src,dst,age,back; } action;
static int population(int group) {
    int n=0;
    for(int i=4*group;i<4*group+4;i++) n+=kind[i]!=0;
    return n;
}
static void start_event(int area,unsigned clean,int mode) {
    // Physical neighbours, ordered from the leftmost to rightmost tooth.
    static const int row[]={7,6,5,4,0,1,2,3,8,9,10,11};
    int best=-1;
    for(int i=0;i<24;i++) {
        if(!kind[i] || i/4==area || (clean&(1u<<(i/4)))) continue;
        int col=0;
        while(row[col]!=i%12) col++;
        for(int dir=-1;dir<=1;dir++) {
            if(dir && (col+dir<0 || col+dir>=12)) continue;
            int dest=dir?12*(i/12)+row[col+dir]:(i+12)%24;
            int type=dir?HOP:(i<12?DESCEND:CLIMB);
            if(mode==0) {
                if(dir || hole[i]) continue;
                type=BORE;
                dest=i;
            } else if(dest/4==area) continue;
            else if(clean&(1u<<(dest/4))) type=REPEL;
            else if(kind[dest] || (i/4!=dest/4 && population(dest/4)>=3)) continue;
            int score=pick(10);
            if(mode==1 && type==HOP) score+=20;
            if(mode==2 && (type==CLIMB || type==DESCEND)) score+=20;
            if(mode==3 && type==REPEL) score+=20;
            if((kind[i]==3 && type==BORE) || (kind[i]==4 && type==HOP)) score+=9;
            if(score>best) {
                best=score;
                action.type=type;
                action.src=i;
                action.dst=dest;
                action.age=0;
                action.back=dest/4!=i/4 && population(i/4)==1;
            }
        }
    }
}
static void animate(int area,unsigned clean,unsigned frame) {
    if(action.type) {
        int i=action.src,j=action.dst;
        if(++action.age==70 && action.type==BORE) hole[i]=1;
        if(action.age==112) {
            if(action.type!=BORE && action.type!=REPEL && !action.back &&
               !(clean&(1u<<(j/4))) && !kind[j]) {
                kind[j]=kind[i];
                kind[i]=0;
                if(king==i) king=j;
            }
            action.type=IDLE;
        }
    }
    if(frame==125) start_event(area,clean,pick(2)?0:1);
    if(frame==470) start_event(area,clean,2);
    if(frame==840) start_event(area,clean,clean?3:1);
    if(frame==1210) start_event(area,clean,pick(3));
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
static void button(int y) {
    put(BUTTON,56,y,WIDE,0);
    put(BUTTON+64,120,y,WIDE,0);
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
    return (ticks*(PASSES*32))/(duration/128);
}
static void actor(int i,int state,int selected,unsigned frame,int hits) {
    int id=kind[i],x=positions[i*2],y=positions[i*2+1];
    unsigned t=frame+i*37;
    int flip=i%2?FLIPX:0,bob=tri(t>>1,8)/5;
    int pose=(t&127)>119?2:(int)((t>>4)&1);
    int special=0,tool=0,ladder=0;
    if(hits>=2) pose=3;
    if(hits>=4) pose=4;
    if(hits>=7) {pose=5; x+=tri(t>>1,2);}
    if(state==CHOOSE && selected) {
        special=REACT+16*(id-1)+8*((frame>>3)&1);
        if(id==1) x+=tri(frame,2);
        if(id==2) put(ALERT,x-3,y-20,S8,0);
        if(id==3) tool=1;
        if(id==4) bob+=tri(frame>>1,4)/2;
        if(id==5) x+=tri(frame>>1,4)/2;
        if(i==king) bob+=3;
    } else if(action.type && action.src==i) {
        int age=action.age,j=action.dst;
        int dx=positions[2*j]-x,dy=positions[2*j+1]-y;
        flip=dx<0?FLIPX:0;
        if(action.type==BORE) {
            bob=(age&2)?1:-1;
            tool=2;
            if(age>40 && age<94) {
                for(int sign=-1;sign<=1;sign+=2) {
                    int r=(age+sign*3)&15;
                    sprite(FOAM,x+sign*r,y+3-r/2);
                }
            }
        } else if(action.type==REPEL) {
            // Peek from the original tooth, grimace and turn back in place.
            int dir=dx<0?-1:1;
            if(age<32) x+=dir*(age/12);
            else if(age<82) {
                special=YUCK;
                put(ALERT,x-3,y-20,S8,0);
                x+=tri(age,2);
            } else {flip^=FLIPX;x-=dir*2;}
        } else {
            int f=action.back?(age<56?age*2:224-age*2):age;
            if(action.type==HOP) bob-=f*(112-f)/280;
            else ladder=action.type==CLIMB?LADDER:ROPE;
            x+=dx*f/112;
            y+=dy*f/112;
            if(action.back && age>56) flip^=FLIPX;
        }
    } else if(!selected && (state==RUN || state==CHOOSE || state==READY)) {
        if(id==2 && (t%320)<132) {
            pose=2;
            put(SLEEP,x+1,y-15-(int)((t>>2)%8),S8,0);
        } else if(id==4 && (t%280)<40) {
            int r=t%40;
            bob-=r*(40-r)/48;
        } else if(id==5 && (t%330)<60) {
            special=REACT+64+8*((t>>3)&1);
        } else if(id==1 && (t%400)<54) {
            flip^=(t&16)?FLIPX:0;
        }
    }
    if(i==king && hits<4) sprite(CROWN,x,y-14+bob);
    if(tool) {
        int drop=tool==1?(int)((frame>>2)%14):0;
        sprite(DRILL,x+5,y+2+drop+bob);
    }
    int tile=special?special:BUGS+8*(6*(id-1)+pose);
    put(tile,x-7,y-12+bob,S16,flip);
    if(ladder) {
        int top=positions[(i%12)*2+1],bottom=164-top;
        for(int yy=top;yy<bottom-5;yy+=8) put(ladder,x-4,yy,S8,0);
    }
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
        int selected=i/4==area && state!=READY;
        unsigned hits=0;
        if(selected && (state==RUN || state==PAUSE)) {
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
        if(kind[i]) actor(i,state,selected,frame,hits);
        if(hole[i]) {
            int small=small_hole[i];
            put(HOLE+8*small,x-7,y-4-small,S16,i%2?FLIPX:0);
        }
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
    // A small back-and-forth stroke over the resident, within the same pass.
    int tooth=path_position(phase)/1024;
    int local=path_position(phase)%1024;
    int i=4*area+tooth;
    if(kind[i] && phase/PASS<resistance[i] && local>=128 && local<896) {
        int beat=local-128;
        int offset=beat<256?beat-128:beat<512?384-beat:beat-640;
        int side=area%3==1?-1:1;
        x=positions[2*i]+side*(offset*5/128);
        y=positions[2*i+1];
    } else x+=tri(frame,8)/2;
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
// The menu occupies scanlines 24..159. Only copy rows that changed.
static void screens(int state,int area) {
    static int prev,day_row,snack_row,previous_button,heading;
    if(REG(0)==0x80) {
        prev=-1;
        heading=-1;
        previous_button=0;
        day_row=snack_row=-1;
    }
    int title=state==READY || state==SETUP?0:state==PAUSE?7:state==DONE?8:area+1;
    if(title!=heading){
        copy(headers+title*5760,0x06000000,5760);
        heading=title;
    }
    if(state==SETUP) {
        int d=night+2*(focus==0),s=snacks+3*focus;
        if(prev!=SETUP || day_row!=d)
            copy(day_options+d*9600,0x06000000+240*24,9600);
        if(prev!=SETUP || snack_row!=s) {
            copy(snack_options+s*13440,0x06000000+240*64,13440);
            copy(setup_help+focus*3840,0x06000000+240*144,3840);
        }
        if(prev!=SETUP) copy(parade,0x06000000+240*120,5760);
        day_row=d;
        snack_row=s;
    } else {
        if(prev==SETUP) {
            copy(background+5760,0x06000000+5760,240*120);
            copy(night?evening:palette,0x05000000,sizeof(palette));
        }
        if(prev==SETUP || (prev==CHOOSE)!=(state==CHOOSE))
            copy(state==CHOOSE?choices:background+240*144,0x06000000+240*144,sizeof(choices));
        int b=state==PAUSE?1:state==DONE?2:0;
        if((state==READY || state==PAUSE || state==DONE) && b!=previous_button) {
            copy(buttons+4096*b,0x06010000+32*BUTTON,4096);
            previous_button=b;
        }
    }
    prev=state;
}
static void draw(int state,int area,unsigned clean,unsigned ticks,unsigned frame) {
    unsigned phase=sweep_phase(ticks);
    used=0;
    timer(state==SETUP?(25+bonus())*6*SECOND:state==READY?duration*6:state==DONE?0:duration-ticks);
    if(state==SETUP) {
        int n=6+bonus();
        for(int i=0;i<n;i++) {
            int tile=BUGS+48*(i%5)+8*(((frame+i*7)>>4)&1);
            sprite(tile,120+(2*i-n+1)*10,131+tri((frame>>1)+i*4,4)/2);
        }
    } else {
        if(state==READY) button(65+tri(frame>>2,4)/2);
        if(state==CHOOSE) selector(area,clean,frame);
        if(state==PAUSE) button(65);
        if(state==DONE) {button(65+tri(frame>>2,4)/2);celebration(frame);}
        if(state==RUN) scrub(area,phase,frame);
        residents(area,clean,state,frame,ticks);
        if(state!=CHOOSE) {
            for(int a=0;a<6;a++)
                if(clean&(1u<<a)) sprite(STAR,23+a*38,149);
        }
    }
    for(unsigned j=used;j<128;j++) oam[j].y=0x200;
    unsigned progress=ticks*16/duration;
    vblank();
    copy(oam,0x07000000,sizeof(oam));
    screens(state,area);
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
    rng=night=snacks=focus=0;
    action.type=IDLE;
    for(int i=0;i<24;i++) kind[i]=0;
    populate(0);
    king=-1;
    unsigned ticks=0,frame=0,held=0,clean=0,clock=0;
    int state=READY,area=0;
    while(1){
        unsigned key=(~REG(0x130))&0x3ff;
        unsigned pressed=key&~held;
        held=key;
        if((state==READY || state==DONE) && (pressed&(START|A|DIRECTIONS))) {
            night=snacks=focus=0;
            ticks=frame=clean=0;
            state=SETUP;
            blip(1740,0x17,4);
        } else if(state==SETUP) {
            if(pressed&(UP|B)) focus=0;
            if(pressed&DOWN) focus=1;
            if(pressed&(LEFT|RIGHT)) {
                if(focus==0) night^=1;
                else snacks=(snacks+((pressed&LEFT)?2:1))%3;
                blip(1790,0x17,3);
            }
            if((pressed&START) || ((pressed&A) && focus)) {
                populate(clock);
                area=0;
                frame=0;
                state=CHOOSE;
                blip(1740,0x17,4);
            } else if(pressed&A) focus=1;
        } else if(state==CHOOSE) {
            if(pressed&B && !clean) {
                state=SETUP;
                focus=1;
            } else {
                if(pressed&DIRECTIONS) {
                    int next=move_cursor(area,clean,pressed);
                    if(next!=area) blip(1850,0x17,3);
                    area=next;
                }
                if(pressed&A) {
                    unsigned strength=12;
                    for(int i=4*area;i<4*area+4;i++) {
                        resistance[i]=kind[i]?strength:12;
                        if(kind[i]) strength-=2;
                    }
                    state=RUN;
                    frame=0;
                    blip(1750,0x17,5);
                }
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
        if(state==RUN) animate(area,clean,frame);
        draw(state,area,clean,ticks,frame);
        clock++;
        if(state!=PAUSE) frame++;
        if(state==RUN){
            ticks+=FRAME;
            if(ticks>=duration) {
                clean|=1u<<area;
                ticks=frame=0;
                action.type=IDLE;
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
