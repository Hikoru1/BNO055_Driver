#include "bno055_stm32.h"

static I2C_HandleTypeDef *_bno055_i2c;
static uint8_t _bno055_address;
static bno055_opmode_t _bno055_mode;

/* Read 8-bit register */
static uint8_t BNO055_ReadRegister(uint8_t reg) {
  uint8_t val = 0;
  HAL_I2C_Mem_Read(_bno055_i2c, _bno055_address, reg, I2C_MEMADD_SIZE_8BIT, &val, 1, 100);
  return val;
}

/* Write 8-bit register */
static void BNO055_WriteRegister(uint8_t reg, uint8_t val) {
  HAL_I2C_Mem_Write(_bno055_i2c, _bno055_address, reg, I2C_MEMADD_SIZE_8BIT, &val, 1, 100);
}

/* Initialize sensor */
uint8_t BNO055_Init(I2C_HandleTypeDef *hi2c, uint8_t device_address) {
  _bno055_i2c = hi2c;
  _bno055_address = device_address;

  // Wait for sensor to boot
  HAL_Delay(100);

  // Check Chip ID
  uint8_t id = BNO055_ReadRegister(BNO055_CHIP_ID_ADDR);
  if (id != BNO055_ID) {
    HAL_Delay(1000); // Wait and try again
    id = BNO055_ReadRegister(BNO055_CHIP_ID_ADDR);
    if (id != BNO055_ID) {
      return 0; // Device not found or incorrect
    }
  }

  // Switch to config mode
  BNO055_SetOperationMode(BNO055_OPERATION_MODE_CONFIG);
  
  // Reset
  BNO055_WriteRegister(BNO055_SYS_TRIGGER_ADDR, 0x20);
  HAL_Delay(30);
  while (BNO055_ReadRegister(BNO055_CHIP_ID_ADDR) != BNO055_ID) {
    HAL_Delay(10);
  }
  HAL_Delay(50);

  // Set Normal Power Mode
  BNO055_SetPowerMode(BNO055_POWER_MODE_NORMAL);
  HAL_Delay(10);

  // Set Default Page ID (0)
  BNO055_WriteRegister(BNO055_PAGE_ID_ADDR, 0);
  
  // Set ext crystal use
  BNO055_WriteRegister(BNO055_SYS_TRIGGER_ADDR, 0x80);
  HAL_Delay(10);

  // Enter NDOF mode
  BNO055_SetOperationMode(BNO055_OPERATION_MODE_NDOF);

  return 1; // Success
}

void BNO055_SetOperationMode(bno055_opmode_t mode) {
  _bno055_mode = mode;
  BNO055_WriteRegister(BNO055_OPR_MODE_ADDR, mode);
  HAL_Delay(30); // Operation mode change takes time
}

void BNO055_SetPowerMode(bno055_powermode_t mode) {
  BNO055_WriteRegister(BNO055_PWR_MODE_ADDR, mode);
  HAL_Delay(10);
}

bno055_euler_t BNO055_GetEulerAngles(void) {
  uint8_t buffer[6];
  bno055_euler_t euler;
  
  HAL_I2C_Mem_Read(_bno055_i2c, _bno055_address, BNO055_EULER_H_LSB_ADDR, I2C_MEMADD_SIZE_8BIT, buffer, 6, 100);

  int16_t h = ((int16_t)buffer[1] << 8) | buffer[0];
  int16_t r = ((int16_t)buffer[3] << 8) | buffer[2];
  int16_t p = ((int16_t)buffer[5] << 8) | buffer[4];

  // 1 degree = 16 LSB
  euler.heading = (double)h / 16.0;
  euler.roll    = (double)r / 16.0;
  euler.pitch   = (double)p / 16.0;

  return euler;
}

bno055_vector_t BNO055_GetAccel(void) {
  uint8_t buffer[6];
  bno055_vector_t accel;

  HAL_I2C_Mem_Read(_bno055_i2c, _bno055_address, BNO055_ACCEL_DATA_X_LSB_ADDR, I2C_MEMADD_SIZE_8BIT, buffer, 6, 100);

  int16_t x = ((int16_t)buffer[1] << 8) | buffer[0];
  int16_t y = ((int16_t)buffer[3] << 8) | buffer[2];
  int16_t z = ((int16_t)buffer[5] << 8) | buffer[4];

  // 1 m/s^2 = 100 LSB
  accel.x = (double)x / 100.0;
  accel.y = (double)y / 100.0;
  accel.z = (double)z / 100.0;

  return accel;
}

void BNO055_GetCalibrationStatus(uint8_t *sys, uint8_t *gyro, uint8_t *accel, uint8_t *mag) {
  uint8_t calibStat = BNO055_ReadRegister(BNO055_CALIB_STAT_ADDR);
  if (sys)   *sys   = (calibStat >> 6) & 0x03;
  if (gyro)  *gyro  = (calibStat >> 4) & 0x03;
  if (accel) *accel = (calibStat >> 2) & 0x03;
  if (mag)   *mag   = calibStat & 0x03;
}
