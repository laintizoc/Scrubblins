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
static int poses[24];
// Read the actual character and hole sprites from GBA object memory.
static int layout(int *out) {
    int total=0,holes[24]={0};
    memset(out,0,sizeof(int)*24);
    for(int i=0;i<128;i++){
        unsigned o=0x07000000+8*i;
        int y=gba->busRead16(gba,o);
        if(y&0x200) continue;
        int t=gba->busRead16(gba,o+4)&1023;
        if(t<HOLE || t>=SHINE) continue;
        int x=(gba->busRead16(gba,o+2)&511)+7;
        y=(y&255)+(t<BUGS?4:12);
        int j=0;
        while(j<24 && (abs(x-positions[2*j])>2 || abs(y-positions[2*j+1])>1)) j++;
        assert(j<24);
        if(t<BUGS) holes[j]++;
        else {
            assert(!out[j]);
            out[j]=1+(t-BUGS)/48;
            poses[j]=((t-BUGS)/8)%6;
            total++;
        }
    }
    for(int j=0;j<24;j++) assert(holes[j]==(out[j]!=0));
    return total;
}
static void check_round(int *out,const int *prev) {
    int total=layout(out);
    assert(total>=12 && total<=18);
    printf("%d residents: ",total);
    for(int a=0;a<24;a+=4) {
        int changes=0,occupied=0;
        for(int j=a;j<a+4;j++) {
            printf("%d",out[j]);
            if(out[j]) occupied++;
            if(prev) {
                if(out[j]) assert(out[j]!=prev[j]);
                if((out[j]==0)!=(prev[j]==0)) changes++;
            }
        }
        printf(" ");
        assert(occupied==2 || occupied==3);
        if(prev) assert(changes>0);
    }
    printf("\n");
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
static void menu(int zone,unsigned clean) {
    assert(header()==zone+1);
    check_highlight(zone,clean);
    assert(count(POINTER,POINTER+8)==1 && !count(BRUSH,HANDLE));
    assert(clock_seconds()==25);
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
    run(60,0);
    show(60,0);
    int ready[24],first[24],next[24],current[24];
    assert(header()==0 && clock_seconds()==150);
    check_round(ready,NULL);
    show(6,8);show(36,0);
    menu(0,0);
    check_round(first,ready);
    // Pick a non-default route, starting at upper left, then lower right.
    const int route[]={1,5,2,4,3,0}, keys[]={32,128,16,32,128,0};
    unsigned clean=0;
    for(int z=0;z<6;z++) {
        int area=route[z];
        if(keys[z]) show(6,keys[z]);
        show(54,0);
        menu(area,clean);
        layout(current);
        for(int j=0;j<24;j++)
            assert(current[j]==((clean&(1u<<(j/4)))?0:first[j]));
        assert(count(STAR,CONFETTI)==1);
        printf("Recording zone %d\n",area);
        int start=0,done=0,extra=0,coverage=0,passes=0,mood[4]={0};
        for(int f=1;f<=1510;f++) {
            // Held A and direction presses while brushing must not skip zones.
            run(1,f<=12 || f>=1450?1:f==108?32:0);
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
                layout(current);
                for(int j=0;j<24;j++){
                    if(j/4!=area){
                        assert(current[j]==((clean&(1u<<(j/4)))?0:first[j]));
                        if(current[j]) assert(poses[j]<3);
                    } else if(current[j]) {
                        int level=poses[j]<3?0:poses[j]-2;
                        assert(level>=mood[j%4]);
                        mood[j%4]=level;
                    }
                }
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
            if(f==880) assert(clock_seconds()==11);
        }
        double elapsed=(done-start+extra)*280896.0/16777216;
        printf("Area %d: %d full traversals, %.3f seconds\n",area,passes,elapsed);
        assert(start>0 && start<5 && elapsed>24.99 && elapsed<25.02);
        assert(passes==12);
        for(int i=0;i<4;i++) if(first[4*area+i]) assert(mood[i]==3);
        clean|=1u<<area;
        show(15,1);
        show(30,0);
        if(z<5) {
            assert(count(POINTER,POINTER+8)==1 && clock_seconds()==25);
            assert(!(clean&(1u<<(header()-1))));
        }
    }
    assert(header()==8 && count(STAR,CONFETTI)==6 && !layout(current));
    check_highlight(-1,63);
    assert(clock_seconds()==0);
    show(45,0);
    run(12,8);
    menu(0,0);
    check_round(next,first);
    if(recording) fclose(recording);
    gba->reset(gba);
    run(83,0);
    run(6,8);
    menu(0,0);
    check_round(next,NULL);
    assert(memcmp(next,first,sizeof(first))!=0);
    gba->deinit(gba);
    mLogFilterDeinit(&filter);
    puts("Passed.");
    return 0;
}
