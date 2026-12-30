#include "sensor_task.h"
#include "FreeRTOS.h"
#include "queue.h"
#include "device_uptime.h"
#include "board_config.h"
#include "logger.h"

#define SENSOR_TASK_PRIORITY	(2)
#define SENSOR_STACK_SIZE	(128U)
#define SENSOR_MEASURE_MS       (100U)

#define SENSOR_MSG_ID_ADD	(10U)

static TaskHandle_t sensorTaskHandle; 
static StaticTask_t sensorTaskTCB;
static StackType_t sensorTaskStack[SENSOR_STACK_SIZE];

static uint16_t sensorADC[ADC_TYPE_COUNT];

static void sensor_task(void* arg) {
	TickType_t lastWakeUp;
	const TickType_t wakeup_freq = pdMS_TO_TICKS(SENSOR_MEASURE_MS);
	lastWakeUp = xTaskGetTickCount();

	while (1) {	
	    vTaskDelayUntil(&lastWakeUp, wakeup_freq); 
	    for (int i = 0; i < ADC_TYPE_COUNT; i++) {
		if (adc_read(i, &sensorADC[i]) == RESULT_OK) {
			log_send((uint8_t)(i + SENSOR_MSG_ID_ADD), (int32_t)sensorADC[i]);  // For now i didn't check the logging return error
			// clear the adc error bit
		}
		else {
			// set the adc error bit
		}
	    }
	}
}

result_t sensor_task_init() {
	sensorTaskHandle = xTaskCreateStatic(sensor_task, "Sensor_Task", SENSOR_STACK_SIZE, NULL, 
						SENSOR_TASK_PRIORITY, sensorTaskStack, &sensorTaskTCB);
	if (sensorTaskHandle == NULL) {
		return RESULT_FAIL;
	}
	return RESULT_OK;
}

uint16_t get_adc_value(adc_type_t type) {
	return sensorADC[type];
}
