#ifndef BOARD_H
#define BOARD_H

#include "board_config.h"
#include "clock.h"
#include "gpio.h"
#include "uart.h"
#include "adc.h"


#define VOLATILE_REG(addr)	(* (volatile uint32_t*) (addr))

#define IS_PERIPHERAL_READY(condition) ({     \
    uint32_t cond_met = 0;                    \
    volatile uint32_t count = 0x0000FFFF;     \
    do {                                      \
        if (condition) {                      \
            cond_met = 1;                     \
            break;                            \
        }                                     \
        count--;                              \
    } while (count > 0);                      \
    cond_met;                                 \
})


typedef enum {
	BOARD_CLOCK_INIT_FAIL = (1 << 0),
} board_state_t;

result_t board_init();


#endif /* BOARD_H */
