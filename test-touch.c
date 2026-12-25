#define _GNU_SOURCE
#include <SDL.h>
#include <assert.h>
static SDL_Event events[16];
static unsigned count;
static int record_event(SDL_Event *event){assert(count<16);events[count++]=*event;return 1;}
#define SDL_PushEvent record_event
#define SDL_GetTicks() 1
#include "fluid_touch.c"
int main(void){
    view=(SDL_Rect){26,0,427,320};
    ax.maximum=479;ay.maximum=319;
    for(int i=0;i<SLOTS;i++)slot[i].id=-1;
    slot[0].id=42;slot[0].x=0;report();
    slot[0].x=160;report();release();assert(!count);
    slot[0].x=26;report();
    assert(count==1 && events[0].type==SDL_FINGERDOWN && events[0].tfinger.x==0);
    slot[0].x=452;slot[0].y=319;report();
    assert(count==2 && events[1].tfinger.x==1 && events[1].tfinger.y==1);
    struct input_event dropped_event={.type=EV_SYN,.code=SYN_DROPPED};
    handle(&dropped_event);
    dropped_event.code=SYN_REPORT;
    handle(&dropped_event);
    assert(count==3 && events[2].type==SDL_FINGERUP && !down);
    puts("PASS border suppression, corner mapping, lost input recovery");
}

