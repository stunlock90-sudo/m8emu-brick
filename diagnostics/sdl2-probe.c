#include <SDL.h>
#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define PROBE_TIMEOUT_SECONDS 15

static void timeout_handler(int signal_number) {
    (void)signal_number;
    static const char message[] = "\nFATAL: probe exceeded its 15-second watchdog; exiting immediately.\n";
    (void)write(STDERR_FILENO, message, sizeof(message) - 1);
    _exit(124);
}
static void print_sdl_version(const char *stage) {
    SDL_version compiled, linked;
    SDL_VERSION(&compiled);
    SDL_GetVersion(&linked);
    printf("[%s] SDL headers=%u.%u.%u runtime=%u.%u.%u\n", stage,
        compiled.major, compiled.minor, compiled.patch,
        linked.major, linked.minor, linked.patch);
}
static int run_video(void) {
    int count = SDL_GetNumVideoDrivers();
    printf("[video] compiled drivers=%d\n", count);
    for (int i=0;i<count;++i) printf("[video] driver[%d]=%s\n",i,SDL_GetVideoDriver(i));
    if (SDL_InitSubSystem(SDL_INIT_VIDEO)!=0) {
        fprintf(stderr,"[video] SDL_InitSubSystem failed: %s\n",SDL_GetError()); return 1;
    }
    const char *driver=SDL_GetCurrentVideoDriver();
    printf("[video] selected driver=%s\n",driver?driver:"(none)");
    int displays=SDL_GetNumVideoDisplays();
    printf("[video] displays=%d\n",displays);
    for(int i=0;i<displays;++i){SDL_Rect b;if(SDL_GetDisplayBounds(i,&b)==0)
        printf("[video] display[%d]=%dx%d at %d,%d\n",i,b.w,b.h,b.x,b.y);
        else printf("[video] display[%d] bounds unavailable: %s\n",i,SDL_GetError());}
    SDL_Window *w=SDL_CreateWindow("m8emu-brick SDL2 diagnostic",
        SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,320,240,SDL_WINDOW_SHOWN);
    if(!w){fprintf(stderr,"[video] SDL_CreateWindow failed: %s\n",SDL_GetError());
        SDL_QuitSubSystem(SDL_INIT_VIDEO);return 1;}
    printf("[video] 320x240 window created; holding for 1.5 seconds\n");
    SDL_Delay(1500); SDL_DestroyWindow(w); SDL_QuitSubSystem(SDL_INIT_VIDEO);
    printf("[video] window destroyed; video subsystem shut down\n"); return 0;
}
static int run_input(void) {
    SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS,"1");
    if(SDL_InitSubSystem(SDL_INIT_JOYSTICK|SDL_INIT_GAMECONTROLLER)!=0){
        fprintf(stderr,"[input] SDL initialization failed: %s\n",SDL_GetError());return 1;}
    int n=SDL_NumJoysticks();printf("[input] joystick count=%d\n",n);
    for(int i=0;i<n;++i){const char *name=SDL_JoystickNameForIndex(i);
        SDL_JoystickGUID guid=SDL_JoystickGetDeviceGUID(i);char text[64];
        SDL_JoystickGetGUIDString(guid,text,sizeof(text));
        printf("[input] device[%d] name=%s guid=%s gamecontroller=%s\n",i,
            name?name:"(unknown)",text,SDL_IsGameController(i)?"yes":"no");}
    SDL_QuitSubSystem(SDL_INIT_GAMECONTROLLER|SDL_INIT_JOYSTICK);
    printf("[input] input subsystem shut down (no buttons remapped or polled)\n");return 0;
}
static int run_audio(void) {
    int n=SDL_GetNumAudioDrivers();printf("[audio] compiled drivers=%d\n",n);
    for(int i=0;i<n;++i)printf("[audio] driver[%d]=%s\n",i,SDL_GetAudioDriver(i));
    if(SDL_InitSubSystem(SDL_INIT_AUDIO)!=0){
        fprintf(stderr,"[audio] SDL_InitSubSystem failed: %s\n",SDL_GetError());return 1;}
    const char *driver=SDL_GetCurrentAudioDriver();
    printf("[audio] selected driver=%s\n",driver?driver:"(none)");
    int devices=SDL_GetNumAudioDevices(0);printf("[audio] playback devices=%d\n",devices);
    for(int i=0;i<devices;++i)printf("[audio] device[%d]=%s\n",i,SDL_GetAudioDeviceName(i,0));
    SDL_AudioSpec wanted,obtained;SDL_zero(wanted);SDL_zero(obtained);
    wanted.freq=48000;wanted.format=AUDIO_S16SYS;wanted.channels=2;
    wanted.samples=256;wanted.callback=NULL;
    SDL_AudioDeviceID d=SDL_OpenAudioDevice(NULL,0,&wanted,&obtained,SDL_AUDIO_ALLOW_ANY_CHANGE);
    if(!d){fprintf(stderr,"[audio] SDL_OpenAudioDevice failed: %s\n",SDL_GetError());
        SDL_QuitSubSystem(SDL_INIT_AUDIO);return 1;}
    printf("[audio] opened format: rate=%d format=0x%x channels=%u samples=%u\n",
        obtained.freq,obtained.format,obtained.channels,obtained.samples);
    SDL_PauseAudioDevice(d,1);SDL_CloseAudioDevice(d);SDL_QuitSubSystem(SDL_INIT_AUDIO);
    printf("[audio] device closed without playing audio; subsystem shut down\n");return 0;
}
static void usage(const char *p){fprintf(stderr,
    "Usage: %s --mode video|input|audio|all [--log FILE]\n"
    "video creates/shows/destroys a 320x240 window; input enumerates devices;\n"
    "audio opens/closes the default playback device silently; all runs sequentially.\n",p);}
int main(int argc,char **argv){
    const char *mode=NULL,*log_path=NULL;
    for(int i=1;i<argc;++i){if(!strcmp(argv[i],"--mode")&&i+1<argc)mode=argv[++i];
        else if(!strcmp(argv[i],"--log")&&i+1<argc)log_path=argv[++i];
        else if(!strcmp(argv[i],"--help")){usage(argv[0]);return 0;}
        else{usage(argv[0]);return 2;}}
    if(!mode||(strcmp(mode,"video")&&strcmp(mode,"input")&&strcmp(mode,"audio")&&strcmp(mode,"all"))){
        usage(argv[0]);return 2;}
    if(log_path){if(!freopen(log_path,"a",stdout)){fprintf(stderr,"Cannot open log %s: %s\n",log_path,strerror(errno));return 2;}
        if(!freopen(log_path,"a",stderr)){fprintf(stdout,"Cannot redirect stderr: %s\n",strerror(errno));return 2;}}
    setvbuf(stdout,NULL,_IOLBF,0);setvbuf(stderr,NULL,_IOLBF,0);
    signal(SIGALRM,timeout_handler);alarm(PROBE_TIMEOUT_SECONDS);
    printf("m8emu-brick SDL2 probe starting\n[system] pid=%ld mode=%s\n",(long)getpid(),mode);
    print_sdl_version("startup");int result=0;
    if(!strcmp(mode,"video"))result=run_video();
    else if(!strcmp(mode,"input"))result=run_input();
    else if(!strcmp(mode,"audio"))result=run_audio();
    else{result|=run_video();result|=run_input();result|=run_audio();}
    alarm(0);SDL_Quit();printf("m8emu-brick SDL2 probe finished: %s\n",result?"FAIL":"PASS");
    return result?1:0;
}
