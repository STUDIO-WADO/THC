#ifndef __INF_TOUCH_H
#define __INF_TOUCH_H

#include "main.h"

typedef enum
{
    TOUCH_NONE = 0,
    TOUCH_UP,
} Touch_Type_Value;

Touch_Type_Value Inf_get_touch_value(void);

#endif
