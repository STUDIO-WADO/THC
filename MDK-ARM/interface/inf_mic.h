#ifndef __INF_MIC_H
#define __INF_MIC_H

#include "gpio.h"

typedef enum
{
    MIC_OFF = 0,
    MIC_ON  = 1,
}Mic_value;

Mic_value Inf_get_mic_value(void);

#endif
