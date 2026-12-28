#ifndef ADC_H
#define ADC_H

#include "board.h"

#define ADC_STATUS_REG 		VOLATILE_REG(0x40012400)
#define ADC_CONTROL1_REG	VOLATILE_REG(0x40012404)
#define ADC_CONTROL2_REG        VOLATILE_REG(0x40012408)
#define ADC_SAMPLE1_REG		VOLATILE_REG(0x4001240c)
#define ADC_SAMPLE2_REG         VOLATILE_REG(0x40012410)
#define ADC_SEQ1_REG		VOLATILE_REG(0x4001242c)
#define ADC_SEQ2_REG		VOLATILE_REG(0x40012430)
#define ADC_SEQ3_REG		VOLATILE_REG(0x40012434)
#define ADC_DATA_REG		VOLATILE_REG(0x4001244c)

typedef enum {
	ADC_INTENSITY,
	ADC_SOLAR,
	ADC_TYPE_COUNT
} adc_type_t;

result_t adc_init();
result_t adc_read(adc_type_t type, uint16_t *value);

#endif
