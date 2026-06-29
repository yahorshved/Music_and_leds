#ifndef PCA9685_H
#define PCA9685_H
#include "stm32f4xx_hal.h"
#include <stdint.h>

#define PCA9685_I2C_ADDRESS 0x80
#define PCA9685_MODE1       0x00
#define PCA9685_MODE2       0x01
#define PCA9685_PRE_SCALE   0xFE

#define PCA9685_LED0_ON_L   0x06
#define PCA9685_LED0_ON_H   0x07
#define PCA9685_LED0_OFF_L  0x08
#define PCA9685_LED0_OFF_H  0x09

#define ALL_LED_ON_L        0xFA
#define ALL_LED_ON_H        0xFB
#define ALL_LED_OFF_L       0xFC
#define ALL_LED_OFF_H       0xFD

void PCA9685_Init(I2C_HandleTypeDef *hi2c);

void PCA9685_SetFrequency(I2C_HandleTypeDef *hi2c, uint16_t freq_hz);

void PCA9685_SetSleepMode(I2C_HandleTypeDef *hi2c, uint8_t enable);

void PCA9685_SetPWM(I2C_HandleTypeDef *hi2c, uint8_t channel, uint16_t duty_cycle);

void PCA9685_SetAllPWM(I2C_HandleTypeDef *hi2c, uint16_t duty_cycle);

#endif
