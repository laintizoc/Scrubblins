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
    for(int i=0;i<20;i++) {run(3,0x3f7);capture();}
    assert(header()==0 && count(BUGS,SHINE)==24);
    int last=0,start=0,done=0;
    for(int f=1;f<=7300;f++) {
        run(1,f<=24?8:0);
        if(f%3==0) capture();
        if(f==500){
            run(8,8);
            assert(header()==7);
            memcpy(paused,fb,sizeof(fb));
            run(95,0);
            assert(!memcmp(paused,fb,sizeof(fb)));
            run(1,8);
        }
        if(f==500 || f==501) continue;
        // Compare the elapsed frames between the first label and each change.
        int h=header();
        if(h!=last) {
            if(!last) start=f;
            printf("Frame %d, header %d\n",f,h);
            assert(h==(last==6?8:last+1));
            int groups=h==8?6:h-1;
            double seconds=(f-start)*280896.0/16777216;
            assert(seconds>=groups*20-0.04 && seconds<=groups*20+0.04);
            assert(count(STAR,CONFETTI)==groups);
            assert(count(BUGS,SHINE)==24-4*groups);
            if(h==8) done=f;
            last=h;
        }
    }
    assert(done>start && start<5);
    run(12,8);
    assert(header()==1 && count(BUGS,SHINE)==24);
    if(recording) fclose(recording);
    gba->deinit(gba);
    mLogFilterDeinit(&filter);
    printf("Passed. %.3f seconds of active brushing.\n",(done-start)*280896.0/16777216);
    return 0;
}
