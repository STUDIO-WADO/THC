#ifndef __COM_DEBUG_H
#define __COM_DEBUG_H

#include "usart.h"
#include "stdio.h"
#include "stdarg.h"

#define DUBUG_ENABLE 1

#ifdef DUBUG_ENABLE
    #define DEBUG_PRINTF(...) printf(__VA_ARGS__)

#else
    #define DEBUG_PRINTF(...)

#endif
#endif
