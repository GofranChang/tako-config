#!/usr/bin/env python3
"""Test actual generated scroll scaling: python test.py BUILD/.../input_processor_drag_scroll.c"""
import re
import subprocess
import sys
import tempfile
from pathlib import Path
source = Path(sys.argv[1]).read_text()
functions = []
for name in ('clamp_to_i16', 'abs64', 'apply_scroll_curve', 'scale_scroll_value'):
    match = re.search(r'static (?:int32_t|int64_t) ' + name + r'\([^;]+?\)\s*\{', source)
    assert match, name
    end, depth = match.end(), 1
    while depth:
        depth += (source[end] == '{') - (source[end] == '}')
        end += 1
    functions.append(source[match.start():end])
prelude = r'''
#include <stdint.h>
#include <stdbool.h>
#include <assert.h>
#define ARG_UNUSED(x) (void)(x)
#define INPUT_REL_HWHEEL 6
#define ZMK_POINTING_SPEED_Q16_SCALE 65536
#define ZMK_POINTING_SPEED_TARGET_SCROLL 1
struct input_event { int code; int32_t value; };
struct zmk_input_processor_state { int unused; };
struct drag_scroll_config { uint16_t scroll_min_step,scroll_max_delta,scroll_curve_deadzone,scroll_curve_accel_multiplier,scroll_curve_accel_divisor; };
struct drag_scroll_data { int64_t wheel_fraction,hwheel_fraction; uint32_t scroll_session; uint8_t scroll_layer; };
static uint32_t generation, layer, speed = 65536;
static uint32_t tako_scroll_axis_generation(void) { return generation; }
static uint32_t zmk_keymap_highest_layer_active(void) { return layer; }
static uint32_t zmk_pointing_speed_get_multiplier_q16(int unused) { (void)unused; return speed; }
'''
test = r'''
int main(void) {
 struct drag_scroll_config cfg={.scroll_min_step=1};
 struct drag_scroll_data data={0};
 struct input_event ev={.code=8,.value=1};
 int total=0;
 for(int i=0;i<100;i++){ ev.value=1;total+=scale_scroll_value(&ev,1,4,&cfg,0,&data); }
 assert(total==25);
 total=0;
 for(int i=0;i<100;i++){ ev.value=-1;total+=scale_scroll_value(&ev,1,4,&cfg,0,&data); }
 assert(total==-25);
 speed=6554; total=0;
 for(int i=0;i<400;i++){ ev.value=1;total+=scale_scroll_value(&ev,1,4,&cfg,0,&data); }
 assert(total==10); /* low A/G speed must still accumulate */
 generation++;speed=65536;
 ev.value=3; assert(scale_scroll_value(&ev,1,4,&cfg,0,&data)==0);
 ev.code=6;ev.value=1; assert(scale_scroll_value(&ev,1,4,&cfg,0,&data)==0);
 ev.code=8; assert(scale_scroll_value(&ev,1,4,&cfg,0,&data)==1);
 ev.value=3;assert(scale_scroll_value(&ev,1,4,&cfg,0,&data)==0);
 layer=5;ev.value=1;assert(scale_scroll_value(&ev,1,4,&cfg,0,&data)==0);
 generation++;ev.value=1;assert(scale_scroll_value(&ev,1,4,&cfg,0,&data)==0);
 ev.value=40;assert(scale_scroll_value(&ev,1,4,&cfg,0,&data)==10);
 return 0;
}
'''
with tempfile.TemporaryDirectory() as directory:
    p=Path(directory)
    (p/'test.c').write_text(prelude+'\n'.join(functions)+test)
    subprocess.run(['cc','-std=c99','-Wall','-Wextra','-Werror','-fsanitize=undefined',str(p/'test.c'),'-o',str(p/'test')],check=True)
    subprocess.run([str(p/'test')],check=True)
print('Generated scroll scaling: small/negative/low-speed/axis/session/layer/linear checks passed')
