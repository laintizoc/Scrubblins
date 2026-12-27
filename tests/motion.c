/* Off-device regression tests for the actual event, sprite and brush routines.
   No GBA registers are accessed. */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../game.c"

static Object find_tile(int first,int end) {
    for(unsigned n=0;n<used;n++)
        if(oam[n].tile>=first && oam[n].tile<end) return oam[n];
    assert(0);
    return oam[0];
}
static void check_brush(int area) {
    for(int k=0;k<4;k++) resistance[4*area+k]=12;
    int prev=-1;
    for(unsigned ticks=0;ticks<duration;ticks+=FRAME) {
        used=0;
        scrub(area,sweep_phase(ticks),ticks/FRAME);
        Object head=find_tile(BRUSH,HANDLE);
        int x=(head.x&511)+(head.x&FLIPX?50:13);
        assert(prev<0 || abs(prev-x)<=2);
        prev=x;
    }
}
static unsigned stats[6];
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
        if(type!=HOP) assert(prev==to);
    }
}
int main(void) {
    unsigned triggers[]={125,470,840,1210};
    for(int trial=0;trial<1200;trial++) {
        night=trial%2;
        snacks=(trial/2)%3;
        populate(trial+1);
        unsigned clean=0;
        for(int step=0;step<6;step++) {
            int area=pick(6);
            while(clean&(1<<area)) area=(area+1)%6;
            if(trial<24) check_brush(area);
            for(int j=0;j<4;j++) check_event(area,clean,triggers[j]);
            clean|=1u<<area;
        }
    }
    for(int i=BORE;i<=REPEL;i++) assert(stats[i]>0);
    printf("1200 rounds passed. Drills %u, jumps %u, climbs %u, descents %u, refusals %u.\n",
           stats[BORE],stats[HOP],stats[CLIMB],stats[DESCEND],stats[REPEL]);
}
