#include "adc.h"
#include "gpio.h"

result_t adc_init() {

	gpio_adc_init();
	
	 /* Analog to Digital converter turn on bit */
        ADC_CONTROL2_REG |= 1U;

	/* ADC has a bulit-in calibration mode. It reduces accuracy errors due to internal capacitor variations */ 
	/* First we initialize the calibration register by wrinting reset calibration register */ 
	ADC_CONTROL2_REG |= (1U << 3U); 
	
	/* Waiting to intialize the registers for particular timeout */ 
	if (IS_PERIPHERAL_READY((ADC_CONTROL2_REG & (1U << 3U)) == 0U) == 0U) 
	{ 
		return RESULT_FAIL; 
	} 
	
	/* Starting ADC Calibration */ 
	ADC_CONTROL2_REG |= (1U << 2U); 
	
	/* Waiting to finish the ADC calibration finish */ 
	if (IS_PERIPHERAL_READY((ADC_CONTROL2_REG & (1U << 2U)) == 0U) == 0U) 
	{ 
		return RESULT_FAIL; 
	}

	ADC_SAMPLE2_REG |= (7U << 6U) | (7U << 0U); // setting channel ( 0 and 2) sampling time  

	ADC_CONTROL2_REG |= (7U << 17U) | (1U << 20U); // External event is software start and external trigger set

	return RESULT_OK;
}

result_t adc_read(adc_type_t type, uint16_t *value) 
{
	if (!value) return RESULT_INVALID;
	switch (type) {
		case ADC_INTENSITY:
			ADC_SEQ1_REG = 0U;
			ADC_SEQ3_REG = 0U;
			break;
		case ADC_SOLAR:
			ADC_SEQ1_REG = 0U;
			ADC_SEQ3_REG = 2U;
			break;
		default:
			return RESULT_INVALID;
	}

	ADC_CONTROL2_REG |= (1U << 22U);
			
	if (IS_PERIPHERAL_READY(ADC_STATUS_REG & (1U << 1U)) == 0U) {
		return RESULT_TIMEOUT;
	}
	
	*value = (ADC_DATA_REG & 0xFFFF);
	return RESULT_OK;
}


