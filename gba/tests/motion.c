/* Off-device regression tests for the actual event, sprite and brush routines.
   No GBA registers are accessed. */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../src/game.c"

static Object find_tile(int first,int end) {
    for(unsigned n=0;n<used;n++)
        if((oam[n].tile&1023)>=first && (oam[n].tile&1023)<end) return oam[n];
    assert(0);
    return oam[0];
}
static void check_brush(int area) {
    for(int k=0;k<4;k++) resistance[4*area+k]=12;
    int prev=-1;
    for(unsigned ticks=0;ticks<duration;ticks+=FRAME) {
        used=0;
        scrub(area,sweep_phase(area,ticks),ticks/FRAME);
        Object head=find_tile(BRUSH,HANDLE);
        int x=(head.x&511)+(head.x&FLIPX?50:13);
        assert(prev<0 || abs(prev-x)<=2);
        prev=x;
    }
}
static unsigned stats[FLEE+1];
static void check_event(int area,unsigned clean,unsigned f) {
    unsigned char before[24];
    memcpy(before,kind,24);
    animate(area,clean,f);
    if(!action.type) return;
    int type=action.type,src=action.src,dst=action.dst;
    int from=positions[src*2+1],to=positions[dst*2+1];
    int prev=from,grimace=0,looks=0;
    stats[type]++;
    assert(src/4!=area && dst/4!=area);
    assert(before[src] && !(clean&(1u<<(src/4))));
    assert((type==REPEL)==!!(clean&(1u<<(dst/4))));
    if(type==REPEL) assert(last_event!=REPEL);
    int royal=src==king;
    while(action.type) {
        assert(action.age<250);
        used=0;
        actor(src,RUN,0,f,0,0);
        if(type==DESCEND || type==CLIMB) {
            Object o=action.age>=20 && action.age<LAND?
                find_tile(GRIP,PROFILE):find_tile(BUGS,SHINE);
            int y=(o.y&255)+12;
            if(action.age<=LAND) {
                if(type==DESCEND) assert(y>=prev);
                else assert(y<=prev);
                assert(abs(y-prev)<=2);
            }
            if(action.age>=LAND) assert(abs(y-to)<=2);
            prev=y;
        }
        if(type==REPEL) {
            for(unsigned n=0;n<used;n++) {
                int t=oam[n].tile;
                if(t>=YUCK && t<GRIP) {
                    assert(t==YUCK+8*(before[src]-1));
                    find_tile(BAH,BAH+16);
                    grimace++;
                }
                if(t>=PROFILE && t<BAH) looks++;
            }
        }
        animate(area,clean,++f);
    }
    if(type==REPEL) assert(grimace>=120 && looks>=80);
    if(type==REPEL || type==BORE) assert(!memcmp(before,kind,24));
    else {
        assert(!before[dst] && !kind[src] && kind[dst]==before[src]);
        assert(population(src/4)>=1 && population(dst/4)<=3);
        if(royal) assert(king==dst);
        if(type==CLIMB || type==DESCEND) assert(prev==to);
    }
}
static void check_specials(void) {
    reset_game();
    assert(round_seconds()==25);
    for(int k=0;k<2;k++) {
        night=k;
        seconds[0]=29;seconds[1]=7;seconds[2]=9;
        snacks=0;assert(round_seconds()==29 && n_bugs()==6);
        snacks=1;assert(round_seconds()==36 && n_bugs()==8);
        snacks=2;assert(round_seconds()==38 && n_bugs()==10);
    }
    for(int t=0;t<200;t++) {
        for(int i=0;i<24;i++) dental[i]=pick(3);
        populate(t);
        int n=0;
        for(int i=0;i<24;i++) {
            if(dental[i]==GAP) assert(!kind[i] && !crumb[i]);
            if(crumb[i]) assert(i%4!=3 && dental[i+1]!=GAP);
            n+=kind[i]!=0;
        }
        assert(n==n_bugs());
    }
    memset(dental,GAP,sizeof dental);
    populate(1); assert(!n_bugs() && skipped()==ALL && !n_areas());
    dental[10]=FIRM;
    populate(2); assert(kind[10] && n_areas()==1 && skipped()==59);
    memset(dental,0,sizeof dental);
    memset(kind,0,sizeof kind);
    kind[0]=1; king=0;
    flee(0,2);assert(!action.type);
    dental[4]=GAP;flee(0,0);assert(!action.type);
    dental[4]=FIRM;kind[4]=2;flee(0,0);assert(!action.type);
    kind[4]=0;flee(0,0);assert(action.type==FLEE && action.dst==4);
    for(int i=0;i<34;i++) animate(0,0,i);
    assert(kind[4]==1 && !kind[0] && king==4);
    dental[5]=GAP;
    start_event(0,0,1);
    assert(action.type==VAULT && action.dst==6);
    for(int i=0;i<122;i++) {
        used=0;actor(4,RUN,0,i,0,0);find_tile(LINK,LINK+2);assert(used<40);
        animate(0,0,i);
    }
    assert(kind[6] && !kind[4] && !kind[5] && king==6);
    for(int id=4;id<=5;id++) for(int jaw=0;jaw<=1;jaw++) {
        int i=1+jaw*12;
        dental[i]=LOOSE;kind[i]=id;player=i;
        int a=0,b=0;
        for(playtime=0;playtime<192;playtime++) {
            used=0;play_loose(i);assert(used<70);
            if(id==4) find_tile(SEAT,SEAT+2);
            a+=tilt(i)==-2;b+=tilt(i)==2;
        }
        assert(a && b);
    }
    puts("Timing, gaps, escape, pole vault and both loose-tooth animations passed.");
    reset_game();
}

static void check_brush_layouts(void) {
    unsigned passes=models[brush].passes,turn=models[brush].bite_passes*PASS;
    for(int a=0;a<6;a++) for(int layout=0;layout<80;layout++) {
        int base=a*4,bits=layout;
        for(int k=0;k<4;k++,bits/=3) {
            dental[base+k]=bits%3;
            kind[base+k]=dental[base+k]==GAP?0:3;
            resistance[base+k]=passes;
        }
        // Every combination of four teeth except the all-gap region (skipped).
        duration=20*SECOND;
        int visits[4]={0},angles[4]={0};
        unsigned old=0;
        for(unsigned t=0;t<duration;t+=FRAME) {
            unsigned phase=sweep_phase(a,t);
            assert(phase>=old && phase<passes*PASS);
            int brush_angle=face_angle(a,phase);
            assert(brush_angle>=0 && brush_angle<=4);
            if(a%3==0 || phase>=turn+480) assert(brush_angle==4);
            else if(phase<=turn-480) assert(brush_angle==0);
            old=phase;
            int pos=path_position(phase),i=base+pos/1024,u=pos%1024;
            int down=a<3?1:-1;
            visits[i-base]++;
            contact(RUN,a,phase);
            int angle=tilt(i);
            assert(angle>=-2 && angle<=2);
            angles[i-base]|=1<<(angle+2);
            used=0;scrub(a,phase,t/FRAME);
            Object head=find_tile(BRUSH,HANDLE);
            int x=(head.x&511)+(head.x&FLIPX?50:13);
            int y=(head.y&255)+(a>=3?28:3);
            if(dental[i]==GAP) {
                assert(used==2 && !angle);
                if(abs(u-512)<64) assert(down*(y-positions[2*i+1])>=9);
                if(i%4<3 && dental[i+1]==GAP && u>512) assert(gap_arc(i,u)==256);
                if(i%4>0 && dental[i-1]==GAP && u<512) assert(gap_arc(i,u)==256);
            } else if(dental[i]==LOOSE) {
                assert(used==4);
                if(u>=224 && u<800) {
                    assert(abs(x-positions[2*i])<=2);
                    assert(x-positions[2*i]==angle);
                }
            } else assert(!angle && used==5);
        }
        assert(sweep_phase(a,duration)==passes*PASS);
        for(int k=0;k<4;k++) if(dental[base+k]==LOOSE) {
            assert(angles[k]==31);
            for(int j=0;j<4;j++) if(dental[base+j]!=LOOSE)
                assert(visits[k]*10>visits[j]*14);
        }
        contact(CHOOSE,a,0);
        assert(brush_tooth==-1);
    }
}
static void check_soft_brushing(void) {
    reset_game();
    for(brush=0;brush<BRUSH_COUNT;brush++) check_brush_layouts();
    reset_game();
    puts("Soft strokes, tilt, arc and timing passed for all 3 brushes and 480 regional layouts.");
}

static void check_builders_and_meals(void) {
    reset_game();
    for(int jaw=0;jaw<2;jaw++) {
        int base=12*jaw,front=3*jaw;
        for(int edge=0;edge<2;edge++) {
            int side=front+1+edge;
            int a=base+(edge?3:0),b=base+(edge?8:4);
            for(int direction=0;direction<2;direction++) {
                reset_props();
                memset(kind,0,sizeof kind);
                int worker=direction?a:b,active=direction?side:front;
                kind[worker]=BUILDER;
                build_sites(active,1u<<(worker/4));
                assert(!fence[edge].age);
                build_sites(active,0);
                assert(fence[edge].worker==worker && !fence[1-edge].age);
                assert(guarding(worker) && setting_up(worker));
                for(int f=1;f<80;f++) build_sites(active,0);
                used=0;roadworks(active);
                Object sign=find_tile(FENCE,GUIDE);
                assert(abs((int)(sign.x&511)+7-(positions[2*a]+positions[2*b])/2)<=1);
                assert(!setting_up(worker));
            }
        }
        reset_props();
        memset(kind,0,sizeof kind);
        kind[base+4]=kind[base+8]=BUILDER;
        build_sites(front,0);
        assert(fence[0].age && fence[1].age);
        reset_props();
        assert(!fence[0].age && !fence[1].age);
    }
    memset(kind,0,sizeof kind);
    memset(crumb,0,sizeof crumb);
    kind[0]=HUNGRY;
    crumb[2]=3;
    assert(!pursue(0,0) && !pursue(4,1));
    assert(pursue(4,0) && action.src==0 && action.dst==1);
    finish_trip();
    assert(pursue(4,0) && action.src==1 && action.dst==2);
    finish_trip();
    snack(0,0); assert(meal<0);
    snack(4,1); assert(meal<0);
    snack(4,0); assert(meal==2 && food==2);
    for(int i=0;i<92;i++) {
        assert((crumb[2]!=0)==(i<46));
        used=0; munch(meal);find_tile(BITE,FENCE);
        snack(4,0);
    }
    assert(meal<0 && !crumb[2]);
    assert(!pursue(4,0));
    kind[2]=0;kind[0]=HUNGRY;
    dental[1]=GAP;crumb[2]=1;
    assert(pursue(4,0) && action.type==VAULT && action.dst==2);
    action.type=IDLE;
    kind[2]=3;
    assert(pursue(4,0) && action.dst!=2); // a detour via the other jaw is open
    action.type=IDLE;
    assert(!pursue(4,56)); // the entire lower jaw is now clean
    memset(crumb,0,sizeof crumb);crumb[12]=2;
    assert(pursue(4,0) && action.type==DESCEND && action.dst==12);
    action.type=IDLE;
    assert(!pursue(4,1u<<3));
    reset_game();
    puts("Builder borders, two barriers, snack routes, bite and clean exclusions passed.");
}

static void check_modes_and_sleep(void) {
    reset_game();
    assert(zone_mode==MANUAL && next_area(-1,0)==0);
    int order[]={1,0,2,4,3,5};
    for(zone_mode=MANUAL;zone_mode<MODES;zone_mode++) {
        for(int mask=0;mask<=ALL;mask++) {
            int clean=mask,current=-1;
            while(clean!=ALL) {
                int a=next_area(current,clean);
                assert(a>=0 && a<6 && !(clean&(1<<a)));
                if(zone_mode==ORDERED) {
                    int k=0;
                    while(clean&(1<<order[k])) k++;
                    assert(a==order[k]);
                }
                current=a;
                clean|=1<<a;
            }
            assert(next_area(current,clean)==-1);
        }
    }
    reset_game();
    memset(kind,0,24);
    kind[0]=2;
    for(anim_clock=0;anim_clock<660;anim_clock++) {
        assert(asleep(0)==(anim_clock>=300));
        if(asleep(0)) {
            start_event(1,0,0);
            assert(!action.type);
        }
    }
    reset_game();
}
int main(void) {
    check_modes_and_sleep();
    check_builders_and_meals();
    check_soft_brushing();
    check_specials();
    unsigned triggers[]={160,560};
    for(int trial=0;trial<1200;trial++) {
        night=trial%2;
        snacks=(trial/2)%3;
        populate(trial+1);
        unsigned clean=0;
        for(int step=0;step<6;step++) {
            int area=pick(6);
            while(clean&(1<<area)) area=(area+1)%6;
            reset_props();
            if(trial<24) check_brush(area);
            for(int j=0;j<2;j++) check_event(area,clean,triggers[j]);
            clean|=1u<<area;
        }
    }
    for(int i=BORE;i<=REPEL;i++) assert(stats[i]>0);
    printf("1200 rounds passed. Drills %u, jumps %u, climbs %u, descents %u, refusals %u.\n",
           stats[BORE],stats[HOP],stats[CLIMB],stats[DESCEND],stats[REPEL]);
}
