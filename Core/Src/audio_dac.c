#include "audio_dac.h"

// Rejestry układu CS43L22
#define REG_ID            0x01
#define REG_POWER_CTL1    0x02
#define REG_POWER_CTL2    0x04
#define REG_CLOCK_CTL     0x05
#define REG_INTERFACE_CTL1 0x06
#define REG_MASTER_A_VOL  0x20
#define REG_MASTER_B_VOL  0x21

static void DAC_WriteRegister(I2C_HandleTypeDef *hi2c, uint8_t reg, uint8_t value) {
    HAL_I2C_Mem_Write(hi2c, CS43L22_I2C_ADDR, reg, 1, &value, 1, 100);
}

void DAC_Init(I2C_HandleTypeDef *hi2c) {
    // Reset sprzętowy DAC-a (Pin GPIOD 4 na płytce Discovery to RESET dla audio)
    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_4, GPIO_PIN_RESET);
    HAL_Delay(10);
    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_4, GPIO_PIN_SET);
    HAL_Delay(10);

    // Sekwencja inicjalizacyjna zgodna z notą katalogową CS43L22
    DAC_WriteRegister(hi2c, REG_POWER_CTL1, 0x01); // Power down
    DAC_WriteRegister(hi2c, REG_POWER_CTL2, 0xAF); // Włączenie wyjść słuchawkowych i głośnika (Heaphones ON, Speaker ON)
    DAC_WriteRegister(hi2c, REG_CLOCK_CTL, 0x81);   // Auto-detection zegara
    DAC_WriteRegister(hi2c, REG_INTERFACE_CTL1, 0x07); // Format I2S, 16-bit

    // Ustawienie głośności (Master Volume)
    DAC_WriteRegister(hi2c, REG_MASTER_A_VOL, 0x18);
    DAC_WriteRegister(hi2c, REG_MASTER_B_VOL, 0x18);

    // Włączenie zasilania układu (Power up)
    DAC_WriteRegister(hi2c, REG_POWER_CTL1, 0x9E);
}
