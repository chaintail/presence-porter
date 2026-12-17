#pragma once
#include <wiring_private.h>
// PA07 peripheral E = TC1/WO[1]. TC0 (tone) shares GCLK0.
struct Motor {
  uint16_t ticks(int us){
    return (uint64_t(F_CPU)*us+32000000)/64000000;
  }
  void begin(){
    MCLK->APBAMASK.reg |= MCLK_APBAMASK_TC1;
    GCLK->PCHCTRL[TC1_GCLK_ID].reg=GCLK_PCHCTRL_GEN_GCLK0 | GCLK_PCHCTRL_CHEN;
    while(!GCLK->PCHCTRL[TC1_GCLK_ID].bit.CHEN){}
    auto &tc=TC1->COUNT16;
    tc.CTRLA.reg=TC_CTRLA_SWRST;
    while(tc.SYNCBUSY.reg){}
    tc.CTRLA.reg=TC_CTRLA_MODE_COUNT16|TC_CTRLA_PRESCALER_DIV64;
    tc.WAVE.reg=TC_WAVE_WAVEGEN_MPWM;
    tc.CC[0].reg=ticks(20000)-1;
    tc.CC[1].reg=ticks(1500);
    while(tc.SYNCBUSY.reg){}
    pinPeripheral(D2,PIO_TIMER);
    tc.CTRLA.bit.ENABLE=1;
    while(tc.SYNCBUSY.reg){}
  }
  void writeMicroseconds(int us){
    static int last=1500;
    if(last!=us){TC1->COUNT16.CCBUF[1].reg=ticks(us); last=us;}
  }
};
