/*
 *  @file ADC7606C-16.c
 *  @date 15 Jul 2026
 *  @author SRIVATHSJAYAN
 */
/*
 * Over Sampling pins are grounded and as Software Mode is Enabled
 * SPI need to set in 16Bit mode
 * BUSY_Pin - Pull down - PC1 - Input
 * RST_Pin - Pull down - PB0 - Output
 * CONVST_Pin - Pull Down - PC0 - Output
 * CS_Pin - Pull up - PA4 - Output
 * */
//Init Mode for Default Operation
//op_mode = AD7606C16_MODE_NORMAL;
//dout_format = AD7606C16_DOUTX_1;
//ext_os_clk = AD7606C16_EXT_OS_CLK_DI;
//status_header = AD7606C16_STATUS_HEAD_DI;

#include "AD7606C16.h"

/**
 * @brief  Initializes the AD7606C-16 device.
 * @details Performs a full hardware reset and configures the CONFIG register
 *          according to the parameters specified in the initialization structure.
 *
 * @param[in] hadc Pointer to the AD7606C-16 handle structure.
 *
 * @retval HAL_OK    Initialization completed successfully.
 * @retval HAL_ERROR Invalid handle, invalid configuration, or SPI communication failure.
 */
HAL_StatusTypeDef AD7606C16_Init(AD7606C16_Handle_t *hadc)
{
	if ((hadc == NULL) || (hadc->hspi == NULL))
	{
		return HAL_ERROR;
	}
	if ((hadc->CS_Port == NULL) ||
	    (hadc->RST_Port == NULL) ||
	    (hadc->CONVST_Port == NULL) ||
	    (hadc->BUSY_Port == NULL))
	{
	    return HAL_ERROR;
	}

	if (AD7606C16_Reset_Full(hadc)!= HAL_OK)
	{
		return HAL_ERROR;
	}
	delay_us(300); /* blocking delay added to wait to ensure ADC is ready after reset*/

	uint8_t reg = 0;

	if ((hadc->Init.op_mode > AD7606C16_MODE_SHUTDOWN) ||
			(hadc->Init.ext_os_clk > AD7606C16_EXT_OS_CLK_EN) ||
			(hadc->Init.status_header > AD7606C16_STATUS_HEAD_EN) ||
			(hadc->Init.dout_mode > AD7606C16_DOUTX_8))
	{
		return HAL_ERROR;
	}
	if (hadc->Init.op_mode == AD7606C16_MODE_SHUTDOWN)
	{
		return HAL_ERROR;
	}

	reg = (hadc->Init.op_mode << __AD7606C16_OPMODE_POS);

	reg |= (hadc->Init.dout_mode  << __AD7606C16_DOUT_MODE_POS);

	if (hadc->Init.ext_os_clk)
	{
		reg |= (0x01U << __AD7606C16_EXT_OS_CLOCK_POS);
	}
	if (hadc->Init.status_header)
	{
		reg |= (0x01U << __AD7606C16_STATUS_HEAD_POS);
	}
	return AD7606C16_WriteReg(hadc, AD7606_REG_CONFIG, reg);
}
/* must use this after reading or writing the ADC registers
 * it will exit the ADC into ADC Read mode from register mode*/
HAL_StatusTypeDef AD7606C_Move_to_ADC_Read_Mode(AD7606C16_Handle_t *hadc)
{
	uint16_t tx = 0x0000;
	HAL_StatusTypeDef status;

	hadc->CS_Port->BSRR = ((uint32_t)hadc->CS_Pin<<16);\

	status = HAL_SPI_Transmit(hadc->hspi, (uint8_t*)&tx, 1, AD7606C_SPI_DELAY);

	hadc->CS_Port->BSRR = (uint32_t)hadc->CS_Pin;

	return status;
}
/**
 * @brief  Writes an 8-bit value to an AD7606C-16 register.
 *
 * @param[in] hadc Pointer to the AD7606C-16 handle structure.
 * @param[in] reg  Register address to be written.
 * @param[in] data 8-bit data to write.
 *
 * @retval HAL_OK    Register written successfully.

 * @retval HAL_ERROR Invalid parameters or SPI communication failure.
 */
HAL_StatusTypeDef AD7606C16_WriteReg(AD7606C16_Handle_t *hadc, AD7606C16_RegTypeDef_t ad7606_reg, uint8_t data)
{
	HAL_StatusTypeDef status;
	uint16_t tx = 0;

	tx = (((uint16_t)__AD7606C16_WEN << __AD7606C16_WEN_POS) |
		  ((uint16_t)__AD7606C16_WRITE << __AD7606C16_WRITE_READ_POS) |
		  ((uint16_t)ad7606_reg << __AD7606C16_ADDR_POS) |
		  ((uint16_t)data << __AD7606C16_DATA_POS));

	hadc->CS_Port->BSRR = ((uint32_t)hadc->CS_Pin<<16);

	status = HAL_SPI_Transmit(hadc->hspi, (uint8_t*)&tx, 1, AD7606C_SPI_DELAY);

	hadc->CS_Port->BSRR = (uint32_t)hadc->CS_Pin;

	return status;
}
/**
 * @brief  Reads an 8-bit register from the AD7606C-16.
 * @details The register read operation requires two SPI transfers.
 *          The first transfer sends the read command and the second
 *          retrieves the register contents.
 *
 * @param[in]  hadc Pointer to the AD7606C-16 handle structure.
 * @param[in]  reg  Register address to read.
 * @param[out] rx   Pointer to store the received register value.
 *
 * @retval HAL_OK    Register read successfully.
 * @retval HAL_ERROR Invalid parameters or SPI communication failure.
 */
HAL_StatusTypeDef AD7606C16_ReadReg(AD7606C16_Handle_t *hadc, AD7606C16_RegTypeDef_t ad7606_reg, uint8_t *pData)
{
	if ((hadc == NULL) || (hadc->hspi == NULL) || (hadc->CS_Port == NULL) || (pData == NULL))
	{
		return HAL_ERROR;
	}
	uint16_t tx = 0;
	uint16_t rx_buff = 0;
	HAL_StatusTypeDef status;
	tx = (((uint16_t)__AD7606C16_WEN << __AD7606C16_WEN_POS) |
			((uint16_t)__AD7606C16_READ << __AD7606C16_WRITE_READ_POS) |
			((uint16_t)ad7606_reg << __AD7606C16_ADDR_POS));

	hadc->CS_Port->BSRR = hadc->CS_Pin << 16;

	status = HAL_SPI_TransmitReceive(hadc->hspi, (uint8_t*)&tx, (uint8_t*)&rx_buff, 1, AD7606C_SPI_DELAY);

	hadc->CS_Port->BSRR = hadc->CS_Pin;
	if(status != HAL_OK)
	{
	    return status;
	}
	hadc->CS_Port->BSRR = hadc->CS_Pin << 16;

	status = HAL_SPI_TransmitReceive(hadc->hspi, (uint8_t*)&tx, (uint8_t*)&rx_buff, 1, AD7606C_SPI_DELAY);

	hadc->CS_Port->BSRR = hadc->CS_Pin;

	*pData = (uint8_t)rx_buff;

	return status;
}
/**
 * @brief  Performs a hardware reset of the AD7606C-16.
 * @details Generates a reset pulse on the RESET pin. All user
 *          registers are restored to their default values.
 *
 * @param[in] hadc Pointer to the AD7606C-16 handle structure.
 *
 * @retval None
 */
HAL_StatusTypeDef AD7606C16_Reset_Full(AD7606C16_Handle_t *hadc)
{
	if ((hadc == NULL) || (hadc->RST_Port == NULL))
	{
		return HAL_ERROR;
	}

	hadc->RST_Port->BSRR = (uint32_t)hadc->RST_Pin;
	delay_us(5); /* blocking delay for full reset pulse duration*/
	hadc->RST_Port->BSRR = ((uint32_t)hadc->RST_Pin<<16);
	return HAL_OK;
}
/**
 * @brief  Configures the input voltage range of a specified channel.
 * @details Performs a read-modify-write operation on the corresponding
 *          channel range register to preserve the paired channel settings.
 *
 * @param[in] hadc       Pointer to the AD7606C-16 handle structure.
 * @param[in] channel_no ADC channel to configure.
 * @param[in] range      Input voltage range selection.
 *
 * @retval HAL_OK    Range updated successfully.
 * @retval HAL_ERROR Invalid parameters or SPI communication failure.
 */
HAL_StatusTypeDef AD7606C16_Set_Ch_Range(AD7606C16_Handle_t *hadc,AD7606C16_Channel_t ad7606c_channel_no,AD7606C16_Range_t ad7606c_range)
{
	if(hadc == NULL || hadc->hspi == NULL)
	{
	    return HAL_ERROR;
	}

	if(ad7606c_channel_no > AD7606C_CHANNEL_NO_8)
	{
	    return HAL_ERROR;
	}

	if(ad7606c_range > AD7606C_RANGE_D20V)
	{
	    return HAL_ERROR;
	}

	HAL_StatusTypeDef status;
	uint8_t reg = 0;
	status = AD7606C16_ReadReg(hadc, (AD7606_REG_RANGE_CH1_CH2 + (ad7606c_channel_no/2)), &reg);
	if (status != HAL_OK)
	{
		return status;
	}

	if (ad7606c_channel_no % 2)        // CH2, CH4, CH6, CH8
	{
	    reg &= __7606C16_CLEAR_UPPER_CH_RANGE;
	    reg |= ad7606c_range << __AD7606C16_UPPER_RANGE_POS;
	}
	else                          // CH1, CH3, CH5, CH7
	{
	    reg &= __7606C16_CLEAR_LOWER_CH_RANGE;
	    reg |= ad7606c_range << __AD7606C16_LOWER_RANGE_POS;
	}
	return AD7606C16_WriteReg(hadc, (AD7606_REG_RANGE_CH1_CH2 + (ad7606c_channel_no/2)), reg);
}

HAL_StatusTypeDef AD7606C16_Set_Ch_High_Bandwidth(AD7606C16_Handle_t *hadc,AD7606C16_Channel_t ad7606c_channel_no,uint8_t En_Di)
{
	if(hadc == NULL || hadc->hspi == NULL)
	{
		return HAL_ERROR;
	}

	if(ad7606c_channel_no > AD7606C_CHANNEL_NO_8 || En_Di > ENABLE)
	{
		return HAL_ERROR;
	}
	uint8_t reg = 0;
	HAL_StatusTypeDef status;
	status = AD7606C16_ReadReg(hadc, AD7606_REG_BANDWIDTH, &reg);
	if(status != HAL_OK)
	{
		return status;
	}
	if(En_Di == ENABLE)
	{
		reg |= 0x01 << ad7606c_channel_no;
	}
	else
	{
		reg &= __AD7606C16_CLEAR_BW(ad7606c_channel_no);
	}
	return AD7606C16_WriteReg(hadc, AD7606_REG_BANDWIDTH, reg);
}

/*return 0x99 if other than HAL_OK*/
uint8_t AD7606C16_Get_Ch_High_Bandwidth(AD7606C16_Handle_t *hadc,AD7606C16_Channel_t ad7606c_channel_no)
{
	if(hadc == NULL || hadc->hspi == NULL)
	{
		return HAL_ERROR;
	}

	if(ad7606c_channel_no > AD7606C_CHANNEL_NO_8)
	{
		return HAL_ERROR;
	}
	uint8_t reg = 0;
	HAL_StatusTypeDef status;
	status = AD7606C16_ReadReg(hadc, AD7606_REG_BANDWIDTH, &reg);
	if(status != HAL_OK)
	{
		return 0x99;
	}
	return (reg & (0x01 << ad7606c_channel_no));
}
HAL_StatusTypeDef AD7606C16_Set_Oversampling_Ratio(AD7606C16_Handle_t *hadc, AD7606C16_Os_Ratio_t ad7606c_os_ratio)
{
	uint8_t reg = 0;
	HAL_StatusTypeDef status;
	status = AD7606C16_ReadReg(hadc, AD7606_REG_OVERSAMPLING, &reg);
	if(status != HAL_OK)
	{
		return status;
	}

	reg &= __7606C16_CLEAR_OS_RATIO;
	reg |= ad7606c_os_ratio << __AD7606C16_OS_RATIO_POS;

	return AD7606C16_WriteReg(hadc, AD7606_REG_OVERSAMPLING, reg);
}
HAL_StatusTypeDef AD7606C16_Set_Oversampling_Padding(AD7606C16_Handle_t *hadc, AD7606C16_Os_Pad_t ad7606c_os_pad)
{
	if (ad7606c_os_pad > AD7606C_OS_PAD_15)
	{
		return HAL_ERROR;
	}
	uint8_t reg = 0;
	HAL_StatusTypeDef status;
	status = AD7606C16_ReadReg(hadc, AD7606_REG_OVERSAMPLING, &reg);
	if(status != HAL_OK)
	{
		return status;
	}

	reg &= __7606C16_CLEAR_OS_PAD;
	reg |= ad7606c_os_pad << __AD7606C16_OS_PAD_POS;

	return AD7606C16_WriteReg(hadc, AD7606_REG_OVERSAMPLING, reg);
}

/**
 * @brief  Configures the gain calibration value of a specified channel.
 *
 * @param[in] hadc       Pointer to the AD7606C-16 handle structure.
 * @param[in] channel_no ADC channel to configure.
 * @param[in] gain       Gain calibration value (0x00 to 0x3F).
 *
 * @retval HAL_OK    Gain calibration updated successfully.
 * @retval HAL_ERROR Invalid parameters or SPI communication failure.
 */
HAL_StatusTypeDef AD7606C16_Set_Ch_Gain_Calib(AD7606C16_Handle_t *hadc, AD7606C16_Channel_t ad7606c_channel_no, uint8_t gain)
{
	if(hadc == NULL || hadc->hspi == NULL || hadc->CS_Port == NULL)
	{
	    return HAL_ERROR;
	}

	if(ad7606c_channel_no > AD7606C_CHANNEL_NO_8)
	{
	    return HAL_ERROR;
	}

	if(gain > 0x3F)
	{
		return HAL_ERROR;
	}
	return AD7606C16_WriteReg(hadc,(AD7606C16_RegTypeDef_t)(AD7606_REG_CH1_GAIN + ad7606c_channel_no), gain);
}
/**
 * @brief  Configures the offset calibration value of a specified channel.
 *
 * @param[in] hadc       Pointer to the AD7606C-16 handle structure.
 * @param[in] channel_no ADC channel to configure.
 * @param[in] offset     Offset calibration value.
 *
 * @retval HAL_OK    Offset calibration updated successfully.
 * @retval HAL_ERROR Invalid parameters or SPI communication failure.
 */
HAL_StatusTypeDef AD7606C16_Set_Ch_Offset_Calib(AD7606C16_Handle_t *hadc, AD7606C16_Channel_t ad7606c_channel_no, uint8_t offset)
{
	if(hadc == NULL || hadc->hspi == NULL || hadc->CS_Port == NULL)
	{
	    return HAL_ERROR;
	}

	if(ad7606c_channel_no > AD7606C_CHANNEL_NO_8)
	{
	    return HAL_ERROR;
	}

	return AD7606C16_WriteReg(hadc,(AD7606C16_RegTypeDef_t)(AD7606_REG_CH1_OFFSET + ad7606c_channel_no), offset);
}
/**
 * @brief  Configures the phase calibration value of a specified channel.
 *
 * @param[in] hadc       Pointer to the AD7606C-16 handle structure.
 * @param[in] channel_no ADC channel to configure.
 * @param[in] phase      Phase calibration value (0x00 to 0xFF).
 *
 * @retval HAL_OK    Phase calibration updated successfully.
 * @retval HAL_ERROR Invalid parameters or SPI communication failure.
 */
HAL_StatusTypeDef AD7606C16_Set_Ch_Phase_Calib(AD7606C16_Handle_t *hadc, AD7606C16_Channel_t ad7606c_channel_no, uint8_t phase)
{
	if(hadc == NULL || hadc->hspi == NULL || hadc->CS_Port == NULL)
	{
	    return HAL_ERROR;
	}
	if(ad7606c_channel_no > AD7606C_CHANNEL_NO_8)
	{
	    return HAL_ERROR;
	}
	return AD7606C16_WriteReg(hadc,(AD7606C16_RegTypeDef_t)(AD7606_REG_CH1_PHASE + ad7606c_channel_no), phase);
}
/**
 * @brief  Enables or disables a digital diagnostic function of the AD7606C-16.
 * @details Reads the DIGITAL_DIAG_ENABLE register, modifies the bit corresponding
 *          to the selected diagnostic error, and writes the updated value back.
 *
 * @param[in] hadc   Pointer to the AD7606C-16 handle structure.
 * @param[in] error  Digital diagnostic error to configure.
 * @param[in] en_di  Enable/disable control for the selected diagnostic.
 *
 * @retval HAL_OK    Digital diagnostic configuration updated successfully.
 * @retval HAL_ERROR Invalid parameter or SPI communication failure.
 */
HAL_StatusTypeDef AD7606C16_Set_Digital_Diag_En(AD7606C16_Handle_t *hadc, AD7606C16_Diag_En_t ad7606c_diag_en, uint8_t en_di)
{
	if(hadc == NULL )
	{
		return HAL_ERROR;
	}
	if ((en_di > ENABLE) || (ad7606c_diag_en > AD7606C_EN_INTERFACE_CHECK))
	{
		return HAL_ERROR;
	}

	HAL_StatusTypeDef status;
	uint8_t rx;
	status = AD7606C16_ReadReg(hadc, AD7606_REG_DIGITAL_DIAG_ENABLE, &rx);
	if(status != HAL_OK)
	{
		return status;
	}

	if(en_di == ENABLE)
	{
		rx |= (1 << (uint8_t)ad7606c_diag_en);
	}
	else
	{
		rx &= ~(1 << (uint8_t)ad7606c_diag_en);
	}
	status = AD7606C16_WriteReg(hadc, AD7606_REG_DIGITAL_DIAG_ENABLE, rx);

	return status;
}
/**
 * @brief  Gets the status of a digital diagnostic error of the AD7606C-16.
 * @details Reads the DIGITAL_DIAG_ERR register and checks the bit corresponding
 *          to the specified diagnostic error.
 *
 * @param[in] hadc   Pointer to the AD7606C-16 handle structure.
 * @param[in] error  Digital diagnostic error to check.
 *
 * @retval ERR_SET    The specified diagnostic error is set.
 * @retval ERR_RESET  The specified diagnostic error is not set.
 * @retval 0x99       SPI communication failure.
 */
uint8_t AD7606C16_Get_Digital_Diag_Err(AD7606C16_Handle_t *hadc, AD7606C16_Diag_Error_t ad7606c_err)
{
	HAL_StatusTypeDef status;
	uint8_t rx;
	status = AD7606C16_ReadReg(hadc,AD7606_REG_DIGITAL_DIAG_ERR, &rx);
	if(status != HAL_OK)
	{
		return 0x99;
	}
	if(rx & (1 << ad7606c_err))
	{
		return ERR_SET;
	}
	return ERR_RESET;
}
/**
 * @brief  Enables or disables the open-detect function for a specified channel.
 * @details Reads the OPEN_DETECT_ENABLE register, modifies the bit corresponding
 *          to the selected channel, and writes the updated value back.
 *
 * @param[in] hadc       Pointer to the AD7606C-16 handle structure.
 * @param[in] channel_no ADC channel for which open detection is configured.
 * @param[in] en_di      Enable/disable control for the selected channel.
 *
 * @retval HAL_OK    Open-detect configuration updated successfully.
 * @retval HAL_ERROR Invalid parameter or SPI communication failure.
 */
HAL_StatusTypeDef AD7606C16_Set_Open_Detect(AD7606C16_Handle_t *hadc,AD7606C16_Channel_t ad7606c_channel_no,uint8_t en_di)
{
	if(hadc == NULL)
	{
		return HAL_ERROR;
	}
	if ((en_di > ENABLE) || (ad7606c_channel_no > AD7606C_CHANNEL_NO_8))
	{
		return HAL_ERROR;
	}
	HAL_StatusTypeDef status;
	uint8_t rx;

	status = AD7606C16_ReadReg(hadc, AD7606_REG_OPEN_DETECT_ENABLE, &rx);
	if(status != HAL_OK)
	{
		return status;
	}
	if(en_di == 0x01)
	{
		rx |= (1 << (uint8_t)ad7606c_channel_no);
	}
	else
	{
		rx &= ~(1 << (uint8_t)ad7606c_channel_no);
	}

	status = AD7606C16_WriteReg(hadc, AD7606_REG_OPEN_DETECT_ENABLE, rx);

	return status;
}
/**
 * @brief  Gets the open-detect status of a specified channel.
 * @details Reads the OPEN_DETECTED register and checks the bit corresponding
 *          to the selected channel.
 *
 * @param[in] hadc       Pointer to the AD7606C-16 handle structure.
 * @param[in] channel_no ADC channel for which the open-detect status is checked.
 *
 * @retval FLAG_SET    Open detection is indicated for the specified channel.
 * @retval FLAG_RESET  No open detection is indicated for the specified channel.
 * @retval 0x99        SPI communication failure.
 */
uint8_t AD7606C16_Get_Open_Detect(AD7606C16_Handle_t *hadc,AD7606C16_Channel_t ad7606c_channel_no)
{
	HAL_StatusTypeDef status;
	uint8_t rx;
	status = AD7606C16_ReadReg(hadc, AD7606_REG_OPEN_DETECTED, &rx);
	if(status != HAL_OK)
	{
		return 0x99;
	}
	if(rx & (1 << ad7606c_channel_no))
	{
		return FLAG_SET;
	}
	return FLAG_RESET;
}
/**
 * @brief  Configures the diagnostic multiplexer for a specified channel.
 * @details Writes the selected diagnostic multiplexer control value to the
 *          corresponding diagnostic multiplexer register for the channel pair.
 *
 * @param[in] hadc       Pointer to the AD7606C-16 handle structure.
 * @param[in] channel_no ADC channel for which the diagnostic multiplexer is configured.
 * @param[in] diag_mux   Diagnostic multiplexer selection.
 *
 * @retval HAL_OK    Diagnostic multiplexer configuration updated successfully.
 * @retval HAL_ERROR Invalid parameter or SPI communication failure.
 */
HAL_StatusTypeDef AD7606C16_Set_Diag_Mux_Ctrl(AD7606C16_Handle_t *hadc,AD7606C16_Channel_t ad7606c_channel_no,AD7606C16_Diag_Mux_t ad7606c_diag_mux)
{
	if(hadc == NULL)
	{
		return HAL_ERROR;
	}
	if((ad7606c_channel_no > AD7606C_CHANNEL_NO_8) || (ad7606c_diag_mux > AD7606C_DIAG_MUX_AVCC))
	{
		return HAL_ERROR;
	}
	HAL_StatusTypeDef status;
	uint8_t reg = 0;
	status = AD7606C16_ReadReg(hadc, (AD7606_REG_DIAG_MUX_CH1_CH2 + (ad7606c_channel_no / 2)), &reg);
	if(status != HAL_OK)
	{
		return status;
	}
	if(ad7606c_channel_no % 2)
	{
		reg &= __7606C16_CLEAR_UPPER_DIAG_MUX_CH;
		reg |= ad7606c_diag_mux << __AD7606C16_DIAG_MUX_UPPER_CH_POS;
	}
	else
	{
		reg &= __7606C16_CLEAR_LOWER_DIAG_MUX_CH;
		reg |= ad7606c_diag_mux << __AD7606C16_DIAG_MUX_LOWER_CH_POS;
	}
	return AD7606C16_WriteReg(hadc, (AD7606_REG_DIAG_MUX_CH1_CH2 + (ad7606c_channel_no / 2)), reg);
}
HAL_StatusTypeDef AD7606C16_Get_FS_CLK(AD7606C16_Handle_t *hadc, uint8_t *p_Data)
{
	return AD7606C16_ReadReg(hadc, AD7606_REG_FS_CLK_COUNTER, p_Data);
}
HAL_StatusTypeDef AD7606C16_Get_OS_CLK(AD7606C16_Handle_t *hadc, uint8_t *p_Data)
{
	return AD7606C16_ReadReg(hadc, AD7606_REG_OS_CLK_COUNTER, p_Data);
}

HAL_StatusTypeDef AD7606_Get_ADC_Value(AD7606C16_Handle_t *hadc, uint16_t *pData)
{
	if(hadc == NULL || hadc->hspi == NULL || hadc->CS_Port == NULL|| pData == NULL)
	{
		return HAL_ERROR;
	}
	HAL_StatusTypeDef status;
	uint16_t txx[8];
	memset(txx,0xFFFF,sizeof(txx));
	hadc->CONVST_Port->BSRR = (uint32_t)hadc->CONVST_Pin;
	delay_us(1);
	hadc->CONVST_Port->BSRR = (uint32_t)hadc->CONVST_Pin<<16;
	delay_us(1);

	while(hadc->BUSY_Port->IDR & hadc->BUSY_Pin);

	hadc->CS_Port->BSRR = ((uint32_t)hadc->CS_Pin << 16);

	status = HAL_SPI_TransmitReceive(hadc->hspi, (uint8_t*)&txx, (uint8_t*)pData, 8, AD7606C_SPI_DELAY);

	hadc->CS_Port->BSRR = hadc->CS_Pin;

	return status;
}
