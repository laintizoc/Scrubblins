/* Zahnputzzeit. GBA mode 0, one tiled background and mixed 4/8-bit sprites. */
#include "../build/art.h"


typedef unsigned short u16;
typedef unsigned int u32;
#define REG(a) (*(volatile u16 *)(0x04000000 + (a)))
#define BG ((volatile u16*)0x05000000)
enum { A=1, B=2, SELECT=4, START=8, R_KEY=256, L_KEY=512, RIGHT=16, LEFT=32, UP=64, DOWN=128, DIRECTIONS=240 };
enum { IDLE, BORE, HOP, CLIMB, DESCEND, REPEL, VAULT, FLEE };
enum { READY, SETUP, CHOOSE, RUN, PAUSE, DONE, OPTIONS, EDIT, PICK_BRUSH };
enum { NORMAL, ELECTRIC, LIGHTNING, BRUSH_COUNT };
enum { CONTINUE, REDO, QUIT, ASK_QUIT=6, ASK_ZONE=7 };
static int brush, pause_page, paused_from;
// Unchanged duration, different travel speeds. Every sweep still covers
// four positions. The last tooth contact always reaches pure white.
static const struct { unsigned passes, bite_passes, palette_row, hits[4]; } models[]={
    {12,4,0, {12,10,8,6}},
    { 8,2,13,{ 8, 7,6,5}},
    {18,6,22,{18,15,12,9}},
};
enum { FIRM, LOOSE, GAP };
enum { BUILDER=3, HUNGRY=6, ROLES=6, ROLE_TILES=24 };
/* One tick is 64 CPU cycles. A frame is exactly 280896 cycles. */
enum { FRAME=4389, SECOND=1<<18, ALL=63 };
typedef struct { u16 y,x,tile,pad; } Object;
static Object oam[128];
static unsigned used;

// Occupants can move. A hole belongs to the tooth where it was drilled.
static unsigned char kind[24],hole[24],resistance[24];
static unsigned rng,duration;
static unsigned anim_clock,rest_since[24];
static int night,snacks,focus,king,last_moved,last_event;
static unsigned pick(unsigned limit) {
    rng ^= rng << 13;
    rng ^= rng >> 17;
    rng ^= rng << 5;
    return rng % limit;
}
static int seconds[3];
static int round_seconds(void) {return seconds[0]+(snacks?seconds[snacks]:0);}
static int bonus(void) {return 2*snacks;}
static unsigned char dental[24],crumb[24];
static const int row[]={7,6,5,4,0,1,2,3,8,9,10,11};
static int tooth_at(int pos) { return pos/12*12+row[pos%12]; }
static int neighbour(int i,int dir) {
    int col=0;
    while(row[col]!=i%12) col++;
    col+=dir;
    return col<0 || col>=12?-1:12*(i/12)+row[col];
}
static int teeth_left(int a) {
    int n=0;
    for(int i=4*a;i<4*a+4;i++) n+=dental[i]!=GAP;
    return n;
}
static unsigned skipped(void) {
    unsigned mask=0;
    for(int a=0;a<6;a++) if(!teeth_left(a)) mask|=1u<<a;
    return mask;
}
static int n_areas(void) {
    int total=0;
    for(int a=0;a<6;a++) total+=teeth_left(a)>0;
    return total;
}
static int n_bugs(void) {
    int n=0;
    for(int a=0;a<6;a++) n+=teeth_left(a);
    return n<6+bonus()?n:6+bonus();
}
static int beside_gap(int i) {
    for(int d=-1;d<=1;d+=2) {
        int near=neighbour(i,d);
        if(near>=0 && dental[near]==GAP) return 1;
    }
    return 0;
}
// Index j is the food between teeth j and j+1 within one area.
static int food_at(int i) {
    if(i%4<3 && crumb[i]) return i;
    if(i%4>0 && crumb[i-1]) return i-1;
    return -1;
}
static void populate(unsigned wait_frames) {
    rng^=wait_frames*0x9e3779b9u;
    if(!rng) rng=0x75b176d1u;
    last_moved=-1;
    last_event=IDLE;
    duration=round_seconds()*SECOND;
    int order[6]={0,1,2,3,4,5};
    for(int i=5;i>0;i--) {
        int j=pick(i+1),t=order[i];
        order[i]=order[j];order[j]=t;
    }
    int to_place=n_bugs();
    int royal=to_place && pick(100)<15?(int)pick(to_place):-1;
    int loose_role=4+pick(2);
    king=-1;
    unsigned char prev[24];
    for(int i=0;i<24;i++) {
        prev[i]=kind[i]; kind[i]=0;hole[i]=0;crumb[i]=0;
        // Stagger the wait before the first nap, never the nap itself.
        rest_since[i]=anim_clock-(i*97)%300;
    }
    // One resident per available region first. Fill spare slots in shuffled order.
    for(int turn=0;turn<4 && to_place;turn++) for(int a=0;a<6 && to_place;a++) {
        int base=4*order[a],best=-1,slot=-1,seen=0;
        for(int i=base;i<base+4;i++) {
            if(kind[i]) {seen|=1<<kind[i];continue;}
            if(dental[i]==GAP) continue;
            int score=pick(16)+(prev[i]?0:5)+(beside_gap(i)?22:0)+(dental[i]==LOOSE?50:0);
            if(score>best){best=score;slot=i;}
        }
        if(slot<0) continue;
        int options[5],n=0;
        for(int id=1;id<=5;id++)
            if(!(seen&(1<<id)) && prev[slot]!=id) options[n++]=id;
        int id=options[pick(n)];
        if(dental[slot]==LOOSE) {
            id=loose_role;
            loose_role=9-loose_role;
        }
        kind[slot]=id;
        if(royal--==0) king=slot;
        --to_place;
    }
    // A crumb belongs to one pair of existing teeth inside a single region.
    for(int a=0;a<6;a++) if(pick(4)!=0) {
        int slots[3],n=0;
        for(int j=4*a;j<4*a+3;j++)
            if(dental[j]!=GAP && dental[j+1]!=GAP) slots[n++]=j;
        if(n) crumb[slots[pick(n)]]=1+pick(3);
    }
    // Keep the original head count. Prefer a reachable snack one hop away,
    // a different placement next round, and preserve the loose-tooth roles.
    int chef=-1,best_score=-1;
    for(int i=0;i<24;i++) if(kind[i] && dental[i]!=LOOSE) {
        int near=food_at(i)>=0,hop=0;
        for(int d=-1;d<=1;d+=2) {
            int j=neighbour(i,d);
            if(j>=0 && j/4==i/4 && !kind[j] && food_at(j)>=0) hop=1;
        }
        int score=pick(16)+(near?16:hop?23:0)+(prev[i]!=HUNGRY?8:0)+(kind[i]!=BUILDER?12:0);
        if(score>best_score) {chef=i;best_score=score;}
    }
    if(chef>=0) kind[chef]=HUNGRY;
    int worker=-1;
    best_score=-1;
    for(int i=0;i<24;i++) if(kind[i] && dental[i]!=LOOSE && i!=chef) {
        int border=(i%12==0 || i%12==3 || i%12==4 || i%12==8);
        int score=pick(16)+border*20+(kind[i]==BUILDER?10:0)+(prev[i]!=BUILDER?8:0);
        if(score>best_score) {worker=i;best_score=score;}
    }
    if(worker>=0 && kind[worker]!=BUILDER) {
        for(int i=worker/4*4;i<worker/4*4+4;i++)
            if(kind[i]==BUILDER) kind[i]=kind[worker];
        kind[worker]=BUILDER;
    }
}
enum { LAND=120, TRAVEL_END=166, HOP_END=82, BORE_END=154, REPEL_END=226 };
static struct { int type,src,dst,age; } action;

static int population(int group) {
    int n=0;
    for(int i=4*group;i<4*group+4;i++) n+=kind[i]!=0;
    return n;
}
static int can_land(int i,unsigned clean) {
    return i>=0 && dental[i]!=GAP && !kind[i] && !(clean&(1u<<(i/4)));
}
// The shy green resident only escapes across a border to a direct neighbour.
// It can leave its old area empty. Children still brush that area normally.
static void flee(int area,unsigned clean) {
    if(action.type) return;
    for(int i=area*4;i<area*4+4;i++) if(kind[i]==1) {
        for(int dir=-1;dir<=1;dir+=2) {
            int j=neighbour(i,dir);
            if(can_land(j,clean) && j/4!=area) {
                action.type=FLEE;action.src=i;action.dst=j;action.age=0;
                return;
            }
        }
    }
}
static void finish_trip(void) {
    int i=action.src,j=action.dst;
    kind[j]=kind[i];kind[i]=0;
    rest_since[j]=anim_clock;
    if(king==i) king=j;
    last_moved=j;
    action.type=IDLE;
}
// A work site exists only on the same jaw, at the immediate left or right
// edge of the group being brushed. Both edges can have their own builder.
static struct { int age,worker,x; } fence[2];
static int meal,food,chewing;
static void reset_props(void) {
    for(int k=0;k<2;k++) {fence[k].age=0;fence[k].worker=-1;}
    meal=food=-1;
    chewing=0;
}
static void build_sites(int area,unsigned clean) {
    for(int k=0;k<2;k++) {
        if(fence[k].age) {fence[k].age++;continue;}
        int inner=(area/3)*12+(k?3:0),outer=(area/3)*12+(k?8:4);
        int i=area==inner/4?outer:area==outer/4?inner:-1;
        if(i<0 || (clean&(1u<<(i/4))) || kind[i]!=BUILDER) continue;
        fence[k].age=1;
        fence[k].worker=i;
        fence[k].x=(positions[inner*2]+positions[outer*2]+1)/2;
    }
}
static int setting_up(int i) {
    for(int k=0;k<2;k++)
        if(fence[k].age && fence[k].age<70 && fence[k].worker==i) return 1;
    return 0;
}
static void snack(int area,unsigned clean) {
    if(meal>=0) {
        if(++chewing==46) crumb[food]=0;
        if(chewing>=92) meal=food=-1;
        return;
    }
    for(int i=0;i<24;i++) {
        if(kind[i]!=HUNGRY || i/4==area || clean&(1u<<(i/4))) continue;
        if(action.type && action.src==i) continue;
        int target=food_at(i);
        if(target>=0) {meal=i;food=target;chewing=0;return;}
    }
}
// Search outward from Mampf until a tooth touching food is found. Remember
// the first step, then re-evaluate after each landing as the board changes.
static int pursue(int area,unsigned clean) {
    if(meal>=0 || action.type) return 0;
    int start=-1;
    for(int i=0;i<24;i++)
        if(kind[i]==HUNGRY && i/4!=area && !(clean&(1u<<(i/4)))) start=i;
    if(start<0 || food_at(start)>=0) return 0;
    int queue[24],first[24],method[24],n=1;
    queue[0]=start;
    unsigned seen=1u<<start;
    for(int h=0;h<n;h++) {
        int at=queue[h];
        for(int k=0;k<3;k++) {
            int dir=k==2?0:k?1:-1;
            int dest=dir?neighbour(at,dir):(at+12)%24;
            int type=dir?HOP:at<12?DESCEND:CLIMB;
            while(dir && dest>=0 && dental[dest]==GAP) {
                if(dest/4==area || (clean&(1u<<(dest/4)))) {dest=-1;break;}
                type=VAULT;dest=neighbour(dest,dir);
            }
            if(!can_land(dest,clean) || dest/4==area || (seen&(1u<<dest))) continue;
            if(dest/4!=start/4 && (population(start/4)<2 || population(dest/4)>=3)) continue;
            first[dest]=at==start?dest:first[at];
            method[dest]=at==start?type:method[at];
            if(food_at(dest)>=0) {
                action.type=method[dest];
                action.src=start;
                action.dst=first[dest];
                action.age=0;
                return 1;
            }
            seen|=1u<<dest;
            queue[n++]=dest;
        }
    }
    return 0;
}
// Half-rate idle animation. A nap lasts 360 ticks (about twelve seconds).
static int asleep(int i) {
    return kind[i]==2 && (anim_clock-rest_since[i])%660>=300;
}
static void start_event(int area,unsigned clean,int mode) {
    int best=-1;
    for(int i=0;i<24;i++) {
        if(!kind[i] || asleep(i) || i==meal || setting_up(i) || i/4==area || (clean&(1u<<(i/4)))) continue;
        for(int dir=-1;dir<=1;dir++) {
            int dest=dir?neighbour(i,dir):(i+12)%24;
            int type=dir?HOP:(i<12?DESCEND:CLIMB);
            if(mode==0) {
                if(dir || hole[i] || kind[i]==HUNGRY) continue;
                type=BORE;
                dest=i;
            } else {
                if(dir && dest>=0 && dental[dest]==GAP) {
                    type=VAULT;
                    while(dest>=0 && dental[dest]==GAP) {
                        if(dest/4==area || clean&(1u<<(dest/4))) {dest=-1;break;}
                        dest=neighbour(dest,dir);
                    }
                }
                if(dest<0 || dental[dest]==GAP || dest/4==area) continue;
                if(clean&(1u<<(dest/4))) type=REPEL;
                else {
                    if(!can_land(dest,clean) || (last_moved==i && i/4!=dest/4)) continue;
                    if(i/4!=dest/4 && (population(i/4)<2 || population(dest/4)>=3)) continue;
                }
            }
            if(type==REPEL && (mode!=3 || last_event==REPEL)) continue;
            int score=pick(10);
            if(mode==1 && type==HOP) score+=20;
            if(mode==2 && (type==CLIMB || type==DESCEND)) score+=20;
            if(mode==3 && type==REPEL) score+=20;
            if(type==VAULT && mode!=3 && last_event!=VAULT) score+=45;
            if((kind[i]==3 && type==BORE) || (kind[i]==4 && type==HOP)) score+=9;
            if(score>best) {
                best=score;
                action.type=type;
                action.src=i;
                action.dst=dest;
                action.age=0;
            }
        }
    }
}
static int player,playtime,previous_player;
static int loose_player(int area,unsigned clean,int choosing,int skip) {
    int who=-1,n=0;
    for(int i=0;i<24;i++) {
        if(dental[i]!=LOOSE || (kind[i]!=4 && kind[i]!=5) || (clean&(1u<<(i/4)))) continue;
        if((i/4==area)!=choosing || i==skip) continue;
        if(!pick(++n)) who=i;
    }
    return who;
}
static void animate(int area,unsigned clean,unsigned frame) {
    if(action.type) {
        int type=action.type,age=++action.age;
        int end=type==REPEL?REPEL_END:type==BORE?BORE_END:type==HOP?HOP_END:
                type==VAULT?122:type==FLEE?34:TRAVEL_END;
        if(age==86 && type==BORE) hole[action.src]=1;
        if(age==end) {
            if(type!=BORE && type!=REPEL) finish_trip();
            else rest_since[action.src]=anim_clock;
            last_event=type;
            action.type=IDLE;
        }
    }
    // Scene time advances twice per three video frames. Do not start a
    // long event when the area is about to finish. Leave room for landings.
    build_sites(area,clean);
    if(frame>=62) snack(area,clean);
    if(player>=0 && ++playtime>=192) player=-1;
    if(action.type || player>=0 || meal>=0 || frame<160 || (frame-160)%400) return;
    if(frame+256>=(unsigned)round_seconds()*39) return;
    int slot=(frame-160)/400;
    if(slot%3==0) {
        player=loose_player(area,clean,0,previous_player);
        if(player<0 && previous_player>=0) player=loose_player(area,clean,0,-1);
        if(player>=0) {previous_player=player;playtime=0;return;}
    }
    if(pursue(area,clean)) return;
    if(slot%3==1) start_event(area,clean,clean && pick(2)?3:2);
    else start_event(area,clean,pick(3));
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
    copy(objects,0x05000200,sizeof(objects));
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

enum { S8=0, S16=1, S32=2, BUBBLE=6, WIDE=7, FLIPX=1<<12, FLIPY=1<<13 };
static void put(int tile,int x,int y,int size,int flip) {
    Object *obj=oam+used++;
    obj->y=(y&255)|0x2000|((size>>2)<<14);
    obj->x=(x&511)|(size<<14)|flip;
    obj->tile=tile;
    if(tile>=BUGS && tile<SHINE) {
        obj->y&=~0x2000;
        obj->tile|=((tile-BUGS)/ROLE_TILES)<<12;
    }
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
enum { PASS=4096 };
static int path_position(unsigned phase) {
    int pos=phase%PASS;
    return (phase/PASS)&1 ? PASS-1-pos : pos;
}
// Keep equal-length traversals for the selected brush. Within one traversal a loose tooth
// gets three time units and a normal tooth or gap gets two. Use the same
// position for contact, foam and the residents' existing hit counter.
static unsigned sweep_phase(int area,unsigned ticks) {
    unsigned phase=(ticks*(models[brush].passes*8))/(duration/512);
    int base=area*4,weight=8;
    for(int k=0;k<4;k++) weight+=dental[base+k]==LOOSE;
    if(weight==8 || weight==12) return phase;
    int pos=path_position(phase)*weight;
    for(int k=0;k<4;k++) {
        int segment=dental[base+k]==LOOSE?3:2;
        if(pos<segment*PASS) {
            int p=k*1024+pos/(4*segment);
            return (phase/PASS)*PASS+((phase/PASS)&1?PASS-1-p:p);
        }
        pos-=segment*PASS;
    }
    return phase;
}
// Fixed-point smoothstep. Endpoints are exact, even on the short outer teeth.
static int ease(int age,int length) {
    if(age<=0) return 0;
    if(age>=length) return 256;
    int u=age*256/length;
    return (u*u*(768-2*u)+32768)>>16;
}
static int mix(int a,int b,int f) {return a+(((b-a)*f+128)>>8);}

static unsigned pink(int beat,int x,int y,int flip) {
    if(beat<12 || beat>=124) return REACT+64;
    int swing=(beat-12)%36;
    if(swing>=10 && swing<22) {
        if(swing<19) put(TICKS,x+(flip?-14:8),y-6,S8,flip);
        return SWAY+8;
    }
    return swing>=26 || swing<6 ? SWAY : REACT+72;
}
static void equipment(int type,int i,int age) {
    int top=positions[(i%12)*2+1],base=positions[(i%12+12)*2+1];
    int x=positions[2*i]-4;
    int length=mix(0,base-top,age<LAND?ease(age,30):256-ease(age-LAND-6,38));
    // The rope unrolls from the top. The ladder rises from the bottom.
    for(int offset=0;offset+4<=length;offset+=8) {
        int y=type==DESCEND?top+offset:base-offset-8;
        put(type==DESCEND?ROPE:LADDER,x,y,S8,0);
    }
}
// Short overlapping links form a rigid vaulting pole or the ropes of a swing.
static void cord(int x1,int y1,int x2,int y2) {
    int dx=x2-x1,dy=y2-y1;
    int w=dx<0?-dx:dx,h=dy<0?-dy:dy;
    int n=(w>h?w:h)/2+1;
    if(n>22) n=22;
    int x=x1*256+128,y=y1*256+128;
    int sx=dx*256/n,sy=dy*256/n;
    for(int i=0;i<=n;i++,x+=sx,y+=sy) put(LINK,(x>>8)-1,(y>>8)-1,S8,0);
}
// Short, eased strokes centred on the tooth. The root stays anchored as
// the crown follows the sideways motion of the bristles.
static int brush_tooth,brush_angle;
static int soft_stroke(int u) {
    if(u<224) return -2;
    if(u<416) return mix(-2,2,ease(u-224,192));
    if(u<608) return mix(2,-2,ease(u-416,192));
    if(u<800) return mix(-2,2,ease(u-608,192));
    return 2;
}
static void contact(int state,int area,unsigned phase) {
    brush_tooth=-1;
    if(state!=RUN && state!=PAUSE) return;
    int pos=path_position(phase),i=area*4+pos/1024,u=pos%1024;
    if(dental[i]!=LOOSE) return;
    int bend=soft_stroke(u)*(area%3==1?-1:1);
    int depth=u<512?u:1024-u;
    brush_tooth=i;
    brush_angle=mix(0,bend,ease(depth-64,160));
}
static int tilt(int i) {
    if(i==brush_tooth) return brush_angle;
    if(player!=i) return 0;
    int age=playtime;
    if(age<28 || age>=172) return 0;
    int t=(age-28)%(kind[i]==4?72:36);
    int h=kind[i]==4?18:9;
    int q=t/h,r=t%h;
    int v=mix(0,2,ease((q&1)?h-r:r,h));
    return q>=2?-v:v;
}
static void play_loose(int i) {
    int id=kind[i],x=positions[i*2],y=positions[i*2+1],age=playtime;
    int dx=tilt(i),down=i<12?1:-1;
    int load=ease(age,28)-ease(age-172,20);
    int flip=i%2?FLIPX:0;
    int tile=GRIP+16*(id-1)+8*(dx>0);
    if(id==5) {
        int px=x+dx*2;
        int py=y+mix(0,down*5,load);
        if(age<16 || age>=178) tile=REACT+64;
        if(dx) put(TICKS,px+(dx>0?7:-14),py-7,S8,dx>0?0:FLIPX);
        if(king==i) sprite(CROWN,px,py-14);
        put(tile,px-7,py-12,S16,flip);
        return;
    }
    // Top teeth suspend the swing. Lower teeth carry a little swing frame.
    int v=age<28?0:age>=172?0:(age-28)%72;
    int u=v%36;
    int swing=mix(0,10,ease(u<18?u:36-u,18))*(v>=36?-1:1);
    int ax=x+dx,ay=y+(i<12?3:-3);
    int px=ax+swing;
    int py=y+mix(0,i<12?23:-12,load)-swing*swing/22;
    int top=i<12?ay:ay-mix(0,25,load);
    if(king==i) sprite(CROWN,px,py-14);
    put(tile,px-7,py-12,S16,flip);
    put(SEAT,px-7,py+1,S8,0);
    put(SEAT,px+1,py+1,S8,FLIPX);
    if(i>=12) {
        cord(ax,ay,ax,top);
        cord(ax-5,top,ax+5,top);
    }
    for(int s=-1;s<=1;s+=2) cord(ax+s*5,top,px+s*6,py+1);
}
static void roadworks(int area) {
    for(int k=0;k<2;k++) {
        int age=fence[k].age;
        if(!age || age<12) continue;
        int i=fence[k].worker;
        int x=mix(positions[2*i],fence[k].x,ease(age-12,32));
        int y=area<3?62:114;
        int u=age-12;
        if(u<32) y-=u*(32-u)/48;
        else if(u<44) y+=(u-32)*(44-u)/15;
        if(age<48) x+=(x<positions[2*i]?1:-1);
        sprite(FENCE+8*((age/30)&1),x,y);
        if(age>=43 && age<54) {
            put(TICKS,x-14,y-7,S8,FLIPX);
            put(TICKS,x+8,y-7,S8,0);
        }
    }
}
static void munch(int i) {
    int a=chewing,x=positions[2*i],y=positions[2*i+1];
    int cx=(positions[2*food]+positions[2*food+2])/2;
    int cy=(positions[2*food+1]+positions[2*food+3])/2+(i<12?2:-2);
    int dir=cx<x?-1:1;
    int lean=ease(a,26)-ease(a-52,28);
    x+=dir*mix(0,3,lean);
    y+=mix(0,3,lean);
    if(a>=46 && a<82) y+=tri(a,4)/3;
    if(a<46) {
        int p=ease(a-12,34);
        int fx=mix(cx,x+dir*5,p),fy=mix(cy,y-3,p);
        put(CRUMB+2*(crumb[food]-1),fx-3,fy-3,S8,0);
    }
    if(a>=46 && a<59) put(TICKS,x+(dir>0?7:-14),y-6,S8,dir>0?0:FLIPX);
    if(i==king) sprite(CROWN,x,y-14);
    int pose=a<46?0:a<82?1+((a/6)&1):2;
    put(BITE+pose*8,x-7,y-12,S16,dir<0?FLIPX:0);
}
static void actor(int i,int state,int selected,unsigned frame,int hits,unsigned phase) {
    int id=kind[i],x=positions[i*2],y=positions[i*2+1];
    unsigned t=anim_clock+i*37;
    frame/=2;
    int flip=i%2?FLIPX:0,bob=tri(t>>1,8)/6;
    int pose=(t&127)>119?2:(int)((t>>4)&1);
    int special=0,tool=0,gear=0;
    if(hits>=2) pose=3;
    if(hits>=4) pose=4;
    if(hits>=7) {pose=5; x+=tri(t>>2,2);}
    if(state==CHOOSE && selected) {
        special=REACT+16*(id-1)+8*((frame>>4)&1);
        if(id==1) x+=tri(frame>>1,2);
        if(id==2 && frame%144<76) put(ALERT,x-3,y-20,S8,0);
        if(id==3) tool=1;
        if(id==4 && frame%120<36) {
            int u=frame%120;
            bob=-u*(36-u)/45;
        }
        if(id==5) {
            int beat=frame%260;
            special=beat<136?(int)pink(beat,x,y,flip):0;
            bob=0;
        }
    } else if(action.type && action.src==i) {
        int age=action.age,j=action.dst;
        int tx=positions[2*j],ty=positions[2*j+1];
        int dir=tx<x?-1:1;
        bob=0;
        if(action.type==FLEE) {
            int f=age-5;
            if(f<=0) put(ALERT,x-3,y-20,S8,0);
            int k=ease(f,24);
            x=mix(x,tx,k);y=mix(y,ty,k);
            if(f>0 && f<24) bob=-f*(24-f)/18;
            flip=dir<0?FLIPX:0;
            special=REACT+8*((age>>2)&1);
        } else if(action.type==VAULT) {
            int q=age-22;
            int k=ease(q,76);
            int plant=(x+tx)/2;
            int floor=(y+ty)/2+5;
            int rise=q>0 && q<76?q*(76-q)/76:0;
            x=mix(x,tx,k);y=mix(y,ty,k);
            bob=-rise;
            if(y+bob<38) bob=38-y;
            flip=dir<0?FLIPX:0;
            special=GRIP+16*(id-1)+8*(q>=38);
            int span=ease(age,22)-ease(age-98,24);
            int hand=x+dir*4,hy=y+bob-4;
            cord(hand,hy,mix(hand,plant,span),mix(hy,floor,span));
        } else if(action.type==BORE) {
            tool=2;
            if(age>=28 && age<112) {
                bob=(age&2)?1:0;
                for(int sign=-1;sign<=1;sign+=2) {
                    int r=(age+sign*3)&15;
                    sprite(FOAM,x+sign*r,y+3-r/2);
                }
            }
        } else if(action.type==REPEL) {
            // Look at the clean tooth, pull back, hold the grimace, turn away.
            int look=ease(age,36)-ease(age-48,20);
            int recoil=ease(age-48,20)-ease(age-170,46);
            int shift=mix(0,3,look)-mix(0,3,recoil);
            if(tx!=x) x+=dir*shift;
            else y+=ty>y?shift:-shift;
            flip=dir<0?FLIPX:0;
            if(age<48) {
                special=PROFILE+8*(id-1);
                if(age>18) put(ALERT,x-3,y-21,S8,0);
            }
            if(age>=18 && age<164) sparkle((age-18)%50,tx,ty-4);
            if(age>=48 && age<170) {
                special=YUCK+8*(id-1);
                int q=age-48;
                if(q<24) bob=-q*(24-q)/30;
                if(q<28 || (q>70 && q<97)) x+=tri(q>>1,2);
                int sy=i<12?26:119;
                int sx=positions[2*i]-15;
                if(i==king && i<12) sx+=x<120?25:-25;
                put(BAH,sx,sy+(q<12?tri(q,4)/2:0),BUBBLE,0);
            } else if(age>=170) {
                flip^=FLIPX;
                pose=0;
                if(age<216) special=PROFILE+8*(id-1);
                else flip=i%2?FLIPX:0;
            }
        } else if(action.type==HOP) {
            int q=age-14;
            if(q<0) bob=age/6;
            else if(q<=44) {
                x=mix(x,tx,ease(q,44)); y=mix(y,ty,ease(q,44));
                bob=-q*(44-q)/44;
                flip=dir<0?FLIPX:0;
                special=GRIP+16*(id-1)+8*(q>=22);
            } else {
                x=tx;y=ty;flip=j%2?FLIPX:0;
                bob=q<56?(56-q)/5:0;
            }
        } else {
            gear=action.type;
            int q=age-30;
            int progress=ease(q,LAND-30);
            if(gear==CLIMB && q>0 && q<90) {
                // Five deliberate steps, with a brief hold on each rung.
                progress=(256*(q/18)+ease(q%18,13))/5;
            }
            y=mix(y,ty,progress);
            if(age>=20 && age<LAND) {
                special=GRIP+16*(id-1)+8*(gear==DESCEND?0:((age-20)/18)&1);
                if(gear==DESCEND) x+=tri((age-20)>>2,4)/2;
            }
            if(age>=LAND && age<LAND+14) bob=(age-LAND)*(LAND+14-age)/24;
        }
    } else if(id==BUILDER && (state==RUN || state==PAUSE) && !selected && setting_up(i)) {
        special=GRIP+32+8*((frame>>3)&1);
        int dir=0;
        for(int k=0;k<2;k++) if(fence[k].age && fence[k].worker==i)
            dir=fence[k].x>x?1:-1;
        flip=dir>0?0:FLIPX;
        x-=dir;
        bob=tri(frame>>1,4)/2;
    } else if(!selected && (state==RUN || state==CHOOSE || state==READY)) {
        if(asleep(i)) {
            pose=2;bob=0;
            put(SLEEP,x+1,y-15-(int)((t>>3)%8),S8,0);
        } else if(id==4 && (t%390)<40) {
            int r=t%390;
            bob-=r*(40-r)/48;
        } else if(id==5 && (t%610)<136) {
            special=pink(t%610,x,y,flip);
            bob=0;
        } else if(id==1 && (t%500)<54) {
            flip^=(t&16)?FLIPX:0;
        }
    }
    if(i==king) {
        if(hits<4) sprite(CROWN,x,y-14+bob);
        else if(hits==4) {
            int a=(phase-(4*PASS-1-(512+(i%4)*1024)))/48;
            if(a<28) sprite(CROWN,x+a/3,y-14-a*(28-a)/28);
            else sparkle(a-28,x+9,y-14);
        }
    }
    if(tool) {
        int age=action.age;
        int drop=tool==1?mix(-3,6,ease(frame>60?60:(int)frame,30)):
                mix(-5,1,ease(age,28)-ease(age-112,42));
        if(tool==2 && age>=28 && age<112) drop+=tri(age,4)/2;
        sprite(DRILL,x+5,y+2+drop+bob);
    }
    int tile=special?special:BUGS+4*(6*(id-1)+pose);
    put(tile,x-7,y-12+bob,S16,flip);
    if(selected && (state==RUN || state==PAUSE))
        oam[used-1].tile=tile|((ROLES+i%4)<<12);
    if(gear) equipment(gear,i,action.age);
}
// One count per pass at the centre of each tooth, in either direction.
// Both the enamel and the resident use this same contact event.
static unsigned contacts(int i,unsigned phase) {
    int centre=512+(i%4)*1024;
    int pos=path_position(phase);
    unsigned count=phase/PASS;
    return count+((count&1)?pos<=centre:pos>=centre);
}
static unsigned enamel_stage(int i,int state,int area,unsigned clean,unsigned phase) {
    if(dental[i]==GAP) return 0;
    if(clean&(1u<<(i/4))) return models[brush].passes;
    if(i/4!=area) return 0;
    if(state==RUN || state==PAUSE) return contacts(i,phase);
    return 0;
}
static void set_colours(int state,int area,unsigned clean,unsigned phase) {
    for(int i=0;i<24;i++) {
        unsigned n=enamel_stage(i,state,area,clean,phase);
        for(int k=0;k<6;k++) BG[1+i*6+k]=shades[(models[brush].palette_row+n)*6+k];
        if((state==RUN || state==PAUSE) && area==i/4 && kind[i] && n<resistance[i]){
            unsigned fade=n*17/(resistance[i]-1);
            const u16 *bank=fades+((kind[i]-1)*18+fade)*16;
            copy(bank,0x05000200+(ROLES+i%4)*32,32);
        }
    }
}
// Pixel pairs in the progress bars now use just three colours, leaving
// room for all 24 independent enamel palettes.
static void meters(int state,int area,unsigned clean,unsigned steps) {
    static int previous[6],visible;
    if(state!=RUN) {visible=0;return;}
    volatile u16 *tiles=(volatile u16*)0x06000000;
    for(int a=0;a<6;a++) {
        int done=(clean&(1u<<a)) && teeth_left(a);
        int level=done?17:a==area?(int)steps:0;
        if(visible && level==previous[a]) continue;
        previous[a]=level;
        for(int pair=0;pair<16;pair++) {
            int x=8+38*a+2*pair;
            int color=done?146:pair<level?147:145;
            for(int y=147;y<=153;y++) {
                int offset=(y/8*30+x/8)*32+y%8*4+x%8/2;
                int left=color,right=color;
                if(y==147 || y==153) {
                    if(pair==0) left=background[offset*2];
                    if(pair==15) right=background[offset*2+1];
                }
                tiles[offset]=left|(right<<8);
            }
        }
    }
    visible=1;
}
// Keep the worker visible over the brush handle while the sign is up.
static int guarding(int i) {
    if(kind[i]!=BUILDER || (action.type && action.src==i)) return 0;
    for(int k=0;k<2;k++)
        if(fence[k].age && fence[k].worker==i) return 1;
    return 0;
}
static void residents(int area,unsigned clean,int state,unsigned frame,unsigned ticks,unsigned phase) {
    for(int i=0;i<24;i++) {
        int x=positions[2*i],y=positions[2*i+1];
        unsigned t=anim_clock+i*37;
        if(dental[i]==GAP) continue;
        if(clean&(1u<<(i/4))) {
            if(state==DONE && (i==1 || i==2)) sprite(SMILE,x-1,y-1);
            else sparkle(t&255,x-2,y-2);
            continue;
        }
        int selected=i/4==area && state!=READY;
        unsigned hits=0;
        if(selected && (state==RUN || state==PAUSE)) {
            int centre=512+(i%4)*1024;
            hits=contacts(i,phase);
            if(hits>=resistance[i]){
                unsigned pass=resistance[i]-1;
                unsigned burst=phase-(pass*PASS+((pass&1)?PASS-1-centre:centre));
                if(burst<960) {
                    if(state==RUN && sweep_phase(area,ticks-FRAME)<phase-burst)
                        blip(1870,0x17,3);
                    int r=burst/32;
                    for(int j=-1;j<=1;j++)
                        sprite(FOAM+8*(3-r/8),x+j*(4+r/2),y+(area<3?-1:1)*r/2);
                    sparkle(r,x,y-2);
                } else sparkle(t&255,x,y);
                continue;
            }
        }
        if(crumb[i] && i!=food && hits<3+2*crumb[i]) {
            int cx=(x+positions[2*i+2])/2,cy=(y+positions[2*i+3])/2;
            put(CRUMB+2*(crumb[i]-1),cx-3,cy-3+(i<12?2:-2),S8,0);
        }
        if(kind[i] && !guarding(i) && i!=meal && i!=player && !(action.type && action.src==i)) actor(i,state,selected,frame,hits,phase);
        if(hole[i]) {
            int small=small_hole[i];
            put(HOLE+8*small,x+tilt(i)-7,y-4-small,S16,i%2?FLIPX:0);
        }
    }
}
// Lift a little before the gap and settle just past it. With consecutive
// gaps the head stays raised. At an outer gap it also stays up while turning.
static int gap_arc(int i,int local) {
    int prev=i%4>0 && dental[i-1]==GAP;
    int next=i%4<3 && dental[i+1]==GAP;
    if(dental[i]==GAP) {
        if(i%4>0 && !prev && local<512) return ease(224+local,736);
        if(i%4<3 && !next && local>=512) return ease(1248-local,736);
        return 256;
    }
    if(prev && local<224) return ease(224-local,736);
    if(next && local>800) return ease(local-800,736);
    return 0;
}
// The first passes on a side group follow the biting edge. Roll
// around the return stroke, between two contacts, with no extra time.
static int face_weight(int area,unsigned phase) {
    if(area%3==0) return 256;
    int delta=(int)phase-(int)models[brush].bite_passes*PASS;
    return ease(delta+480,960);
}
static int face_angle(int area,unsigned phase) {
    return mix(0,4,face_weight(area,phase));
}
// One smooth up-and-down motion per tooth. The horizontal movement of
// the brush supplies the other component of the small circular strokes.
static int face_motion(int local,int radius) {
    int t=(local+256)%1024;
    return mix(-radius,radius,ease(t>512?1024-t:t,512));
}
static void scrub(int area,unsigned phase,unsigned frame) {
    int pos=path_position(phase);
    int tooth=pos/1024,local=pos%1024,i=4*area+tooth;
    int side=area%3==1?-1:1;
    int x=positions[2*i], y=positions[2*i+1];
    // Match position at all tooth boundaries, including the two turnarounds.
    int left=tooth?(x+positions[2*i-2])/2:x-side*5;
    int right_edge=tooth<3?(x+positions[2*i+2])/2:x+side*5;
    int ly=tooth?(y+positions[2*i-1])/2:y;
    int ry=tooth<3?(y+positions[2*i+3])/2:y;
    int soft=dental[i]==LOOSE;
    if(soft) {
        if(local<224) x=mix(left,x-side*2,ease(local,224));
        else if(local>=800) x=mix(x+side*2,right_edge,ease(local-800,224));
        else x+=side*soft_stroke(local);
    } else if(kind[i] && phase/PASS<resistance[i]) {
        int xa=x-side*5,xb=x+side*5;
        if(local<128) x=mix(left,xa,local*2);
        else if(local<384) x=mix(xa,xb,ease(local-128,256));
        else if(local<640) x=mix(xb,xa,ease(local-384,256));
        else if(local<896) x=mix(xa,xb,ease(local-640,256));
        else x=mix(xb,right_edge,(local-896)*2);
    } else x=local<512?mix(left,x,local/2):mix(x,right_edge,(local-512)/2);
    y=local<512?mix(ly,y,local/2):mix(y,ry,(local-512)/2);
    int down=area>=3?-1:1, right=area%3==2?-1:1;
    int arc=gap_arc(i,local);
    int depth=local<512?local:1024-local;
    int weight=face_weight(area,phase);
    int soft_touch=soft?ease(depth,224):0;
    int tilt_y=face_motion(local,area%3?3:5);
    tilt_y=mix(tilt_y,tilt_y/2,soft_touch);
    // Coordinates are measured from the gum towards the mouth. The
    // bristle tips are at row 3 in profile and the back is centred at 10.
    int crown=down>0?y:164-y;
    int edge=12-(crown-53)/2;
    int bite=edge-5+mix(tri(frame>>1,8)/5,1,soft_touch);
    int front=-10+tilt_y;
    int offset=mix(bite,front,weight);
    offset=mix(offset,edge+2<9?9:edge+2,arc);
    y+=down*offset;
    int bubbles=dental[i]==GAP?0:soft?2:3;
    for(int j=0;j<bubbles;j++){
        int t=(frame/(soft?3:2)+j*(soft?31:21))&63;
        int bx=x+((j*7+3)%19)-9+tri(t/2+j,4);
        int by=y+down*(mix(6,13,weight)-t/8);
        sprite(FOAM+8*(soft?(t/16)%2:(t/16)%3),bx,by);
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
enum { MANUAL, ORDERED, SHUFFLE, MODES=3, PREVIEW=180 };
static int zone_mode;
// Choose only among groups with teeth that have not yet been brushed.
// Reading order is upper left to right, then lower left to right.
static int next_area(int current,unsigned clean) {
    static const int reading_order[]={1,0,2,4,3,5};
    int open[6],n=0;
    for(int k=0;k<6;k++) {
        int a=zone_mode==MANUAL?(current+1+k)%6:reading_order[k];
        if(!(clean&(1u<<a))) open[n++]=a;
    }
    if(!n) return -1;
    return open[zone_mode==SHUFFLE?pick(n):0];
}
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
// Place the guide just inside the mouth.
static void guide(int area) {
    static const unsigned char front[]={69,69,70,70,71,71,70,70,69,69,69};
    static const unsigned char side[]={70,70,71,72,73,74,76,78};
    int lower=area>=3,zone=area%3;
    int left=zone==1,n=zone?7:10;
    const unsigned char *curve=zone?side:front;
    for(int j=0;j<n;j++) {
        int x=(zone?163:80)+8*j;
        int y=curve[j],delta=curve[j+1]-y;
        int reverse=delta<0;
        if(reverse) {y+=delta;delta=-delta;}
        if(left) x=240-x-8;
        if(lower) y=165-y-8;
        put(GUIDE+2*delta,x,y,S8,(left!=reverse?FLIPX:0)|(lower?FLIPY:0));
    }
    for(int j=0;j<=n;j+=n) {
        int x=(zone?163:80)+8*j,y=curve[j]+2;
        if(left) x=239-x;
        if(lower) y=164-y;
        put(DOT,x-4,y-4,S8,0);
    }
}
static void selector(int area,unsigned clean,unsigned frame) {
    static const int cx[3]={120,48,191};
    int n=0;
    for(unsigned m=clean&~skipped();m;m>>=1) n+=m&1;
    int bounce=tri(frame>>3,4)/2;
    int y=75;
    put(POINTER,cx[area%3]-7,area<3?y+bounce:149-y-bounce,S16,area<3?0:FLIPY);
    guide(area);
    if(zone_mode!=MANUAL) put(NUM+8*(3-frame/60),76,145,S16,0);
    sprite(STAR,189,151);
    put(NUM+8*n,199,145,S16,0);
    put(NUM+8*n_areas(),221,145,S16,0);
}
static int setting,edit_pos,origin,language;
#define MOUTH ((u16*)0x02000000)
static unsigned char painted[24];
static unsigned dirty;
// Apply aligned pixel pairs to a working copy in external RAM. The fixed
// tooth strips never overlap, including when several neighbours are missing.
static void update_crowns(int state,unsigned frame) {
    dirty=0;
    for(int i=0;i<24;i++) {
        int angle=tilt(i);
        if(state==EDIT && tooth_at(edit_pos)==i) angle=tri(frame>>2,8)/4;
        int pose=dental[i]==GAP?1:dental[i]==LOOSE?4+angle:0;
        if(painted[i]==pose) continue;
        painted[i]=pose;
        const u16 *r=patches+5*i;
        const unsigned char *src=crowns+2*r[4]+pose*r[2]*r[3];
        for(int y=r[1];y<r[1]+r[3];y++) {
            int begin=(y/8)*30*32+(y%8)*4;
            for(int x=r[0];x<r[0]+r[2];x+=2) {
                MOUTH[begin+(x/8)*32+x%8/2]=src[0]|src[1]<<8;
                src+=2;
            }
        }
        dirty|=1u<<i;
    }
}
static void refresh_crowns(void) {
    for(int i=0;i<24;i++) if(dirty&(1u<<i)) {
        const u16 *r=patches+5*i;
        unsigned span=((r[0]+r[2]+7)/8-r[0]/8)*64;
        for(int y=r[1]/8;y<=(r[1]+r[3]-1)/8;y++) {
            unsigned off=(30*y+r[0]/8)*64;
            copy(MOUTH+off/2,0x06000000+off,span);
        }
    }
}
static void settings_digits(void) {
    for(int k=0;k<3;k++) {
        int n=seconds[k];
        if(n>=10) put(NUM+8*(n/10),166,32+k*20,S16,0);
        put(NUM+8*(n%10),178,32+k*20,S16,0);
    }
}
static void editor(unsigned frame) {
    int i=tooth_at(edit_pos),x=positions[i*2],y=positions[i*2+1];
    put(POINTER,x-7,i<12?y+14+tri(frame>>2,4)/2:y-30-tri(frame>>2,4)/2,S16,i<12?0:FLIPY);
    for(int h=0;h<2;h++) for(int v=0;v<2;v++)
        put(BRACKET,x-10+h*13,y-12+v*17,S8,(h?FLIPX:0)|(v?FLIPY:0));
}
static void screens(int state,int area,unsigned phase,unsigned frame) {
    static int loaded_page;
    static int loaded_angle,mode_row,loaded_language;
    static int prev,day_row,snack_row,previous_button,heading,field;
    if(REG(0)==0x80) {
        prev=heading=field=mode_row=-1;loaded_angle=0;
        loaded_language=0;
        previous_button=0;
        day_row=snack_row=-1;
    }
    // A language switch invalidates all cached text, including OBJ artwork.
    // It is only allowed on the title screen and in the settings.
    if(language!=loaded_language) {
        loaded_language=language;
        prev=heading=field=mode_row=previous_button=-1;
        copy(speech[language],0x06010000+32*BAH,SPEECH_SIZE);
    }
    int title=state==READY?0:(state==SETUP || state==PICK_BRUSH)?9:state==EDIT?10+dental[tooth_at(edit_pos)]:
              state==PAUSE?7:state==DONE?8:area+1;
    if(state==RUN) {
        int angle=face_angle(area,phase);
        title=13+area+(angle>=2?6:0);
        // The motor alternates the bristle pattern without moving the handle.
        int bank=brush==ELECTRIC && (frame&4)?BRUSH_COUNT:brush;
        angle+=5*bank;
        if(loaded_angle!=angle) {
            copy(brushes+angle*3072,0x06010000+32*BRUSH,3072);
            loaded_angle=angle;
        }
    }
    if(state==OPTIONS) {
        int row=zone_mode+MODES*(setting==4);
        if(prev!=OPTIONS || field!=setting) {
            if(prev==OPTIONS) copy(settings[language]+setting*38400+240*24,0x06000000+240*24,240*88);
            else copy(settings[language]+setting*38400,0x06000000,38400);
        }
        if(prev!=OPTIONS || mode_row!=row)
            copy(mode_rows[language]+row*5760,0x06000000+240*112,5760);
        mode_row=row;
        field=setting;heading=-1;prev=OPTIONS;
        return;
    }
    if(title!=heading){
        const unsigned char *data=title>=13?surface_labels[language]+(title-13)*5760:
                                  title>=10?edit_titles[language]+(title-10)*5760:
                                   title==9?setup_title[language]:headers[language]+title*5760;
        copy(data,0x06000000,5760);
        heading=title;
    }
    if(state==PAUSE || state==PICK_BRUSH) {
        int page=state==PAUSE?pause_page:brush;
        if(prev!=state || loaded_page!=page) {
            const unsigned char *data=state==PAUSE?pause_menu[language]:brush_menu[language];
            copy(data+page*240*136,0x06000000+5760,240*136);
        }
        loaded_page=page;
    } else if(state==SETUP) {
        int d=night+2*(focus==0),s=snacks+3*focus;
        if(prev!=SETUP || day_row!=d)
            copy(day_options[language]+d*9600,0x06000000+240*24,9600);
        if(prev!=SETUP || snack_row!=s) {
            copy(snack_options[language]+s*13440,0x06000000+240*64,13440);
            copy(setup_help[language],0x06000000+240*144,3840);
        }
        if(prev!=SETUP) copy(parade,0x06000000+240*120,5760);
        day_row=d;
        snack_row=s;
    } else {
        if(prev==SETUP || prev==OPTIONS || prev==PAUSE || prev==PICK_BRUSH) {
            copy(MOUTH+2880,0x06000000+5760,240*120);
            copy(night?evening:palette,0x05000000,sizeof(palette));
        } else if(dirty) refresh_crowns();
        if(prev!=state) {
            const unsigned char *footer=state==CHOOSE?(zone_mode==MANUAL?choices[language]:auto_hint[language]):state==READY?start_hint[language]:
                                        state==EDIT?edit_hint[language]:state==DONE?done_hint[language]:background+240*144;
            copy(footer,0x06000000+240*144,CHOICES_SIZE);
        }
        int b=state==DONE?2:0;
        if((state==READY || state==DONE) && b!=previous_button) {
            copy(buttons[language]+4096*b,0x06010000+32*BUTTON,4096);
            previous_button=b;
        }
    }
    prev=state;
}
static void draw(int state,int area,unsigned clean,unsigned ticks,unsigned frame) {
    unsigned phase=sweep_phase(area,ticks);
    used=0;
    contact(state,area,phase);
    update_crowns(state,frame);
    if(state==OPTIONS) settings_digits();
    else if(state==EDIT) editor(frame);
    else if(state==SETUP || state==PICK_BRUSH || state==READY) timer(round_seconds()*n_areas()*SECOND);
    else timer(state==DONE || (state==PAUSE && paused_from==DONE)?0:duration-ticks);
    if(state==SETUP) {
        int n=n_bugs();
        for(int i=0;i<n;i++) {
            int tile=BUGS+ROLE_TILES*(i%ROLES)+4*(((frame+i*7)>>5)&1);
            sprite(tile,120+(2*i-n+1)*10,131+tri((frame>>2)+i*4,4)/2);
        }
    } else if(state!=OPTIONS && state!=EDIT && state!=PAUSE && state!=PICK_BRUSH) {
        if(state==READY) button(65+tri(frame>>3,4)/2);
        if(state==CHOOSE) selector(area,clean,frame);
        if(state==DONE) {button(65+tri(frame>>3,4)/2);celebration(frame/2);}
        // OAM entries with smaller indices cover later entries. Keep a travelling
        // character in front of the handle, even while crossing the midline.
        if(state==RUN) {
            roadworks(area);
            for(int k=0;k<2;k++) {
                int i=fence[k].worker;
                if(fence[k].age && guarding(i)) actor(i,state,0,frame,0,phase);
            }
            if(meal>=0) munch(meal);
        }
        if(player>=0) play_loose(player);
        if(action.type) actor(action.src,state,0,frame,0,phase);
        if(state==RUN) scrub(area,phase,frame);
        residents(area,clean,state,frame,ticks,phase);
        if(state!=CHOOSE) {
            for(int a=0;a<6;a++)
                if((clean&(1u<<a)) && teeth_left(a)) sprite(STAR,23+a*38,state==DONE?132:149);
        }
    }
    for(unsigned j=used;j<128;j++) oam[j].y=0x200;
    unsigned progress=ticks*16/duration;
    vblank();
    copy(oam,0x07000000,sizeof(oam));
    screens(state,area,phase,frame);
    set_colours(state,area,clean,phase);
    meters(state,area,clean,progress);
    REG(0)=0x1140;
}
static void reset_game(void) {
    rng=night=snacks=focus=anim_clock=0;
    zone_mode=MANUAL;language=0;brush=NORMAL;
    seconds[0]=25;seconds[1]=2;seconds[2]=5;
    action.type=IDLE;
    reset_props();
    brush_tooth=-1;
    player=previous_player=-1;playtime=0;edit_pos=5;setting=0;
    for(int i=0;i<24;i++) {kind[i]=0;dental[i]=FIRM;painted[i]=0;}
    populate(0);
    king=-1;
}
static void adjust_time(int pos,int change) {
    int val=seconds[pos]+change;
    if(val>=(pos?0:20) && val<=(pos?30:60)) seconds[pos]=val;
}
// Pause pages 3 and 5 skip the disabled middle item. Skipped zones
// use the same bit mask as finished ones but never grant a star.
static int finished_zone(unsigned earned,int current,int direction) {
    for(int k=0;k<6;k++) {
        current=(current+direction+6)%6;
        if(earned&(1u<<current)) return current;
    }
    return -1;
}
static void pause_game(int from,unsigned clean) {
    paused_from=from;
    unsigned earned=clean&~skipped();
    pause_page=from==DONE?ASK_ZONE+finished_zone(earned,5,1):earned?CONTINUE:3;
    REG(0x80)=0;
}
static int pause_input(unsigned pressed,unsigned *clean,int *area) {
    unsigned earned=*clean&~skipped();
    int direction=(pressed&(UP|LEFT))?-1:1;
    if(pressed&START) return paused_from;
    if(pause_page<ASK_QUIT) {
        if(pressed&B) return paused_from;
        if(pressed&DIRECTIONS) {
            int row=pause_page%3;
            do row=(row+direction+3)%3; while(!earned && row==REDO);
            pause_page=row+(earned?0:3);
        } else if(pressed&A) {
            switch(pause_page%3) {
                case CONTINUE:return paused_from;
                case REDO:pause_page=ASK_ZONE+finished_zone(earned,5,1);break;
                case QUIT:pause_page=ASK_QUIT;break;
            }
        }
    } else if(pressed&B) {
        if(paused_from==DONE) return DONE;
        pause_page=(pause_page==ASK_QUIT?QUIT:REDO)+(earned?0:3);
    } else if(pause_page==ASK_QUIT) {
        if(pressed&A) return SETUP;
    } else if(pressed&DIRECTIONS) {
        pause_page=ASK_ZONE+finished_zone(earned,pause_page-ASK_ZONE,direction);
    } else if(pressed&A) {
        int a=pause_page-ASK_ZONE;
        // The residents and food still belong to their original teeth.
        // Remove only this star. Keep the current timer and animations.
        *clean&=~(1u<<a);
        if(paused_from==DONE) {*area=a;return CHOOSE;}
        return paused_from;
    }
    return PAUSE;
}
void game(void) {
    init();
    copy(background,0x02000000,sizeof(background));
    reset_game();
    unsigned ticks=0,frame=0,held=0,clean=0,clock=0,repeat=0;
    int state=READY,area=0,escaped=0;
    while(1){
        unsigned key=(~REG(0x130))&0x3ff;
        unsigned pressed=key&~held;
        if(key==held && key&DIRECTIONS) repeat++;else repeat=0;
        if((state==EDIT || state==OPTIONS) && repeat>=24 && repeat%6==0) pressed|=key&DIRECTIONS;
        held=key;
        int start_round=(state==SETUP && (pressed&START)) ||
                        (state==PICK_BRUSH && (pressed&(A|START)) && !(pressed&B));
        if(state==PAUSE) {
            state=pause_input(pressed,&clean,&area);
            if(state!=PAUSE) REG(0x80)=0x1166;
            if(state==SETUP) {
                ticks=clean=frame=escaped=0;
                action.type=IDLE;player=previous_player=-1;king=-1;
                reset_props();
                focus=night=snacks=0;
            } else if(paused_from==DONE && state==CHOOSE) {
                ticks=frame=escaped=0;
            }
        } else if(((state==RUN || state==CHOOSE) && (pressed&START)) ||
                  (state==DONE && (pressed&B))) {
            pause_game(state,clean);
            state=PAUSE;
        } else if((state==READY || state==OPTIONS) && (pressed&(L_KEY|R_KEY))) {
            language^=1;
            blip(1740,0x17,4);
        } else if((state==READY || state==SETUP || state==PICK_BRUSH || state==DONE) && (pressed&SELECT)) {
            origin=state==DONE?SETUP:state;
            if(state==DONE) {night=snacks=focus=0;clean=0;}
            state=OPTIONS;setting=0;frame=0;
            blip(1740,0x17,4);
        } else if(state==OPTIONS || state==EDIT) {
            if(pressed&(SELECT|START) || (state==OPTIONS && (pressed&B))) {
                state=origin;frame=0;
                if(state==READY) {populate(clock);king=-1;}
            } else if(state==OPTIONS) {
                if(pressed&UP) setting=(setting+4)%5;
                if(pressed&DOWN) setting=(setting+1)%5;
                if(setting<3) {
                    if(pressed&LEFT) adjust_time(setting,-1);
                    if(pressed&RIGHT) adjust_time(setting,1);
                    if(pressed&A) setting++;
                } else if(setting==4) {
                    if(pressed&LEFT) zone_mode=(zone_mode+MODES-1)%MODES;
                    if(pressed&(RIGHT|A)) zone_mode=(zone_mode+1)%MODES;
                } else if(pressed&A) {state=EDIT;frame=0;}
            } else if(pressed&B) state=OPTIONS;
            else {
                if(pressed&UP) edit_pos%=12;
                if(pressed&DOWN) edit_pos=12+edit_pos%12;
                if(pressed&(LEFT|RIGHT))
                    edit_pos=12*(edit_pos/12)+(edit_pos%12+(pressed&LEFT?11:1))%12;
                if(pressed&A) {
                    int i=tooth_at(edit_pos);
                    dental[i]=(dental[i]+1)%3;
                    blip(1790,0x17,3);
                }
            }
        } else if((state==READY || state==DONE) && (pressed&(START|A|DIRECTIONS))) {
            night=snacks=focus=0;
            ticks=frame=clean=0;
            state=SETUP;
            blip(1740,0x17,4);
        } else if(state==PICK_BRUSH) {
            if(pressed&B) {state=SETUP;focus=1;}
            else if(pressed&DIRECTIONS) {
                brush=(brush+((pressed&(LEFT|UP))?BRUSH_COUNT-1:1))%BRUSH_COUNT;
                blip(1740,0x17,4);
            }
        } else if(state==SETUP) {
            if(pressed&(UP|B)) focus=0;
            if(pressed&DOWN) focus=1;
            if(pressed&(LEFT|RIGHT)) {
                if(focus==0) night^=1;
                else snacks=(snacks+((pressed&LEFT)?2:1))%3;
                blip(1790,0x17,3);
            }
            if(pressed&A) {
                if(focus) state=PICK_BRUSH;
                else focus=1;
            }
        } else if(state==CHOOSE) {
            if(pressed&B && clean==skipped()) {
                state=SETUP;focus=1;player=-1;action.type=IDLE;
            } else {
                if(zone_mode==MANUAL && (pressed&DIRECTIONS)) {
                    int next=move_cursor(area,clean,pressed);
                    if(next!=area) {
                        if(action.type==FLEE) finish_trip();
                        player=-1;frame=0;escaped=0;blip(1850,0x17,3);
                    }
                    area=next;
                }
                for(int i=area*4;i<area*4+4;i++) rest_since[i]=anim_clock;
                if(action.type==FLEE && ++action.age>=34) finish_trip();
                if(!escaped && (frame>=8 || (pressed&A))) {flee(area,clean);escaped=1;}
                if(!action.type && frame%525==60) {
                    player=loose_player(area,clean,1,-1);playtime=0;
                } else if(player>=0 && frame%3!=2 && ++playtime>=192) player=-1;
                if((pressed&A) || (zone_mode!=MANUAL && frame>=PREVIEW)) {
                    player=-1;
                    unsigned occupied=0;
                    for(int i=4*area;i<4*area+4;i++) {
                        int present=kind[i] && !(action.type==FLEE && action.src==i);
                        resistance[i]=present?models[brush].hits[occupied++]:models[brush].passes;
                    }
                    reset_props();
                    state=RUN;
                    frame=0;
                    blip(1750,0x17,5);
                }
            }
        }
        if(start_round && (state==SETUP || state==PICK_BRUSH)) {
            populate(clock);
            area=0;clean=skipped();previous_player=-1;
            frame=0;escaped=0;
            if(clean==ALL) {origin=SETUP;state=EDIT;setting=3;clean=0;}
            else {
                area=next_area(-1,clean);
                state=CHOOSE;
            }
            blip(1740,0x17,4);
        }
        if(state==RUN && frame%3!=2) animate(area,clean,frame-frame/3);
        draw(state,area,clean,ticks,frame);
        clock++;
        if(state!=PAUSE) {frame++;if(!(frame&1)) anim_clock++;}
        if(state==RUN){
            ticks+=FRAME;
            if(ticks>=duration) {
                clean|=1u<<area;
                ticks=frame=0;
                action.type=IDLE;player=-1;escaped=0;reset_props();
                if(clean==ALL) {
                    state=DONE;
                    blip(1770,0x27,8);
                } else {
                    state=CHOOSE;
                    area=next_area(area,clean);
                    blip(1720,0x27,6);
                }
            }
        }
    }
}
