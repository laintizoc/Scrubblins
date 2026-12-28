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
static int missing=-1;
static void run(int frames,int keys) {
    gba->setKeys(gba,keys);
    for(int f=0;f<frames;f++) gba->runFrame(gba);
}
static void capture(void) {
    if(recording) fwrite(fb,sizeof(fb),1,recording);
}
static int surface,language;
static int header(void) {
    surface=-1;
    for(int n=0;n<21;n++){
        const unsigned char *data=n<9?headers[language]+5760*n:surface_labels[language]+5760*(n-9);
        int i=0;
        // Only sample tiles in the text area, excluding the clock.
        for(i=2000;i<3800;i+=7)
            if(gba->busRead8(gba,0x06000000+i)!=data[i]) break;
        if(i>=3800) {
            if(n<9) return n;
            surface=(n-9)/6;
            return 1+(n-9)%6;
        }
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

static int tooth_stage(int j) {
    for(int stage=0;stage<=12;stage++) {
        int ok=1;
        for(int k=0;k<6;k++)
            if(gba->busRead16(gba,0x05000000+2*(1+j*6+k))!=shades[stage*6+k]) {
                ok=0;break;
            }
        if(ok) return stage;
    }
    assert(0 && "Unknown enamel palette");
    return -1;
}
static void check_highlight(int active,unsigned clean) {

    for(int j=0;j<24;j++) {
        int x=positions[2*j], y=positions[2*j+1];
        int zone=(y<80?0:3)+(x<78?1:x>161?2:0);
        assert(zone==j/4);
        int pixel=(y/8*30+x/8)*64+(y%8)*8+x%8;
        int idx=gba->busRead8(gba,0x06000000+pixel);
        if(j==missing) {assert(idx>144 && tooth_stage(j)==0);continue;}
        assert(idx>=1 && (idx-1)/6==j);
        int stage=tooth_stage(j);
        assert(stage==((clean&(1u<<zone))?12:0));
    }
    assert(count(DOT,DOT+2)==((active>=0)?2:0));
}
static int fade_mask;
static void check_resident_palette(int sprite,int tile,int area) {
    int bank=gba->busRead16(gba,0x07000004+8*sprite)>>12;
    int id=(tile-BUGS)/24;
    assert(!(gba->busRead16(gba,0x07000000+8*sprite)&0x2000));
    if(bank<6) {assert(bank==id);return;}
    assert(bank<10 && area>=0);
    int slot=area*4+bank-6;
    int stage=tooth_stage(slot);
    for(int n=0;n<18;n++) {
        int ok=1;
        for(int k=0;k<16;k++)
            if(gba->busRead16(gba,0x05000200+32*bank+2*k)!=fades[288*id+16*n+k]) {
                ok=0;break;
            }
        if(ok) {
            assert(n>=stage);
            fade_mask|=1<<n;
            return;
        }
    }
    assert(0 && "Unknown resident palette");
}
// Match the actual crown in video memory to a complete tilt pose.
static int visible_pose(int i) {
    const unsigned short *rect=patches+5*i;
    int x0=rect[0],y0=rect[1],w=rect[2],h=rect[3];
    for(int pose=2;pose<=6;pose++) {
        const unsigned char *p=crowns+rect[4]*2+pose*w*h;
        int match=1;
        for(int y=y0;match && y<y0+h;y++) for(int x=x0;x<x0+w;x++) {
            int offset=(y/8*30+x/8)*64+(y%8)*8+x%8;
            if(gba->busRead8(gba,0x06000000+offset)!=*p++) { match=0;break; }
        }
        if(match) return pose;
    }
    assert(0 && "Invalid tooth patch");
    return 0;
}
static int lifts,on_gap;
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
        if(missing>=0 && area==missing/4) {
            int close=abs(head-positions[2*missing])<=2;
            if(close) {
                int bristles=(y&255)+(area>=3?28:3);
                int clearance=(positions[2*missing+1]-bristles)*(area>=3?1:-1);
                assert(clearance>=9);
                if(!on_gap) lifts++;
            }
            on_gap=close;
        }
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
        if(!((t>=BUGS && t<SHINE) || (t>=REACT && t<CROWN) || (t>=SWAY && t<TICKS) || (t>=YUCK && t<BAH) || (t>=BITE && t<FENCE))) continue;
        if(t>=BUGS && t<SHINE) check_resident_palette(k,t,active);
        total++;
        int x=(gba->busRead16(gba,o+2)&511)+7;
        y=(y&255)+12;
        for(int i=0;i<24;i++) {
            if(abs(x-positions[i*2])>4 || abs(y-positions[i*2+1])>4) continue;
            assert(!(clean&(1<<(i/4))));
            if(i/4==active && t>=BUGS && t<SHINE && moods)
                *moods |= 1<<(((t-BUGS)/4)%6);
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
static void check_tiles(unsigned addr, const unsigned char *want, int len) {
    for(int i=0;i<len;i++) assert(gba->busRead8(gba,addr+i)==want[i]);
}
static void check_title(int lang) {
    check_tiles(0x06000000, headers[lang], 5760);
    check_tiles(0x06000000+144*240,start_hint[lang],START_HINT_SIZE);
    check_tiles(0x06010000+32*BUTTON, buttons[lang],4096);
    check_tiles(0x06010000+32*BAH, speech[lang],SPEECH_SIZE);
}
static void check_language(void) {
    run(60,0);
    check_title(0);
    run(6,256);run(36,0);
    check_title(1);
    run(6,4);run(24,0);
    check_tiles(0x06000000,settings[1],240*112);
    run(6,512);run(12,0);
    check_tiles(0x06000000,settings[0],240*112);
    check_tiles(0x06000000+240*112,mode_rows[0],5760);
    run(6,256);run(12,0);
    run(6,8);run(24,0);
    check_title(1);
    run(6,8);run(24,0);
    check_tiles(0x06000000,setup_title[1],5760);
    check_tiles(0x06000000+240*144,setup_help[1],3840);
    run(6,8);run(30,0);
    check_tiles(0x06000000+240*144,choices[1],CHOICES_SIZE);
    run(6,1);run(60,0);
    check_tiles(0x06000000,surface_labels[1]+6*5760,5760);
    run(6,8);run(10,0);
    check_tiles(0x06000000,headers[1]+7*5760,5760);
    check_tiles(0x06000000+5760,pause_menu[1]+3*240*136,240*136);
    puts("DE/EN title, speech, settings, setup, selection, brush and pause passed.");
}
// Record actual game frames at one third of the video refresh rate.
static void preview(int english) {
    run(60,0);
    run(6,english?256:0);run(12,0);
    show(90,0);
    show(6,8);show(66,0);
    show(6,1);show(12,0);
    show(6,16);show(42,0);
    show(6,1);show(93,0); // brush choices
    show(6,1);
    show(6,32);show(90,0);
    show(6,1);show(834,0);
    run(810,0);
    show(75,0);
    show(6,8);show(30,0); // pause between zones
    show(6,128);show(54,0);
    show(6,1);show(84,0); // show the earned star, cancel with B
    show(6,2);show(12,0);
    show(6,8);show(24,0);
    show(6,1);show(285,0);
}
static void check_automatic(int random_order) {
    const int order[]={1,0,2,4,3,5};
    run(60,0);
    if(random_order) {run(6,256);run(12,0);language=1;}
    run(6,4); run(24,0); // SELECT
    run(6,64); run(24,0); // wrap to Zonen
    run(6,16); run(18,0);
    if(random_order) {run(6,16); run(18,0);}
    run(6,8); run(24,0);
    run(6,8); run(24,0);
    run(6,8); run(12,0);
    unsigned clean=0;
    for(int z=0;z<6;z++) {
        int area=header()-1;
        assert(area>=0 && area<6 && !(clean&(1u<<area)));
        if(!random_order) assert(area==order[z]);
        menu(area,clean,25);
        int wait=0,brushing=0;
        while(!count(BRUSH,HANDLE)) {
            assert(header()==area+1 && surface==-1 && wait<185);
            run(1,wait<5?16:0);
            wait++;
        }
        assert(z?wait==180:wait>=160 && wait<170);
        while(count(BRUSH,HANDLE)) {
            if(brushing%20==0) {
                assert(header()==area+1);
                int pose=(area%3==0 || brushing>500)?4:0;
                if(abs(brushing-500)>30) {
                    assert(surface==(pose==4));
                    for(int i=0;i<3072;i+=41)
                        assert(gba->busRead8(gba,0x06010000+32*BRUSH+i)==brushes[pose*3072+i]);
                }
            }
            run(1,0);
            assert(++brushing<1500);
        }
        assert(brushing==1494);
        clean|=1u<<area;
        printf("Auto area %d, preview %d, brushing %d frames.\n",area,wait,brushing);
    }
    assert(header()==8 && count(STAR,CONFETTI)==6 && clock_seconds()==0);
    check_highlight(-1,63);
    // Settings persist for a second game. A skips the preview.
    run(6,8);run(20,0);run(6,8);run(20,0);
    assert(!count(BRUSH,HANDLE));
    run(6,1);
    assert(count(BRUSH,HANDLE)==1 && clock_seconds()==25);
}
static void tap(int key) {
    run(4,key);run(6,0);
}
static void check_pause(int page) {
    assert(header()==7 && !count(BRUSH,HANDLE));
    check_tiles(0x06000000+5760,pause_menu[language]+page*240*136,240*136);
    capture();
}
// Exercise the actual menu and count contacts from VRAM, not from game.c.
static void check_model(int model) {
    int passes=(int[]){12,8,18}[model], base=(int[]){0,13,22}[model];
    run(60,0);
    tap(8);tap(1);tap(1);
    for(int k=0;k<model;k++) tap(128);
    check_tiles(0x06000000+5760,brush_menu[language]+model*240*136,240*136);
    capture();
    tap(2);
    assert(count(BUGS,SHINE)==6);
    tap(1);tap(1);
    menu(0,0,25);
    tap(32);menu(1,0,25);
    tap(8);check_pause(3);tap(128);check_pause(5);
    tap(1);check_pause(6);tap(2);tap(2);
    menu(1,0,25);
    int wait=0,frames=0,hit[4]={0};
    while(!count(BRUSH,HANDLE)) {run(1,1);assert(++wait<8);}
    while(count(BRUSH,HANDLE)) {
        if(frames%3==0) capture();
        if(frames==10 || frames==1000) {
            assert(header()==2 && surface==(frames==1000));
            int bank=model==1 && (frames&4)?3:model;
            check_tiles(0x06010000+32*BRUSH,brushes+(bank*5+4*surface)*3072,3072);
        }
        for(int j=0;j<4;j++) {
            int addr=0x05000000+2*(1+(4+j)*6);
            const unsigned short *expected=shades+(base+hit[j])*6;
            for(int i=0;i<6;i++) if(gba->busRead16(gba,addr+2*i)!=expected[i]) {
                assert(++hit[j]<=passes);
                expected+=6;
                break;
            }
            for(int i=0;i<6;i++) assert(gba->busRead16(gba,addr+2*i)==expected[i]);
        }
        run(1,0);assert(++frames<=1494);
    }
    assert(frames==1494);
    for(int j=0;j<4;j++) assert(hit[j]==passes);
    menu(2,2,25);
    tap(1);run(200,0);tap(8);check_pause(0);
    int remaining=clock_seconds();
    tap(128);check_pause(1);tap(1);check_pause(8);
    tap(16);check_pause(8); // only one earned star
    tap(1);
    assert(count(STAR,CONFETTI)==0 && count(BRUSH,HANDLE)==1);
    assert(header()==3 && clock_seconds()==remaining);
    for(int j=4;j<8;j++) assert(tooth_stage(j)==0);
    tap(8);check_pause(3);tap(64);tap(1);check_pause(6);
    tap(1);
    assert(count(BUGS,SHINE)==6 && clock_seconds()==150);
    tap(1);tap(1);
    check_tiles(0x06000000+5760,brush_menu[language]+model*240*136,240*136);
    tap(1);menu(0,0,25);
    printf("Brush %d: %d contacts per tooth in %d frames. Reopen, resume and reset passed.\n",model,passes,frames);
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
    if(argc>4 && (!strcmp(argv[4],"model") || !strcmp(argv[4],"language") || !strcmp(argv[4],"preview"))) {
        if(!strcmp(argv[4],"model")) check_model(atoi(argv[3]));
        else if(!strcmp(argv[4],"language")) check_language();
        else preview(atoi(argv[3]));
        fclose(recording);
        gba->deinit(gba);mLogFilterDeinit(&filter);
        return 0;
    }
    int level=argc>3?atoi(argv[3]):5;
    int strength=(level/2)*2;
    int seconds=25+strength+(level>=4);
    if(argc>4 && (!strcmp(argv[4],"ordered") || !strcmp(argv[4],"random"))) {
        check_automatic(!strcmp(argv[4],"random"));
        fclose(recording);
        gba->deinit(gba);mLogFilterDeinit(&filter);
        puts("Passed automatic.");
        return 0;
    }
    int custom=argc>4;

    run(60,0);
    show(45,0);
    assert(header()==0 && clock_seconds()==150 && count(HOLE,BUGS)==0);
    if(custom) {
        show(6,4);show(51,0);
        assert(count(NUM,GLASS)==4);
        show(6,16);show(18,0);  // 26
        show(6,128);show(15,0);
        show(6,16);show(15,0);  // +3
        show(6,128);show(15,0);
        show(6,16);show(18,0);  // +6
        show(6,128);show(18,0);
        show(6,1);show(24,0);
        show(6,1);show(45,0);  // loose upper left incisor
        show(6,16);show(12,0);
        show(6,128);show(12,0);
        show(6,1);show(45,0);  // loose lower right incisor
        show(6,16);show(9,0);
        show(6,16);show(9,0);
        show(6,16);show(9,0);  // lower right inner molar
        show(6,1);show(15,0);
        show(6,1);show(45,0);  // gap
        missing=21;
        show(6,2);show(24,0);
        show(6,8);show(42,0);
        assert(clock_seconds()==156);
        seconds+=1+(level>=2);
    }
    show(6,8);show(36,0);
    assert(clock_seconds()==(custom?156:150) && count(BUGS,SHINE)==6);
    if(level&1) {show(6,16);show(30,0);}
    show(6,1);show(18,0);
    for(int i=0;i<level/2;i++) {show(6,16);show(30,0);}
    assert(clock_seconds()==seconds*6 && count(BUGS,SHINE)==6+strength);
    show(6,1);show(15,0);
    check_tiles(0x06000000+5760,brush_menu[0],240*136);
    show(6,1);show(15,0);
    menu(0,0,seconds);
    assert(resident_count(0,-1,NULL)==6+strength && count(HOLE,BUGS)==0);
    const int route[]={1,5,2,4,3,0}, keys[]={32,128,16,32,128,0};
    unsigned clean=0;
    int barriers=0,bites=0;
    int drills=0,climbs=0,ropes=0,refusals=0,holes=0;
    for(int z=0;z<6;z++) {
        int area=route[z];
        if(keys[z]) show(6,keys[z]);
        show(54,0);
        menu(area,clean,seconds);
        int occupied=!!(count(REACT,CROWN)+count(SWAY,TICKS)+count(GRIP,PROFILE));
        assert(count(STAR,CONFETTI)==1);
        int start=0,done=0,extra=0,coverage=0,passes=0,moods=0;
        int angles=0;
        int previous[4]={0};
        for(int f=1;f<=seconds*60+40;f++) {
            run(1,f<=12 || f>=seconds*60-45?1:f==108?32:0);
            if(f%3==0) capture();
            if(count(BRUSH,HANDLE)==0) {
                if(!start) continue;
                done=f;
                break;
            }
            if(!start) start=f;
            coverage|=check_brush(area);
            if(f%4==0) {
                for(int j=0;j<4;j++) {
                    int stage=tooth_stage(4*area+j);
                    assert(stage==previous[j] || stage==previous[j]+1);
                    previous[j]=stage;
                }
            }
            if(custom && (area==0 || area==3) && f%4==0)
                angles|=1<<visible_pose(area==0?1:14);
            if(coverage==15) {passes++;coverage=0;}
            assert(header()==area+1);
            assert(surface>=0);
            if(area%3==0 || f>seconds*21) assert(surface==1);
            else if(f<seconds*19) assert(surface==0);
            if(f%10==0) {
                resident_count(clean,area,&moods);
                barriers+=count(FENCE,GUIDE);
                bites+=count(BITE,FENCE);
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
        assert(passes==12); if(occupied && moods) assert((moods&56)==56);
        if(custom && (area==0 || area==3)) {
            printf("Rendered crown poses: %x\n",angles);
            assert(angles==0x7c);
        }
        for(int j=0;j<4;j++) assert(previous[j]==(area*4+j==missing?0:12));
        clean|=1u<<area;
        show(15,1);
        show(30,0);
        if(z<5) {
            assert(count(POINTER,POINTER+8)==1 && clock_seconds()==seconds);
            assert(!(clean&(1u<<(header()-1))));
            resident_count(clean,-1,NULL);
        }
    }
    printf("Fence %d, eating %d\n",barriers,bites);
    printf("Drill %d, holes %d, ladders %d, ropes %d, refusals %d\n",drills,holes,climbs,ropes,refusals);
    printf("Resident fade mask: %x\n",fade_mask);
    for(int i=0;i<12;i++) assert(fade_mask&(1<<(i*17/11)));
    assert(header()==8 && count(STAR,CONFETTI)==6 && !resident_count(63,-1,NULL));
    check_highlight(-1,63);
    assert(clock_seconds()==0);
    show(45,0);
    tap(2);check_pause(7);tap(16);check_pause(8);
    tap(2);assert(header()==8 && count(STAR,CONFETTI)==6);
    tap(2);tap(16);tap(1);
    menu(1,61,seconds);
    tap(1);run(seconds*60,0);
    assert(header()==8 && count(STAR,CONFETTI)==6);
    run(12,8);
    assert(clock_seconds()==(custom?156:150) && count(BUGS,SHINE)==6);
    if(recording) fclose(recording);
    if(custom) {printf("Gap lifts: %d\n",lifts);assert(lifts==12);}
    if(custom) {gba->deinit(gba);mLogFilterDeinit(&filter);puts("Passed custom.");return 0;}
    // Check every combination, going back to settings before starting.
    for(int i=0;i<6;i++) {
        run(3,0);
        if(i) {
            run(4,64);run(4,0);run(4,16);run(4,0);
            run(4,128);run(4,0);
            if(!(i&1)){run(4,16);run(4,0);}
        }
        int expected=25+(i/2)*2+(i>=4);
        assert(clock_seconds()==expected*6 && count(BUGS,SHINE)==6+(i/2)*2);
        run(5,8); run(5,0);
        menu(0,0,expected);
        assert(resident_count(0,-1,NULL)==6+(i/2)*2 && !count(HOLE,BUGS));
        run(4,2);
    }
    gba->deinit(gba);
    mLogFilterDeinit(&filter);
    puts("Passed.");
    return 0;
}
