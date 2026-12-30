#include <stdint.h>
#include "FreeRTOS.h"
#include "task.h"
#include "board.h"
#include "sensor_task.h"
#include "logger.h"


int main(void)
{
    if (board_init() != RESULT_OK) {
	// setting the clock fail bit
    }

    if (logger_init() != RESULT_OK) {
	// setting logger init fail
    }

    if (device_uptime_init() != RESULT_OK) {
	// device timer didn't set
    }

    //if (sensor_task_init() != RESULT_OK) {
	// setting the sensor init fail
    //}

    vTaskStartScheduler();
    for (;;) {}
}
