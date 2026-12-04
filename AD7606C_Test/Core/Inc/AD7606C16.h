/*
 *  @file ADC7606C-16.h
 *  @date 15 Jul 2026
 *  @author SRIVATHSJAYAN
 */

#ifndef AD7606C16_H_
#define AD7606C16_H_
#include "main.h"
#include "delay_us.h"

#include<string.h>
#include<stdio.h>

#define AD7606C_SPI_DELAY HAL_MAX_DELAY

#define __AD7606C16_VDRIVE_VOLTAGE_MV 3300U

#if (__AD7606C16_VDRIVE_VOLTAGE_MV < 4300)
#define AD7606C16_AVCC_CORRECTED(adc_voltage) (adc_voltage - (0.5407f * (__AD7606C16_VDRIVE_VOLTAGE_MV / 1000.0f)) + 2.1857f)
#endif

#define AD7606C16_TEMP_CALC(adc_voltage) (((adc_voltage - 0.18353f) / 0.000480f) + 25.0f)

//@op_mode
#define AD7606C16_MODE_NORMAL 0x00U
#define AD7606C16_MODE_STBY 0x01U
#define AD7606C16_MODE_AUTOSTBY 0x02U
#define AD7606C16_MODE_SHUTDOWN 0x03U
//@dout_mode
#define AD7606C16_DOUTX_1 0x00U
#define AD7606C16_DOUTX_2 0x01U
#define AD7606C16_DOUTX_4 0x02U
#define AD7606C16_DOUTX_8 0x03U
//@ext_os_clk
#define AD7606C16_EXT_OS_CLK_DI RESET
#define AD7606C16_EXT_OS_CLK_EN SET
//@status_header
#define AD7606C16_STATUS_HEAD_DI RESET
#define AD7606C16_STATUS_HEAD_EN SET
//@en_di
#define ENABLE SET
#define DISABLE RESET

#define ERR_SET SET
#define ERR_RESET RESET

#define FLAG_SET SET
#define FLAG_RESET RESET

/**
 * @brief  LSB step sizes in Volts (V) for AD7606C-16 input ranges (V_REF = 2.5 V).
 * @note   1. Software Mode Only: All ranges except ±5 V and ±10 V bipolar single-ended
 *            require Software Mode (OS[2:0] = 0b111, configured via registers 0x03–0x06).
 *         2. Precision: Values below are rounded datasheet figures (Tables 11 & 12).
 *            For full 16-bit precision across the span, compute exact values using:
 *            (FSR_V / 65536.0f).
 */

// Unipolar Single-Ended Ranges (Straight Binary Output Coding)
#define AD7606C16_LSB_SE_UP_5V        0.0000763f    // 0 V to 5 V      (76.3 µV)
#define AD7606C16_LSB_SE_UP_10V       0.0001526f    // 0 V to 10 V     (152.6 µV)
#define AD7606C16_LSB_SE_UP_12_5V     0.0001907f    // 0 V to 12.5 V   (190.7 µV)

// Bipolar Single-Ended Ranges (Twos Complement Output Coding)
#define AD7606C16_LSB_SE_BP_2_5V      0.0000763f    // ±2.5 V          (76.3 µV)
#define AD7606C16_LSB_SE_BP_5V        0.0001526f    // ±5 V            (152.6 µV)
#define AD7606C16_LSB_SE_BP_6_25V     0.0001907f    // ±6.25 V         (190.7 µV)
#define AD7606C16_LSB_SE_BP_10V       0.0003052f    // ±10 V           (305.2 µV)
#define AD7606C16_LSB_SE_BP_12_5V     0.0003815f    // ±12.5 V         (381.5 µV)

// Bipolar Differential Ranges (Twos Complement Output Coding)
#define AD7606C16_LSB_DIFF_BP_5V      0.0001526f    // ±5 V            (152.6 µV)
#define AD7606C16_LSB_DIFF_BP_10V     0.0003052f    // ±10 V           (305.2 µV)
#define AD7606C16_LSB_DIFF_BP_12_5V   0.0003815f    // ±12.5 V         (381.5 µV)
#define AD7606C16_LSB_DIFF_BP_20V     0.00061035f   // ±20 V           (610.35 µV)


typedef enum
{
    AD7606_REG_STATUS                  = 0x01U,
    AD7606_REG_CONFIG                  = 0x02U,

    AD7606_REG_RANGE_CH1_CH2           = 0x03U,
    AD7606_REG_RANGE_CH3_CH4           = 0x04U,
    AD7606_REG_RANGE_CH5_CH6           = 0x05U,
    AD7606_REG_RANGE_CH7_CH8           = 0x06U,

    AD7606_REG_BANDWIDTH               = 0x07U,
    AD7606_REG_OVERSAMPLING            = 0x08U,

    AD7606_REG_CH1_GAIN                = 0x09U,
    AD7606_REG_CH2_GAIN                = 0x0AU,
    AD7606_REG_CH3_GAIN                = 0x0BU,
    AD7606_REG_CH4_GAIN                = 0x0CU,
    AD7606_REG_CH5_GAIN                = 0x0DU,
    AD7606_REG_CH6_GAIN                = 0x0EU,
    AD7606_REG_CH7_GAIN                = 0x0FU,
    AD7606_REG_CH8_GAIN                = 0x10U,

    AD7606_REG_CH1_OFFSET              = 0x11U,
    AD7606_REG_CH2_OFFSET              = 0x12U,
    AD7606_REG_CH3_OFFSET              = 0x13U,
    AD7606_REG_CH4_OFFSET              = 0x14U,
    AD7606_REG_CH5_OFFSET              = 0x15U,
    AD7606_REG_CH6_OFFSET              = 0x16U,
    AD7606_REG_CH7_OFFSET              = 0x17U,
    AD7606_REG_CH8_OFFSET              = 0x18U,

    AD7606_REG_CH1_PHASE               = 0x19U,
    AD7606_REG_CH2_PHASE               = 0x1AU,
    AD7606_REG_CH3_PHASE               = 0x1BU,
    AD7606_REG_CH4_PHASE               = 0x1CU,
    AD7606_REG_CH5_PHASE               = 0x1DU,
    AD7606_REG_CH6_PHASE               = 0x1EU,
    AD7606_REG_CH7_PHASE               = 0x1FU,
    AD7606_REG_CH8_PHASE               = 0x20U,

    AD7606_REG_DIGITAL_DIAG_ENABLE     = 0x21U,
    AD7606_REG_DIGITAL_DIAG_ERR        = 0x22U,

    AD7606_REG_OPEN_DETECT_ENABLE      = 0x23U,
    AD7606_REG_OPEN_DETECTED           = 0x24U,

    /* 0x25 - 0x27 Reserved */

    AD7606_REG_DIAG_MUX_CH1_CH2        = 0x28U,
    AD7606_REG_DIAG_MUX_CH3_CH4        = 0x29U,
    AD7606_REG_DIAG_MUX_CH5_CH6        = 0x2AU,
    AD7606_REG_DIAG_MUX_CH7_CH8        = 0x2BU,

    AD7606_REG_OPEN_DETECT_QUEUE       = 0x2CU,
    AD7606_REG_FS_CLK_COUNTER          = 0x2DU,
    AD7606_REG_OS_CLK_COUNTER          = 0x2EU,
    AD7606_REG_ID                      = 0x2FU

} AD7606C16_RegTypeDef_t;


typedef enum
{
    AD7606C_OS_0   = 0x00U, /**< No oversampling (1x) */
    AD7606C_OS_2   = 0x01U, /**< Oversampling by 2    */
    AD7606C_OS_4   = 0x02U, /**< Oversampling by 4    */
    AD7606C_OS_8   = 0x03U, /**< Oversampling by 8    */
    AD7606C_OS_16  = 0x04U, /**< Oversampling by 16   */
    AD7606C_OS_32  = 0x05U, /**< Oversampling by 32   */
    AD7606C_OS_64  = 0x06U, /**< Oversampling by 64   */
    AD7606C_OS_128 = 0x07U, /**< Oversampling by 128  */
    AD7606C_OS_256 = 0x08U, /**< Oversampling by 256  */
} AD7606C16_Os_Ratio_t;

typedef enum
{
    AD7606C_OS_PAD_0  = 0x0U, /**< No padding delay (default, back-to-back 1 MSPS burst) */
    AD7606C_OS_PAD_1  = 0x1U,
    AD7606C_OS_PAD_2  = 0x2U,
    AD7606C_OS_PAD_3  = 0x3U,
    AD7606C_OS_PAD_4  = 0x4U,
    AD7606C_OS_PAD_5  = 0x5U,
    AD7606C_OS_PAD_6  = 0x6U,
    AD7606C_OS_PAD_7  = 0x7U,
    AD7606C_OS_PAD_8  = 0x8U,
    AD7606C_OS_PAD_9  = 0x9U,
    AD7606C_OS_PAD_10 = 0xAU,
    AD7606C_OS_PAD_11 = 0xBU,
    AD7606C_OS_PAD_12 = 0xCU,
    AD7606C_OS_PAD_13 = 0xDU,
    AD7606C_OS_PAD_14 = 0xEU,
    AD7606C_OS_PAD_15 = 0xFU, /**< Maximum padding delay */
} AD7606C16_Os_Pad_t;
//@range
typedef enum
{
    AD7606C_RANGE_SE_BP_2_5V   = 0x00U,    /*!< ±2.5 V Single-Ended */
	AD7606C_RANGE_SE_BP_5V     = 0x01U,    /*!< ±5 V Single-Ended */
	AD7606C_RANGE_SE_BP_6_25V  = 0x02U,    /*!< ±6.25 V Single-Ended */
	AD7606C_RANGE_SE_BP_10V    = 0x03U,    /*!< ±10 V Single-Ended */
	AD7606C_RANGE_SE_BP_12_5V  = 0x04U,    /*!< ±12.5 V Single-Ended */
	AD7606C_RANGE_SE_UP_5V     = 0x05U,    /*!< 0 V to 5 V Single-Ended */
	AD7606C_RANGE_SE_UP_10V    = 0x06U,    /*!< 0 V to 10 V Single-Ended */
	AD7606C_RANGE_SE_UP_12_5V  = 0x07U,    /*!< 0 V to 12.5 V Single-Ended */
	AD7606C_RANGE_DIFF_5V      = 0x08U,    /*!< ±5 V Differential */
	AD7606C_RANGE_DIFF_10V     = 0x09U,    /*!< ±10 V Differential */
	AD7606C_RANGE_DIFF_12_5V   = 0x0AU,    /*!< ±12.5 V Differential */
	AD7606C_RANGE_DIFF_20V     = 0x0BU     /*!< ±20 V Differential */
} AD7606C16_Range_t;
//@channel_no
typedef enum
{
	AD7606C_CHANNEL_NO_1 = 0U,
	AD7606C_CHANNEL_NO_2 = 1U,
	AD7606C_CHANNEL_NO_3 = 2U,
	AD7606C_CHANNEL_NO_4 = 3U,
	AD7606C_CHANNEL_NO_5 = 4U,
	AD7606C_CHANNEL_NO_6 = 5U,
	AD7606C_CHANNEL_NO_7 = 6U,
	AD7606C_CHANNEL_NO_8 = 7U

} AD7606C16_Channel_t;

//@error
typedef enum
{
	AD7606C_ERR_ROM_CRC = 0U,
	AD7606C_ERR_MM_CRC,
	AD7606C_ERR_INT_CRC,
	AD7606C_ERR_SPI_WRITE,
	AD7606C_ERR_SPI_READ,
	AD7606C_ERR_BUSY_STUCK_HIGH
} AD7606C16_Diag_Error_t;
typedef enum
{
	AD7606C_EN_ROM_CRC             = 0x00U,
	AD7606C_EN_MM_CRC              = 0x01U,
	AD7606C_EN_INT_CRC             = 0x02U,
	AD7606C_EN_SPI_WRITE           = 0x03U,
	AD7606C_EN_SPI_READ            = 0x04U,
	AD7606C_EN_BUSY_STUCK_HIGH     = 0x05U,
	AD7606C_EN_CLK_FS_OS_COUNTER   = 0x06U,
	AD7606C_EN_INTERFACE_CHECK     = 0x07U
} AD7606C16_Diag_En_t;
//@diag_mux
typedef enum
{
	AD7606C_DIAG_MUX_ADC_VOLTAGE_IN = 0x00,
	AD7606C_DIAG_MUX_TEMP,
	AD7606C_DIAG_MUX_VREF,
	AD7606C_DIAG_MUX_ALDO,
	AD7606C_DIAG_MUX_DLDO,
	AD7606C_DIAG_MUX_VDRIVE,
	AD7606C_DIAG_MUX_AGND,
	AD7606C_DIAG_MUX_AVCC
} AD7606C16_Diag_Mux_t;

typedef struct
{
	uint8_t op_mode;
	uint8_t dout_mode;
	uint8_t ext_os_clk;
	uint8_t status_header;

} AD7606C16_InitTypeDef_t;
typedef struct
{
	SPI_HandleTypeDef *hspi;

	GPIO_TypeDef *BUSY_Port;
	uint16_t BUSY_Pin;

	GPIO_TypeDef *RST_Port;
	uint16_t RST_Pin;

	GPIO_TypeDef *CONVST_Port;
	uint16_t CONVST_Pin;

	GPIO_TypeDef *CS_Port;
	uint16_t CS_Pin;

	AD7606C16_InitTypeDef_t Init;

} AD7606C16_Handle_t;


#define RESET 0x00U
#define SET 0x01U

#define __AD7606C16_MAX_GAIN  0x3F

#define __AD7606C16_ADDR_POS 0x8U

#define __AD7606C16_WEN 0x00U
#define __AD7606C16_WEN_POS 15U

#define __AD7606C16_READ  0x01U
#define __AD7606C16_WRITE 0x00U
#define __AD7606C16_WRITE_READ_POS 14U

#define __AD7606C16_DATA_POS 0U

#define __AD7606C16_OPMODE_POS 0U
#define __AD7606C16_DOUT_MODE_POS 3U
#define __AD7606C16_EXT_OS_CLOCK_POS 5U
#define __AD7606C16_STATUS_HEAD_POS 6U
#define __AD7606C16_UPPER_RANGE_POS 4U
#define __AD7606C16_LOWER_RANGE_POS 0U
#define __AD7606C16_OS_PAD_POS 4U
#define __AD7606C16_OS_RATIO_POS 0U
#define __AD7606C16_DIAG_MUX_UPPER_CH_POS 3U
#define __AD7606C16_DIAG_MUX_LOWER_CH_POS 0U

#define __7606C16_CLEAR_OS_PAD      ~(0xF0)
#define __7606C16_CLEAR_OS_RATIO    ~(0x0F)

#define __7606C16_CLEAR_UPPER_CH_RANGE ~(0xF0)
#define __7606C16_CLEAR_LOWER_CH_RANGE ~(0x0F)

#define __7606C16_RESET_OFFSET 0x80

#define __7606C16_CLEAR_UPPER_DIAG_MUX_CH ~(0x38)
#define __7606C16_CLEAR_LOWER_DIAG_MUX_CH ~(0x07)

#define __AD7606C16_CLEAR_BW(ch_no) (~(0x01 << ch_no))

HAL_StatusTypeDef AD7606C16_Init (AD7606C16_Handle_t *hadc);
HAL_StatusTypeDef AD7606C16_Move_to_ADC_Read_Mode (AD7606C16_Handle_t *hadc);
HAL_StatusTypeDef AD7606C16_WriteReg (AD7606C16_Handle_t *hadc, AD7606C16_RegTypeDef_t ad7606_reg, uint8_t data);
HAL_StatusTypeDef AD7606C16_ReadReg (AD7606C16_Handle_t *hadc, AD7606C16_RegTypeDef_t ad7606_reg, uint8_t * p_Data);
HAL_StatusTypeDef AD7606C16_Reset_Full (AD7606C16_Handle_t *hadc);

HAL_StatusTypeDef AD7606C16_Set_Ch_Range (AD7606C16_Handle_t *hadc, AD7606C16_Channel_t ad7606c_channel_no, AD7606C16_Range_t ad7606c_range);
HAL_StatusTypeDef AD7606C16_Set_Ch_High_Bandwidth (AD7606C16_Handle_t *hadc, AD7606C16_Channel_t ad7606c_channel_no, uint8_t En_Di);
uint8_t AD7606C16_Get_Ch_High_Bandwidth (AD7606C16_Handle_t *hadc, AD7606C16_Channel_t ad7606c_channel_no);

HAL_StatusTypeDef AD7606C16_Set_Oversampling_Ratio (AD7606C16_Handle_t *hadc, AD7606C16_Os_Ratio_t ad7606c_os_ratio);
HAL_StatusTypeDef AD7606C16_Set_Oversampling_Padding (AD7606C16_Handle_t *hadc, AD7606C16_Os_Pad_t ad7606c_os_pad);

HAL_StatusTypeDef AD7606C16_Set_Ch_Gain_Calib (AD7606C16_Handle_t *hadc, AD7606C16_Channel_t ad7606c_channel_no, uint8_t gain);
HAL_StatusTypeDef AD7606C16_Get_Ch_Gain_Calib (AD7606C16_Handle_t *hadc, AD7606C16_Channel_t ad7606c_channel_no, uint8_t * p_Data);
HAL_StatusTypeDef AD7606C16_Set_Ch_Offset_Calib (AD7606C16_Handle_t *hadc, AD7606C16_Channel_t ad7606c_channel_no, int8_t offset);
HAL_StatusTypeDef AD7606C16_Get_Ch_Offset_Calib (AD7606C16_Handle_t *hadc, AD7606C16_Channel_t ad7606c_channel_no, uint8_t * p_Data);
HAL_StatusTypeDef AD7606C16_Set_Ch_Phase_Calib (AD7606C16_Handle_t *hadc, AD7606C16_Channel_t ad7606c_channel_no, uint8_t phase);
HAL_StatusTypeDef AD7606C16_Get_Ch_Phase_Calib (AD7606C16_Handle_t *hadc, AD7606C16_Channel_t ad7606c_channel_no, uint8_t * p_Data);

HAL_StatusTypeDef AD7606C16_Set_Digital_Diag_En (AD7606C16_Handle_t *hadc, AD7606C16_Diag_En_t ad7606c_diag_en, uint8_t en_di);
uint8_t AD7606C16_Get_Digital_Diag_Err (AD7606C16_Handle_t *hadc, AD7606C16_Diag_Error_t ad7606c_err);
HAL_StatusTypeDef AD7606C16_Set_Open_Detect (AD7606C16_Handle_t *hadc, AD7606C16_Channel_t ad7606c_channel_no, uint8_t en_di);
uint8_t AD7606C16_Get_Open_Detect (AD7606C16_Handle_t *hadc, AD7606C16_Channel_t ad7606c_channel_no);
HAL_StatusTypeDef AD7606C16_Set_Diag_Mux_Ctrl (AD7606C16_Handle_t *hadc, AD7606C16_Channel_t ad7606c_channel_no, AD7606C16_Diag_Mux_t ad7606c_diag_mux);

HAL_StatusTypeDef AD7606C16_Get_FS_CLK (AD7606C16_Handle_t *hadc, uint8_t * p_Data);
HAL_StatusTypeDef AD7606C16_Get_OS_CLK (AD7606C16_Handle_t *hadc, uint8_t * p_Data);
HAL_StatusTypeDef AD7606_Get_ADC_Value (AD7606C16_Handle_t *hadc, int16_t * p_Data);


#endif /* AD7606C16_H_ */
