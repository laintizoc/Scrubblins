/* Integration test on the unmodified .gba using libmgba 0.10. */
#include <mgba/flags.h>
#include <mgba/core/core.h>
#include <mgba/core/log.h>
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "../build/art.h"

static struct mCore *gba;
static color_t fb[240*160], paused[240*160];
static FILE *recording;
static void run(int frames,int keys) {
    gba->setKeys(gba,keys);
    for(int f=0;f<frames;f++) gba->runFrame(gba);
}
static void capture(void) {
    if(recording) fwrite(fb,sizeof(fb),1,recording);
}
static int header(void) {
    for(int n=0;n<9;n++){
        const unsigned char *data=headers+5760*n;
        int i=0;
        // Only sample tiles in the text area, excluding the clock.
        for(i=2000;i<3800;i+=7)
            if(gba->busRead8(gba,0x06000000+i)!=data[i]) break;
        if(i>=3800) return n;
    }
    return -1;
}
static int count(int first,int end) {
    int result=0;
    for(int i=0;i<128;i++){
        unsigned o=0x07000000+8*i;
        if(gba->busRead16(gba,o)&0x200) continue;
        int t=gba->busRead16(gba,o+4)&1023;
        if(t>=first && t<end) result++;
    }
    return result;
}
// Verify actual BG tiles and palette on each tooth, independent of the path.
static void check_highlight(int active,unsigned clean) {
    for(int j=0;j<24;j++) {
        int x=positions[2*j], y=positions[2*j+1];
        int zone=(y<80?0:3)+(x<78?1:x>161?2:0);
        assert(zone==j/4);
        int pixel=(y/8*30+x/8)*64+(y%8)*8+x%8;
        int idx=gba->busRead8(gba,0x06000000+pixel);
        assert(idx>=1 && (idx-1)/6==zone);
        int bank=(clean&(1u<<zone))?12:zone==active?6:0;
        assert(gba->busRead16(gba,0x05000000+2*idx)==colors[bank+(idx-1)%6]);
    }
}
static int check_brush(int area) {
    for(int k=0;k<128;k++) {
        unsigned o=0x07000000+8*k;
        int y=gba->busRead16(gba,o);
        if((y&0x200) || (gba->busRead16(gba,o+4)&1023)!=BRUSH) continue;
        int x=gba->busRead16(gba,o+2);
        int head=(x&511)+((x&0x1000)?50:13);
        assert(head>=(area%3==0?81:area%3==1?17:165));
        assert(head<=(area%3==0?158:area%3==1?74:222));
        assert(!!(x&0x2000)==(area>=3));
        int mask=0;
        for(int j=0;j<4;j++)
            if(abs(head-positions[8*area+2*j])<=6) mask|=1<<j;
        return mask;
    }
    assert(0 && "Missing brush");
    return 0;
}
// Verify actual screen occupancy including reaction and movement sprites.
static int resident_count(int clean,int active,int *moods) {
    int total=0;
    for(int k=0;k<128;k++) {
        unsigned o=0x07000000+8*k;
        int y=gba->busRead16(gba,o);
        if(y&0x200) continue;
        int t=gba->busRead16(gba,o+4)&1023;
        if(!((t>=BUGS && t<SHINE) || (t>=REACT && t<CROWN) || (t>=SWAY && t<TICKS) || (t>=YUCK && t<BAH))) continue;
        total++;
        int x=(gba->busRead16(gba,o+2)&511)+7;
        y=(y&255)+12;
        for(int i=0;i<24;i++) {
            if(abs(x-positions[i*2])>4 || abs(y-positions[i*2+1])>4) continue;
            assert(!(clean&(1<<(i/4))));
            if(i/4==active && t>=BUGS && t<SHINE && moods)
                *moods |= 1<<(((t-BUGS)/8)%6);
        }
    }
    return total;
}
static int tile(int i) {
    return gba->busRead16(gba,0x07000004+8*i)&1023;
}
static int clock_seconds(void) {
    return (tile(1)*60+tile(3)*10+tile(4))/8;
}
static void show(int frames,int keys) {
    for(int f=0;f<frames;f++){
        run(1,keys);
        if(f%3==2) capture();
    }
}
static void menu(int zone,unsigned clean,int duration) {
    assert(header()==zone+1);
    check_highlight(zone,clean);
    assert(count(POINTER,POINTER+8)==1 && !count(BRUSH,HANDLE));
    assert(clock_seconds()==duration);
}
int main(int argc,char **argv){
    assert(argc>=2);
    struct mStandardLogger logger;
    struct mLogFilter filter;
    mStandardLoggerInit(&logger);
    mLogFilterInit(&filter);
    filter.defaultLevels=mLOG_ERROR|mLOG_FATAL|mLOG_WARN;
    logger.d.filter=&filter;
    mLogSetDefaultLogger(&logger.d);
    gba=mCoreFind(argv[1]);
    assert(gba && gba->init(gba));
    mCoreInitConfig(gba,NULL);
    gba->setVideoBuffer(gba,fb,240);
    assert(mCoreLoadFile(gba,argv[1]));
    gba->reset(gba);
    if(argc>2) {
        recording=fopen(argv[2],"wb");
        assert(recording);
    }
    int level=argc>3?atoi(argv[3]):5;
    int seconds=25+level;
    run(60,0);
    show(45,0);
    assert(header()==0 && clock_seconds()==150 && count(HOLE,BUGS)==0);
    show(6,8);show(36,0);
    assert(clock_seconds()==150 && count(BUGS,SHINE)==6);
    if(level&1) {show(6,16);show(30,0);}
    show(6,1);show(18,0);
    for(int i=0;i<level/2;i++) {show(6,16);show(30,0);}
    assert(clock_seconds()==seconds*6 && count(BUGS,SHINE)==6+level);
    show(6,1);show(36,0);
    menu(0,0,seconds);
    assert(resident_count(0,-1,NULL)==6+level && count(HOLE,BUGS)==0);
    const int route[]={1,5,2,4,3,0}, keys[]={32,128,16,32,128,0};
    unsigned clean=0;
    int drills=0,climbs=0,ropes=0,refusals=0,holes=0;
    for(int z=0;z<6;z++) {
        int area=route[z];
        if(keys[z]) show(6,keys[z]);
        show(54,0);
        menu(area,clean,seconds);
        assert(count(REACT,CROWN)+count(SWAY,TICKS)>0);
        assert(count(STAR,CONFETTI)==1);
        int start=0,done=0,extra=0,coverage=0,passes=0,moods=0;
        for(int f=1;f<=1820;f++) {
            run(1,f<=12 || f>=seconds*60-45?1:f==108?32:0);
            if(f%3==0) capture();
            if(count(BRUSH,HANDLE)==0) {
                if(!start) continue;
                done=f;
                break;
            }
            if(!start) start=f;
            coverage|=check_brush(area);
            if(coverage==15) {passes++;coverage=0;}
            assert(header()==area+1);
            if(f%10==0) {
                resident_count(clean,area,&moods);
                climbs+=!!count(LADDER,ROPE);
                ropes+=!!count(ROPE,SLEEP);
                drills+=!!count(DRILL,LADDER);
                refusals+=!!count(YUCK,GRIP);
                holes+=!!count(HOLE,BUGS);
            }
            if(f==500 && !z) {
                for(int n=0;n<8;n++) {
                    run(1,8);
                    extra+=count(BRUSH,HANDLE);
                }
                assert(header()==7);
                int remain=clock_seconds();
                memcpy(paused,fb,sizeof(fb));
                run(95,0);
                assert(!memcmp(paused,fb,sizeof(fb)));
                for(int n=0;n<3;n++) {
                    run(1,n==0?8:0);
                    extra+=count(BRUSH,HANDLE);
                }
                assert(clock_seconds()==remain && header()==area+1);
            }
            if(f==880) assert(clock_seconds()==seconds-14);
        }
        double elapsed=(done-start+extra)*280896.0/16777216;
        printf("Area %d: %d traversals, %.3f seconds, mood mask %x\n",area,passes,elapsed,moods);
        assert(start>0 && start<5 && elapsed>seconds-0.01 && elapsed<seconds+0.02);
        assert(passes==12 && (moods&56)==56);
        clean|=1u<<area;
        show(15,1);
        show(30,0);
        if(z<5) {
            assert(count(POINTER,POINTER+8)==1 && clock_seconds()==seconds);
            assert(!(clean&(1u<<(header()-1))));
            assert(resident_count(clean,-1,NULL)>=5-z);
        }
    }
    printf("Drill %d, holes %d, ladders %d, ropes %d, refusals %d\n",drills,holes,climbs,ropes,refusals);
    assert(header()==8 && count(STAR,CONFETTI)==6 && !resident_count(63,-1,NULL));
    check_highlight(-1,63);
    assert(clock_seconds()==0);
    show(45,0);
    run(12,8);
    assert(clock_seconds()==150 && count(BUGS,SHINE)==6);
    if(recording) fclose(recording);
    // Check every combination, going back to settings before starting.
    for(int i=0;i<6;i++) {
        run(3,0);
        if(i) {
            run(4,64);run(4,0);run(4,16);run(4,0);
            run(4,128);run(4,0);
            if(!(i&1)){run(4,16);run(4,0);}
        }
        assert(clock_seconds()==(25+i)*6 && count(BUGS,SHINE)==6+i);
        run(5,8); run(5,0);
        menu(0,0,25+i);
        assert(resident_count(0,-1,NULL)==6+i && !count(HOLE,BUGS));
        run(4,2);
    }
    gba->deinit(gba);
    mLogFilterDeinit(&filter);
    puts("Passed.");
    return 0;
}
