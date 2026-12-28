#ifndef SENSOR_TASK_H
#define SENSOR_TASK_H

#include <stdint.h>
#include "adc.h"

result_t sensor_task_init();

uint16_t get_adc_value(adc_type_t type);

#endif
