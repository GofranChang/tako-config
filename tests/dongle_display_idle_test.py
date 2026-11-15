#!/usr/bin/env python3
"""Exercise actual dongle idle callbacks with a simulated clock, not a 30-minute wait."""
from pathlib import Path
import re
import subprocess
import tempfile
source=Path('config/boards/shields/tako/usb_display.c').read_text()
assert re.search(r'#define DONGLE_SCREEN_IDLE_MS 1800000U', source)
functions=[]
for name in ('dongle_screen_idle_ms','dongle_note_input','dongle_screen_timeout','dongle_screen_init','dongle_pointer_activity'):
    m=re.search(r'static (?:uint32_t|void|int) '+name+r'\([^;]*?\)\s*\{',source)
    assert m,name
    end=m.end();depth=1
    while depth:
        depth+=(source[end]=='{')-(source[end]=='}');end+=1
    functions.append(source[m.start():end])
prelude=r'''
#include <stdint.h>
#include <assert.h>
#define ARG_UNUSED(x) (void)(x)
#define DONGLE_SCREEN_IDLE_MS 1800000U
#define K_MSEC(x) (x)
#define K_NO_WAIT 0
struct k_work { int unused; };
struct delayed { uint32_t delay, calls; };
struct input_event { int32_t value; };
static struct delayed dongle_screen_expiry,display_policy_request;
static int32_t dongle_last_input,dongle_screen_blank;
typedef int32_t atomic_val_t;
static uint32_t now;
static uint32_t k_uptime_get_32(void){ return now; }
static void atomic_set(int32_t *p,int32_t v){ *p=v; }
static int32_t atomic_get(int32_t *p){ return *p; }
static void k_work_reschedule(struct delayed *p,uint32_t delay){ p->delay=delay;p->calls++; }
'''
test=r'''
int main(void){
 dongle_screen_init();assert(dongle_screen_expiry.delay==1800000);
 now=900000;dongle_note_input();
 now=1800000;dongle_screen_timeout(0);assert(dongle_screen_expiry.delay==900000);
 now=2700000;unsigned calls=display_policy_request.calls;
 dongle_screen_timeout(0);assert(display_policy_request.calls==calls+1);
 dongle_screen_blank=1;now++;
 struct input_event ev={.value=1};dongle_pointer_activity(&ev);
 assert(display_policy_request.calls==calls+2 && dongle_screen_idle_ms()==0);
 now+=100;ev.value=0;dongle_pointer_activity(&ev);assert(dongle_screen_idle_ms()==100);
 now=UINT32_MAX-100;dongle_note_input();now=100;
 assert(dongle_screen_idle_ms()==201);
 return 0;
}
'''
with tempfile.TemporaryDirectory() as d:
 p=Path(d);(p/'test.c').write_text(prelude+'\n'.join(functions)+test)
 subprocess.run(['cc','-std=c99','-Wall','-Wextra','-Werror','-fsanitize=undefined',str(p/'test.c'),'-o',str(p/'test')],check=True)
 subprocess.run([str(p/'test')],check=True)
print('Dongle screen timing: boot, ongoing input, 30-minute expiry, pointer wake and clock wrap passed')
