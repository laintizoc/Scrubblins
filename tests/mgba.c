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
static void check_highlight(int active) {
    for(int j=0;j<24;j++) {
        int x=positions[2*j], y=positions[2*j+1];
        int zone=(y<80?0:3)+(x<78?1:x>161?2:0);
        assert(zone==j/4);
        int pixel=(y/8*30+x/8)*64+(y%8)*8+x%8;
        int idx=gba->busRead8(gba,0x06000000+pixel);
        assert(idx>=1 && (idx-1)/6==zone);
        int bank=zone<active?12:zone==active?6:0;
        assert(gba->busRead16(gba,0x05000000+2*idx)==colors[bank+(idx-1)%6]);
    }
}
static void check_brush(int j) {
    for(int k=0;k<128;k++) {
        unsigned o=0x07000000+8*k;
        int y=gba->busRead16(gba,o);
        if((y&0x200) || (gba->busRead16(gba,o+4)&1023)!=BRUSH) continue;
        int x=gba->busRead16(gba,o+2);
        int head=(x&511)+((x&0x1000)?50:13);
        assert(abs(head-positions[2*j])<=6);
        assert(abs((y&255)+(j<12?1:31)-positions[2*j+1])<=2);
        return;
    }
    assert(0 && "Missing brush");
}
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
            out[j]=1+(t-BUGS)/24;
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
    int ready[24],first[24],next[24],current[24];
    assert(header()==0);
    check_round(ready,NULL);
    int last=0,start=0,done=0,checked=0;
    for(int f=1;f<=9100;f++) {
        run(1,f<=24?8:0);
        if(f%3==0) capture();
        if(f==500){
            layout(current);
            run(8,8);
            assert(header()==7);
            layout(next);
            assert(!memcmp(current,next,sizeof(current)));
            memcpy(paused,fb,sizeof(fb));
            run(95,0);
            assert(!memcmp(paused,fb,sizeof(fb)));
            run(1,8);
        }
        if(f==500 || f==501) continue;
        if(f==503) {
            layout(next);
            assert(!memcmp(current,next,sizeof(current)));
        }
        if(f%30==0) layout(current);
        // Compare the elapsed frames between the first label and each change.
        int h=header();
        if(checked<24 && f==185+checked*373) {
            assert(h==1+checked/4);
            check_brush(checked++);
        }
        if(h!=last) {
            if(!last) start=f;
            printf("Frame %d, header %d\n",f,h);
            assert(h==(last==6?8:last+1));
            int groups=h==8?6:h-1;
            double seconds=(f-start)*280896.0/16777216;
            assert(seconds>=groups*25-0.04 && seconds<=groups*25+0.04);
            check_highlight(groups);
            assert(count(STAR,CONFETTI)==groups);
            if(!groups) check_round(first,ready);
            layout(current);
            for(int j=0;j<24;j++)
                assert(current[j]==(j<groups*4?0:first[j]));
            if(h==8) done=f;
            last=h;
        }
    }
    assert(done>start && start<5 && checked==24);
    run(12,8);
    assert(header()==1);
    check_round(next,first);
    for(int i=0;i<35;i++) {run(3,0);capture();}
    if(recording) fclose(recording);
    // A fresh boot with a different START time must vary the first round too.
    gba->reset(gba);
    run(83,0);
    run(6,8);
    assert(header()==1);
    check_round(next,NULL);
    assert(memcmp(next,first,sizeof(first))!=0);
    gba->deinit(gba);
    mLogFilterDeinit(&filter);
    printf("Passed. %.3f seconds of active brushing.\n",(done-start)*280896.0/16777216);
    return 0;
}
