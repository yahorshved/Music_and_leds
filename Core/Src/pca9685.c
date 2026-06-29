#include "pca9685.h"

static void PCA9685_WriteRegister(I2C_HandleTypeDef *hi2c, uint8_t reg, uint8_t data) {
    HAL_I2C_Mem_Write(hi2c, PCA9685_I2C_ADDRESS, reg, 1, &data, 1, 100);
}

static uint8_t PCA9685_ReadRegister(I2C_HandleTypeDef *hi2c, uint8_t reg) {
    uint8_t data = 0;
    HAL_I2C_Mem_Read(hi2c, PCA9685_I2C_ADDRESS, reg, 1, &data, 1, 100);
    return data;
}

void PCA9685_Init(I2C_HandleTypeDef *hi2c) {
    PCA9685_WriteRegister(hi2c, PCA9685_MODE1, 0x20);
    PCA9685_SetSleepMode(hi2c, 0);
}

void PCA9685_SetSleepMode(I2C_HandleTypeDef *hi2c, uint8_t enable) {
    uint8_t mode1 = PCA9685_ReadRegister(hi2c, PCA9685_MODE1);

    if (enable) {
        mode1 |= 0x10;
    } else {
        mode1 &= ~0x10;
    }

    PCA9685_WriteRegister(hi2c, PCA9685_MODE1, mode1);

    if (!enable) {
        HAL_Delay(1);
    }
}

void PCA9685_SetFrequency(I2C_HandleTypeDef *hi2c, uint16_t freq_hz) {

    float prescale_val = 25000000.0f;
    prescale_val /= 4096.0f;
    prescale_val /= (float)freq_hz;
    prescale_val -= 1.0f;
    uint8_t prescale = (uint8_t)(prescale_val + 0.5f);

    uint8_t old_mode = PCA9685_ReadRegister(hi2c, PCA9685_MODE1);
    uint8_t new_mode = (old_mode & 0x7F) | 0x10;

    PCA9685_WriteRegister(hi2c, PCA9685_MODE1, new_mode);
    PCA9685_WriteRegister(hi2c, PCA9685_PRE_SCALE, prescale);
    PCA9685_WriteRegister(hi2c, PCA9685_MODE1, old_mode);

    HAL_Delay(1);
    PCA9685_WriteRegister(hi2c, PCA9685_MODE1, old_mode | 0x80);
}


void PCA9685_SetPWM(I2C_HandleTypeDef *hi2c, uint8_t channel, uint16_t duty_cycle) {
    uint8_t reg_base = PCA9685_LED0_ON_L + (4 * channel);

    if (duty_cycle > 4095) duty_cycle = 4095;


    uint8_t data[4];
    data[0] = 0;
    data[1] = 0;
    data[2] = duty_cycle & 0xFF;
    data[3] = (duty_cycle >> 8) & 0x0F;
    HAL_I2C_Mem_Write(hi2c, PCA9685_I2C_ADDRESS, reg_base, 1, data, 4, 100);
}

void PCA9685_SetAllPWM(I2C_HandleTypeDef *hi2c, uint16_t duty_cycle) {
    if (duty_cycle > 4095) duty_cycle = 4095;

    uint8_t data[4];
    data[0] = 0;
    data[1] = 0;
    data[2] = duty_cycle & 0xFF;
    data[3] = (duty_cycle >> 8) & 0x0F;

    HAL_I2C_Mem_Write(hi2c, PCA9685_I2C_ADDRESS, ALL_LED_ON_L, 1, data, 4, 100);
}
