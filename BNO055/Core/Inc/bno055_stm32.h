#ifndef BNO055_STM32_H
#define BNO055_STM32_H

#include "stm32f4xx_hal.h"
#include <stdint.h>

/** BNO055 I2C Addresses **/
/* BNO055_ADDRESS_A is 0x28, shifted 1 bit for STM32 HAL: 0x50 */
#define BNO055_I2C_ADDR1 (0x28 << 1)
/* BNO055_ADDRESS_B is 0x29, shifted 1 bit for STM32 HAL: 0x52 */
#define BNO055_I2C_ADDR2 (0x29 << 1)

/** BNO055 Chip ID **/
#define BNO055_ID (0xA0)

/** BNO055 Registers **/
#define BNO055_CHIP_ID_ADDR          0x00
#define BNO055_PAGE_ID_ADDR          0x07

/* Accel Data register */
#define BNO055_ACCEL_DATA_X_LSB_ADDR 0x08
/* Mag Data register */
#define BNO055_MAG_DATA_X_LSB_ADDR   0x0E
/* Gyro Data registers */
#define BNO055_GYRO_DATA_X_LSB_ADDR  0x14

/* Euler data registers */
#define BNO055_EULER_H_LSB_ADDR      0x1A
#define BNO055_EULER_H_MSB_ADDR      0x1B
#define BNO055_EULER_R_LSB_ADDR      0x1C
#define BNO055_EULER_R_MSB_ADDR      0x1D
#define BNO055_EULER_P_LSB_ADDR      0x1E
#define BNO055_EULER_P_MSB_ADDR      0x1F

/* Quaternion data registers */
#define BNO055_QUATERNION_DATA_W_LSB_ADDR 0x20

/* Linear acceleration data registers */
#define BNO055_LINEAR_ACCEL_DATA_X_LSB_ADDR 0x28

/* Gravity data registers */
#define BNO055_GRAVITY_DATA_X_LSB_ADDR      0x2E

/* Temperature data register */
#define BNO055_TEMP_ADDR             0x34

/* Status registers */
#define BNO055_CALIB_STAT_ADDR       0x35
#define BNO055_SYS_STAT_ADDR         0x39
#define BNO055_SYS_ERR_ADDR          0x3A

/* Unit selection register */
#define BNO055_UNIT_SEL_ADDR         0x3B

/* Mode registers */
#define BNO055_OPR_MODE_ADDR         0x3D
#define BNO055_PWR_MODE_ADDR         0x3E

#define BNO055_SYS_TRIGGER_ADDR      0x3F

/** Operation mode settings **/
typedef enum {
  BNO055_OPERATION_MODE_CONFIG   = 0x00,
  BNO055_OPERATION_MODE_ACCONLY  = 0x01,
  BNO055_OPERATION_MODE_MAGONLY  = 0x02,
  BNO055_OPERATION_MODE_GYRONLY  = 0x03,
  BNO055_OPERATION_MODE_ACCMAG   = 0x04,
  BNO055_OPERATION_MODE_ACCGYRO  = 0x05,
  BNO055_OPERATION_MODE_MAGGYRO  = 0x06,
  BNO055_OPERATION_MODE_AMG      = 0x07,
  BNO055_OPERATION_MODE_IMUPLUS  = 0x08,
  BNO055_OPERATION_MODE_COMPASS  = 0x09,
  BNO055_OPERATION_MODE_M4G      = 0x0A,
  BNO055_OPERATION_MODE_NDOF_FMC_OFF = 0x0B,
  BNO055_OPERATION_MODE_NDOF     = 0x0C
} bno055_opmode_t;

/** Power mode settings **/
typedef enum {
  BNO055_POWER_MODE_NORMAL   = 0x00,
  BNO055_POWER_MODE_LOWPOWER = 0x01,
  BNO055_POWER_MODE_SUSPEND  = 0x02
} bno055_powermode_t;


/** Euler angles structure **/
typedef struct {
  double heading; /* Y ekseni etrafında dönüş */
  double roll;    /* Z ekseni etrafında dönüş */
  double pitch;   /* X ekseni etrafında dönüş */
} bno055_euler_t;

/** Vector Data structure **/
typedef struct {
  double x;
  double y;
  double z;
} bno055_vector_t;

/* Kütüphane Fonksiyon Prototipleri */
uint8_t BNO055_Init(I2C_HandleTypeDef *hi2c, uint8_t device_address);
void BNO055_SetOperationMode(bno055_opmode_t mode);
void BNO055_SetPowerMode(bno055_powermode_t mode);

bno055_euler_t BNO055_GetEulerAngles(void);
bno055_vector_t BNO055_GetAccel(void);
void BNO055_GetCalibrationStatus(uint8_t *sys, uint8_t *gyro, uint8_t *accel, uint8_t *mag);

#endif /* BNO055_STM32_H */
