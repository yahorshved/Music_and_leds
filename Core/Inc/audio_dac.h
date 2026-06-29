#ifndef AUDIO_DAC_H
#define AUDIO_DAC_H

#include "stm32f4xx_hal.h"

#define CS43L22_I2C_ADDR    (0x4A << 1)

void DAC_Init(I2C_HandleTypeDef *hi2c);
void DAC_Start(void);
void DAC_Stop(void);

#endif
