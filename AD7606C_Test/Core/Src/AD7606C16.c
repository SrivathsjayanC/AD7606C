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
 * @brief  Initializes the AD7606C-16 ADC.
 * @details Validates the handle and GPIO ports, performs a full hardware reset,
 *          and configures the CONFIG register with the operating mode, DOUT mode,
 *          external oversampling clock, and status header settings.
 *
 * @param[in] hadc Pointer to the AD7606C-16 handle structure.
 *
 * @retval HAL_OK    ADC initialized and configured successfully.
 * @retval HAL_ERROR Invalid parameters, reset failure, or SPI communication failure.
 */
HAL_StatusTypeDef AD7606C16_Init (AD7606C16_Handle_t *hadc)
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

	if (AD7606C16_Reset_Full(hadc) != HAL_OK)
	{
		return HAL_ERROR;
	}

	delay_us(300); /* blocking delay added to wait to ensure ADC is ready after reset*/

	uint8_t reg = 0;
	HAL_StatusTypeDef status;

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

	status = AD7606C16_WriteReg(hadc, AD7606_REG_CONFIG, reg);
	if (status != HAL_OK)
	{
		return status;
	}
	status = AD7606C16_Move_to_ADC_Read_Mode(hadc);
	return status;
}
/**
 * @brief  Exits register mode and returns the AD7606C-16 to ADC read mode.
 * @details Transmits a 16-bit zero frame (0x0000) over SPI while pulling CS low
 *          to transition the device out of register mode after register read/write operations.
 *
 * @param[in] hadc Pointer to the AD7606C-16 handle structure.
 *
 * @retval HAL_OK    Transition command transmitted successfully.
 * @retval HAL_ERROR SPI communication failure.
 */
HAL_StatusTypeDef AD7606C16_Move_to_ADC_Read_Mode (AD7606C16_Handle_t *hadc)
{
	uint16_t tx = 0x0000;
	HAL_StatusTypeDef status;

	hadc->CS_Port->BSRR = (uint32_t)hadc->CS_Pin << 16U;

	status = HAL_SPI_Transmit(hadc->hspi, (uint8_t*)&tx, 1U, AD7606C_SPI_DELAY);

	hadc->CS_Port->BSRR = (uint32_t)hadc->CS_Pin;

	return status;
}
/**
 * @brief  Writes an 8-bit value to an AD7606C-16 register.
 * @details Packs the write enable, write command, register address, and 8-bit data
 *          into a 16-bit SPI frame and transmits it while asserting CS low.
 *
 * @param[in] hadc       Pointer to the AD7606C-16 handle structure.
 * @param[in] ad7606_reg Register address to write to.
 * @param[in] data       8-bit data value to write.
 *
 * @retval HAL_OK    Register written successfully.
 * @retval HAL_ERROR SPI communication failure.
 */
HAL_StatusTypeDef AD7606C16_WriteReg (AD7606C16_Handle_t *hadc, AD7606C16_RegTypeDef_t ad7606_reg, uint8_t data)
{
	HAL_StatusTypeDef status;
	uint16_t tx = 0;

	tx = (((uint16_t)__AD7606C16_WEN << __AD7606C16_WEN_POS) |
		  ((uint16_t)__AD7606C16_WRITE << __AD7606C16_WRITE_READ_POS) |
		  ((uint16_t)ad7606_reg << __AD7606C16_ADDR_POS) |
		  ((uint16_t)data << __AD7606C16_DATA_POS));

	hadc->CS_Port->BSRR = (uint32_t)hadc->CS_Pin<<16U;

	status = HAL_SPI_Transmit(hadc->hspi, (uint8_t*)&tx, 1, AD7606C_SPI_DELAY);

	hadc->CS_Port->BSRR = (uint32_t)hadc->CS_Pin;

	return status;
}
/**
 * @brief  Reads an 8-bit register from the AD7606C-16.
 * @details Validates the input pointers and performs two 16-bit SPI transfers
 *          with CS toggled between frames. The first transfer sends the read command
 *          and register address, and the second transfer clocks out the register data.
 *
 * @param[in]  hadc       Pointer to the AD7606C-16 handle structure.
 * @param[in]  ad7606_reg Register address to read from.
 * @param[out] p_Data     Pointer to store the retrieved 8-bit register value.
 *
 * @retval HAL_OK    Register read successfully.
 * @retval HAL_ERROR Invalid parameters or SPI communication failure.
 */
HAL_StatusTypeDef AD7606C16_ReadReg (AD7606C16_Handle_t *hadc, AD7606C16_RegTypeDef_t ad7606_reg, uint8_t * p_Data)
{
	if ((hadc == NULL) || (hadc->hspi == NULL) || (hadc->CS_Port == NULL) || (p_Data == NULL))
	{
		return HAL_ERROR;
	}
	uint16_t tx = 0;
	uint16_t rx_buff = 0;
	HAL_StatusTypeDef status;

	tx = (((uint16_t)__AD7606C16_WEN << __AD7606C16_WEN_POS) |
			((uint16_t)__AD7606C16_READ << __AD7606C16_WRITE_READ_POS) |
			((uint16_t)ad7606_reg << __AD7606C16_ADDR_POS));

	hadc->CS_Port->BSRR = hadc->CS_Pin << 16U;

	status = HAL_SPI_TransmitReceive(hadc->hspi, (uint8_t*)&tx, (uint8_t*)&rx_buff, 1, AD7606C_SPI_DELAY);

	hadc->CS_Port->BSRR = hadc->CS_Pin;
	if (status != HAL_OK)
	{
	    return status;
	}
	hadc->CS_Port->BSRR = hadc->CS_Pin << 16U;

	status = HAL_SPI_TransmitReceive(hadc->hspi, (uint8_t*)&tx, (uint8_t*)&rx_buff, 1, AD7606C_SPI_DELAY);

	hadc->CS_Port->BSRR = hadc->CS_Pin;

	*p_Data = (uint8_t)rx_buff;

	return status;
}
/**
 * @brief  Performs a full hardware reset of the AD7606C-16.
 * @details Validates the handle and reset GPIO port, then pulses the RESET pin high
 *          for 5 microseconds to restore all user registers to their default values.
 *
 * @param[in] hadc Pointer to the AD7606C-16 handle structure.
 *
 * @retval HAL_OK    Hardware reset pulse generated successfully.
 * @retval HAL_ERROR Invalid handle or reset GPIO port pointer.
 */
HAL_StatusTypeDef AD7606C16_Reset_Full (AD7606C16_Handle_t *hadc)
{
	if ((hadc == NULL) || (hadc->RST_Port == NULL))
	{
		return HAL_ERROR;
	}

	hadc->RST_Port->BSRR = (uint32_t)hadc->RST_Pin;
	delay_us(5); /* blocking delay for full reset pulse duration*/
	hadc->RST_Port->BSRR = (uint32_t)hadc->RST_Pin << 16U;
	return HAL_OK;
}
/**
 * @brief  Configures the input voltage range of a specified channel.
 * @details Validates the handle, channel number, and range selection, then performs
 *          a read-modify-write operation on the corresponding channel-pair range
 *          register to update the selected channel without altering its paired channel.
 *
 * @param[in] hadc               Pointer to the AD7606C-16 handle structure.
 * @param[in] ad7606c_channel_no ADC channel to configure.
 * @param[in] ad7606c_range      Input voltage range selection.
 *
 * @retval HAL_OK    Channel range updated successfully.
 * @retval HAL_ERROR Invalid parameters or SPI communication failure.
 */
HAL_StatusTypeDef AD7606C16_Set_Ch_Range (AD7606C16_Handle_t *hadc, AD7606C16_Channel_t ad7606c_channel_no, AD7606C16_Range_t ad7606c_range)
{
	if (hadc == NULL || hadc->hspi == NULL)
	{
	    return HAL_ERROR;
	}

	if ((ad7606c_channel_no > AD7606C_CHANNEL_NO_8) ||
			(ad7606c_range > AD7606C_RANGE_DIFF_20V))
	{
	    return HAL_ERROR;
	}

	HAL_StatusTypeDef status;
	uint8_t reg = 0;

	status = AD7606C16_ReadReg(hadc, (AD7606C16_RegTypeDef_t)(AD7606_REG_RANGE_CH1_CH2 + (ad7606c_channel_no / 2)), &reg);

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
	return AD7606C16_WriteReg(hadc, (AD7606C16_RegTypeDef_t)(AD7606_REG_RANGE_CH1_CH2 + (ad7606c_channel_no / 2)), reg);
}
/**
 * @brief  Enables or disables high bandwidth mode for a specified channel.
 * @details Validates the handle, channel number, and control flag, then performs
 *          a read-modify-write operation on the BANDWIDTH register to set or clear
 *          the bit corresponding to the selected channel.
 *
 * @param[in] hadc               Pointer to the AD7606C-16 handle structure.
 * @param[in] ad7606c_channel_no ADC channel to configure.
 * @param[in] En_Di              Enable or disable control for high bandwidth mode (ENABLE / DISABLE).
 *
 * @retval HAL_OK    High bandwidth configuration updated successfully.
 * @retval HAL_ERROR Invalid parameters or SPI communication failure.
 */
HAL_StatusTypeDef AD7606C16_Set_Ch_High_Bandwidth (AD7606C16_Handle_t *hadc, AD7606C16_Channel_t ad7606c_channel_no, uint8_t En_Di)
{
	if (hadc == NULL || hadc->hspi == NULL)
	{
		return HAL_ERROR;
	}

	if (ad7606c_channel_no > AD7606C_CHANNEL_NO_8 || En_Di > ENABLE)
	{
		return HAL_ERROR;
	}
	uint8_t reg = 0;
	HAL_StatusTypeDef status;
	status = AD7606C16_ReadReg(hadc, AD7606_REG_BANDWIDTH, &reg);
	if (status != HAL_OK)
	{
		return status;
	}
	if (En_Di == ENABLE)
	{
		reg |= 0x01 << ad7606c_channel_no;
	}
	else
	{
		reg &= __AD7606C16_CLEAR_BW(ad7606c_channel_no);
	}
	return AD7606C16_WriteReg(hadc, AD7606_REG_BANDWIDTH, reg);
}

/**
 * @brief  Gets the high bandwidth mode status of a specified channel.
 * @details Validates the handle and channel number, reads the BANDWIDTH register,
 *          and returns the bit mask corresponding to the selected channel.
 *
 * @param[in] hadc               Pointer to the AD7606C-16 handle structure.
 * @param[in] ad7606c_channel_no ADC channel to query.
 *
 * @retval Non-zero  High bandwidth mode is enabled for the specified channel.
 * @retval 0         High bandwidth mode is disabled for the specified channel.
 * @retval HAL_ERROR Invalid handle, SPI pointer, or channel number.
 * @retval 0x99      SPI communication failure.
 */
uint8_t AD7606C16_Get_Ch_High_Bandwidth (AD7606C16_Handle_t *hadc, AD7606C16_Channel_t ad7606c_channel_no)
{
	if (hadc == NULL || hadc->hspi == NULL)
	{
		return 0x99;
	}

	if (ad7606c_channel_no > AD7606C_CHANNEL_NO_8)
	{
		return 0x99;
	}
	uint8_t reg = 0;
	HAL_StatusTypeDef status;
	status = AD7606C16_ReadReg(hadc, AD7606_REG_BANDWIDTH, &reg);
	if (status != HAL_OK)
	{
		return 0x99;
	}

	status = AD7606C16_Move_to_ADC_Read_Mode(hadc);

	if (status != HAL_OK)
	{
		return 0x99;
	}

	return ((reg & (0x01 << ad7606c_channel_no)) >> ad7606c_channel_no);
}
/**
 * @brief  Configures the oversampling ratio of the AD7606C-16.
 * @details Validates the oversampling ratio parameter and performs a
 *          read-modify-write operation on the OVERSAMPLING register to
 *          update the oversampling ratio bits without altering the padding setting.
 *
 * @param[in] hadc             Pointer to the AD7606C-16 handle structure.
 * @param[in] ad7606c_os_ratio Oversampling ratio selection (up to AD7606C_OS_256).
 *
 * @retval HAL_OK    Oversampling ratio updated successfully.
 * @retval HAL_ERROR Invalid parameters or SPI communication failure.
 */
HAL_StatusTypeDef AD7606C16_Set_Oversampling_Ratio (AD7606C16_Handle_t *hadc, AD7606C16_Os_Ratio_t ad7606c_os)
{
	if (ad7606c_os > AD7606C_OS_256)
	{
		return HAL_ERROR;
	}
	uint8_t reg = 0;
	HAL_StatusTypeDef status;

	status = AD7606C16_ReadReg(hadc, AD7606_REG_OVERSAMPLING, &reg);
	if (status != HAL_OK)
	{
		return status;
	}

	reg &= __7606C16_CLEAR_OS_RATIO;
	reg |= ad7606c_os << __AD7606C16_OS_RATIO_POS;

	return AD7606C16_WriteReg(hadc, AD7606_REG_OVERSAMPLING, reg);
}
/**
 * @brief  Configures the oversampling padding of the AD7606C-16.
 * @details Validates the oversampling padding parameter and performs a
 *          read-modify-write operation on the OVERSAMPLING register to
 *          update the padding bits without altering the oversampling ratio.
 *
 * @param[in] hadc           Pointer to the AD7606C-16 handle structure.
 * @param[in] ad7606c_os_pad Oversampling padding selection (up to AD7606C_OS_PAD_15).
 *
 * @retval HAL_OK    Oversampling padding updated successfully.
 * @retval HAL_ERROR Invalid parameters or SPI communication failure.
 */
HAL_StatusTypeDef AD7606C16_Set_Oversampling_Padding (AD7606C16_Handle_t *hadc, AD7606C16_Os_Pad_t ad7606c_os_pad)
{
	if (ad7606c_os_pad > AD7606C_OS_PAD_15)
	{
		return HAL_ERROR;
	}
	uint8_t reg = 0;
	HAL_StatusTypeDef status;
	status = AD7606C16_ReadReg(hadc, AD7606_REG_OVERSAMPLING, &reg);
	if (status != HAL_OK)
	{
		return status;
	}

	reg &= __7606C16_CLEAR_OS_PAD;
	reg |= ad7606c_os_pad << __AD7606C16_OS_PAD_POS;

	return AD7606C16_WriteReg(hadc, AD7606_REG_OVERSAMPLING, reg);
}

/**
 * @brief  Configures the gain calibration value of a specified channel.
 * @details Validates the handle, SPI/CS pointers, channel number, and gain range,
 *          then writes the gain calibration value to the corresponding channel
 *          gain register.
 *
 * @param[in] hadc               Pointer to the AD7606C-16 handle structure.
 * @param[in] ad7606c_channel_no ADC channel to configure.
 * @param[in] gain               Gain calibration value (up to __AD7606C16_MAX_GAIN).
 *
 * @retval HAL_OK    Gain calibration updated successfully.
 * @retval HAL_ERROR Invalid parameters or SPI communication failure.
 */
HAL_StatusTypeDef AD7606C16_Set_Ch_Gain_Calib (AD7606C16_Handle_t *hadc, AD7606C16_Channel_t ad7606c_channel_no, uint8_t gain)
{
	if (hadc == NULL || hadc->hspi == NULL || hadc->CS_Port == NULL)
	{
	    return HAL_ERROR;
	}

	if ((ad7606c_channel_no > AD7606C_CHANNEL_NO_8) ||
			(gain > __AD7606C16_MAX_GAIN))
	{
	    return HAL_ERROR;
	}
	return AD7606C16_WriteReg(hadc, (AD7606C16_RegTypeDef_t)(AD7606_REG_CH1_GAIN + ad7606c_channel_no), gain);
}
/**
 * @brief  Reads the gain calibration value of a specified channel.
 * @details Validates the handle, SPI/CS pointers, output buffer pointer, and channel number,
 *          then reads the gain calibration value from the corresponding channel gain register.
 *
 * @param[in]  hadc               Pointer to the AD7606C-16 handle structure.
 * @param[in]  ad7606c_channel_no ADC channel to query.
 * @param[out] p_Data             Pointer to store the retrieved gain calibration value.
 *
 * @retval HAL_OK    Gain calibration value read successfully.
 * @retval HAL_ERROR Invalid parameters or SPI communication failure.
 */
HAL_StatusTypeDef AD7606C16_Get_Ch_Gain_Calib (AD7606C16_Handle_t *hadc, AD7606C16_Channel_t ad7606c_channel_no, uint8_t * p_Data)
{
	if (hadc == NULL || hadc->hspi == NULL || hadc->CS_Port == NULL || p_Data == NULL)
	{
	    return HAL_ERROR;
	}

	if (ad7606c_channel_no > AD7606C_CHANNEL_NO_8)
	{
	    return HAL_ERROR;
	}
	HAL_StatusTypeDef status;
	status = AD7606C16_ReadReg(hadc, (AD7606C16_RegTypeDef_t)(AD7606_REG_CH1_GAIN + ad7606c_channel_no), p_Data);
	if (status != HAL_OK)
	{
		return status;
	}
	status = AD7606C16_Move_to_ADC_Read_Mode(hadc);
	return status;
}
/**
 * @brief  Configures the offset calibration value of a specified channel.
 * @details Validates the handle, SPI/CS pointers, and channel number, then
 *          writes the signed 8-bit offset calibration value to the corresponding
 *          channel offset register.
 *
 * @param[in] hadc               Pointer to the AD7606C-16 handle structure.
 * @param[in] ad7606c_channel_no ADC channel to configure.
 * @param[in] offset             Signed 8-bit offset calibration value.
 *
 * @retval HAL_OK    Offset calibration updated successfully.
 * @retval HAL_ERROR Invalid parameters or SPI communication failure.
 */
HAL_StatusTypeDef AD7606C16_Set_Ch_Offset_Calib (AD7606C16_Handle_t *hadc, AD7606C16_Channel_t ad7606c_channel_no, int8_t offset)
{
	if (hadc == NULL || hadc->hspi == NULL || hadc->CS_Port == NULL)
	{
	    return HAL_ERROR;
	}
	if (ad7606c_channel_no > AD7606C_CHANNEL_NO_8)
	{
	    return HAL_ERROR;
	}
	uint8_t rx = 0;
	rx = offset - 0x80;
	return AD7606C16_WriteReg(hadc,(AD7606C16_RegTypeDef_t)(AD7606_REG_CH1_OFFSET + ad7606c_channel_no), rx	);
}
/**
 * @brief  Reads the offset calibration value of a specified channel.
 * @details Validates the handle, SPI/CS pointers, output buffer pointer, and channel number,
 *          then reads the offset calibration value from the corresponding channel offset register.
 *
 * @param[in]  hadc               Pointer to the AD7606C-16 handle structure.
 * @param[in]  ad7606c_channel_no ADC channel to query.
 * @param[out] p_Data             Pointer to store the retrieved offset calibration value.
 *
 * @retval HAL_OK    Offset calibration value read successfully.
 * @retval HAL_ERROR Invalid parameters or SPI communication failure.
 */
HAL_StatusTypeDef AD7606C16_Get_Ch_Offset_Calib (AD7606C16_Handle_t *hadc, AD7606C16_Channel_t ad7606c_channel_no, uint8_t * p_Data)
{
	if (hadc == NULL || hadc->hspi == NULL || hadc->CS_Port == NULL || p_Data == NULL)
	{
	    return HAL_ERROR;
	}
	if (ad7606c_channel_no > AD7606C_CHANNEL_NO_8)
	{
	    return HAL_ERROR;
	}
	HAL_StatusTypeDef status;
	status = AD7606C16_ReadReg(hadc, (AD7606C16_RegTypeDef_t)(AD7606_REG_CH1_OFFSET + ad7606c_channel_no), p_Data);
	if (status != HAL_OK)
	{
		return status;
	}
	status = AD7606C16_Move_to_ADC_Read_Mode(hadc);
	return status;
}
/**
 * @brief  Configures the phase calibration value of a specified channel.
 * @details Validates the handle, SPI/CS pointers, and channel number, then
 *          writes the 8-bit phase calibration value to the corresponding
 *          channel phase register.
 *
 * @param[in] hadc               Pointer to the AD7606C-16 handle structure.
 * @param[in] ad7606c_channel_no ADC channel to configure.
 * @param[in] phase              8-bit phase calibration value (0x00 to 0xFF).
 *
 * @retval HAL_OK    Phase calibration updated successfully.
 * @retval HAL_ERROR Invalid parameters or SPI communication failure.
 */
HAL_StatusTypeDef AD7606C16_Set_Ch_Phase_Calib (AD7606C16_Handle_t *hadc, AD7606C16_Channel_t ad7606c_channel_no, uint8_t phase)
{
	if (hadc == NULL || hadc->hspi == NULL || hadc->CS_Port == NULL)
	{
	    return HAL_ERROR;
	}
	if (ad7606c_channel_no > AD7606C_CHANNEL_NO_8)
	{
	    return HAL_ERROR;
	}
	return AD7606C16_WriteReg(hadc,(AD7606C16_RegTypeDef_t)(AD7606_REG_CH1_PHASE + ad7606c_channel_no), phase);
}
/**
 * @brief  Reads the phase calibration value of a specified channel.
 * @details Validates the handle, SPI/CS pointers, output buffer pointer, and channel number,
 *          then reads the phase calibration value from the corresponding channel phase register.
 *
 * @param[in]  hadc               Pointer to the AD7606C-16 handle structure.
 * @param[in]  ad7606c_channel_no ADC channel to query.
 * @param[out] p_Data             Pointer to store the retrieved phase calibration value.
 *
 * @retval HAL_OK    Phase calibration value read successfully.
 * @retval HAL_ERROR Invalid parameters or SPI communication failure.
 */
HAL_StatusTypeDef AD7606C16_Get_Ch_Phase_Calib (AD7606C16_Handle_t *hadc, AD7606C16_Channel_t ad7606c_channel_no, uint8_t * p_Data)
{
	if (hadc == NULL || hadc->hspi == NULL || hadc->CS_Port == NULL || p_Data == NULL)
	{
	    return HAL_ERROR;
	}
	if (ad7606c_channel_no > AD7606C_CHANNEL_NO_8)
	{
	    return HAL_ERROR;
	}
	HAL_StatusTypeDef status;
	status = AD7606C16_ReadReg(hadc, (AD7606C16_RegTypeDef_t)(AD7606_REG_CH1_PHASE + ad7606c_channel_no), p_Data);
	if (status != HAL_OK)
	{
		return status;
	}
	status = AD7606C16_Move_to_ADC_Read_Mode(hadc);
	return status;
}
/**
 * @brief  Enables or disables a digital diagnostic function of the AD7606C-16.
 * @details Validates the handle, diagnostic selection, and control flag, then performs
 *          a read-modify-write operation on the DIGITAL_DIAG_ENABLE register to set
 *          or clear the bit corresponding to the selected diagnostic feature.
 *
 * @param[in] hadc            Pointer to the AD7606C-16 handle structure.
 * @param[in] ad7606c_diag_en Digital diagnostic function to configure.
 * @param[in] en_di           Enable or disable control for the selected diagnostic (ENABLE / DISABLE).
 *
 * @retval HAL_OK    Digital diagnostic configuration updated successfully.
 * @retval HAL_ERROR Invalid parameters or SPI communication failure.
 */
HAL_StatusTypeDef AD7606C16_Set_Digital_Diag_En (AD7606C16_Handle_t *hadc, AD7606C16_Diag_En_t ad7606c_en, uint8_t en_di)
{
	if (hadc == NULL )
	{
		return HAL_ERROR;
	}
	if ((en_di > ENABLE) || (ad7606c_en > AD7606C_EN_INTERFACE_CHECK))
	{
		return HAL_ERROR;
	}

	HAL_StatusTypeDef status;
	uint8_t rx;
	status = AD7606C16_ReadReg(hadc, AD7606_REG_DIGITAL_DIAG_ENABLE, &rx);
	if (status != HAL_OK)
	{
		return status;
	}

	if (en_di == ENABLE)
	{
		rx |= (1 << (uint8_t)ad7606c_en);
	}
	else
	{
		rx &= ~(1 << (uint8_t)ad7606c_en);
	}
	status = AD7606C16_WriteReg(hadc, AD7606_REG_DIGITAL_DIAG_ENABLE, rx);

	return status;
}
/**
 * @brief  Gets the status of a specified digital diagnostic error of the AD7606C-16.
 * @details Reads the DIGITAL_DIAG_ERR register and checks the bit corresponding
 *          to the specified diagnostic error.
 *
 * @param[in] hadc        Pointer to the AD7606C-16 handle structure.
 * @param[in] ad7606c_err Digital diagnostic error to check.
 *
 * @retval ERR_SET   The specified diagnostic error is set.
 * @retval ERR_RESET The specified diagnostic error is not set.
 * @retval 0x99      SPI communication failure or invalid parameters.
 */
uint8_t AD7606C16_Get_Digital_Diag_Err (AD7606C16_Handle_t *hadc, AD7606C16_Diag_Error_t ad7606c_err)
{
	HAL_StatusTypeDef status;
	uint8_t rx;
	status = AD7606C16_ReadReg(hadc,AD7606_REG_DIGITAL_DIAG_ERR, &rx);
	if (status != HAL_OK)
	{
		return 0x99;
	}
	status = AD7606C16_Move_to_ADC_Read_Mode(hadc);
	if (status != HAL_OK)
	{
		return 0x99;
	}
	if ((rx & (1 << ad7606c_err)) >> ad7606c_err)
	{
		return ERR_SET;
	}
	return ERR_RESET;
}
/**
 * @brief  Enables or disables open-circuit detection for a specified channel.
 * @details Validates the handle, channel number, and control flag, then performs
 *          a read-modify-write operation on the OPEN_DETECT_ENABLE register to set
 *          or clear the bit corresponding to the selected channel.
 *
 * @param[in] hadc               Pointer to the AD7606C-16 handle structure.
 * @param[in] ad7606c_channel_no ADC channel to configure.
 * @param[in] en_di              Enable or disable control for open-circuit detection (ENABLE / DISABLE).
 *
 * @retval HAL_OK    Open-detect configuration updated successfully.
 * @retval HAL_ERROR Invalid parameters or SPI communication failure.
 */
HAL_StatusTypeDef AD7606C16_Set_Open_Detect (AD7606C16_Handle_t *hadc, AD7606C16_Channel_t ad7606c_channel_no, uint8_t en_di)
{
	if (hadc == NULL)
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
	if (status != HAL_OK)
	{
		return status;
	}
	if (en_di == ENABLE)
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
 * @brief  Gets the open-circuit detection status of a specified channel.
 * @details Reads the OPEN_DETECTED register and checks the bit corresponding
 *          to the specified channel.
 *
 * @param[in] hadc               Pointer to the AD7606C-16 handle structure.
 * @param[in] ad7606c_channel_no ADC channel to check.
 *
 * @retval FLAG_SET   Open-circuit condition is detected for the specified channel.
 * @retval FLAG_RESET No open-circuit condition is detected for the specified channel.
 * @retval 0x99       SPI communication failure or invalid parameters.
 */
uint8_t AD7606C16_Get_Open_Detect (AD7606C16_Handle_t *hadc, AD7606C16_Channel_t ad7606c_channel_no)
{
	HAL_StatusTypeDef status;
	uint8_t rx;
	status = AD7606C16_ReadReg(hadc, AD7606_REG_OPEN_DETECTED, &rx);
	if (status != HAL_OK)
	{
		return 0x99;
	}
	status = AD7606C16_Move_to_ADC_Read_Mode(hadc);
	if (status != HAL_OK)
	{
		return 0x99;
	}
	if ((rx & (1 << ad7606c_channel_no)) >> ad7606c_channel_no)
	{
		return FLAG_SET;
	}
	return FLAG_RESET;
}
/**
 * @brief  Configures the diagnostic multiplexer for a specified channel.
 * @details Validates the handle, channel number, and diagnostic multiplexer selection,
 *          then performs a read-modify-write operation on the corresponding channel-pair
 *          diagnostic multiplexer register to update the selected channel without altering
 *          its paired channel.
 *
 * @pre    The selected channel range must be configured to single-ended +/-10 V.
 * @note   Channel 8 (AD7606C_CHANNEL_NO_8) is recommended per the AD7606C-16 datasheet.
 *
 * @param[in] hadc               Pointer to the AD7606C-16 handle structure.
 * @param[in] ad7606c_channel_no ADC channel to configure.
 * @param[in] ad7606c_diag_mux   Diagnostic multiplexer input selection (up to AD7606C_DIAG_MUX_AVCC).
 *
 * @retval HAL_OK    Diagnostic multiplexer configuration updated successfully.
 * @retval HAL_ERROR Invalid parameters or SPI communication failure.
 */
HAL_StatusTypeDef AD7606C16_Set_Diag_Mux_Ctrl (AD7606C16_Handle_t *hadc, AD7606C16_Channel_t ad7606c_channel_no, AD7606C16_Diag_Mux_t ad7606c_diag_mux)
{
	if (hadc == NULL)
	{
		return HAL_ERROR;
	}
	if ((ad7606c_channel_no > AD7606C_CHANNEL_NO_8) || (ad7606c_diag_mux > AD7606C_DIAG_MUX_AVCC))
	{
		return HAL_ERROR;
	}
	HAL_StatusTypeDef status;
	uint8_t reg = 0;
	status = AD7606C16_ReadReg(hadc, (AD7606_REG_DIAG_MUX_CH1_CH2 + (ad7606c_channel_no / 2)), &reg);
	if (status != HAL_OK)
	{
		return status;
	}
	if (ad7606c_channel_no % 2)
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
/**
 * @brief  Reads the sampling frequency clock counter register of the AD7606C-16.
 * @details Reads the 8-bit value from the FS_CLK_COUNTER register via SPI.
 *
 * @param[in]  hadc   Pointer to the AD7606C-16 handle structure.
 * @param[out] p_Data Pointer to store the retrieved FS_CLK counter value.
 *
 * @retval HAL_OK    FS_CLK counter read successfully.
 * @retval HAL_ERROR Invalid parameters or SPI communication failure.
 */
HAL_StatusTypeDef AD7606C16_Get_FS_CLK (AD7606C16_Handle_t *hadc, uint8_t * p_Data)
{
	if (hadc == NULL || p_Data == NULL)
	{
		return HAL_ERROR;
	}
	HAL_StatusTypeDef status;
	status = AD7606C16_ReadReg(hadc, AD7606_REG_FS_CLK_COUNTER, p_Data);
	if (status != HAL_OK)
	{
		return status;
	}
	status = AD7606C16_Move_to_ADC_Read_Mode(hadc);
	return status;
}
/**
 * @brief  Reads the oversampling clock counter register of the AD7606C-16.
 * @details Reads the 8-bit value from the OS_CLK_COUNTER register via SPI.
 *
 * @param[in]  hadc   Pointer to the AD7606C-16 handle structure.
 * @param[out] p_Data Pointer to store the retrieved OS_CLK counter value.
 *
 * @retval HAL_OK    OS_CLK counter read successfully.
 * @retval HAL_ERROR Invalid parameters or SPI communication failure.
 */
HAL_StatusTypeDef AD7606C16_Get_OS_CLK (AD7606C16_Handle_t *hadc, uint8_t * p_Data)
{
	if (hadc == NULL || p_Data == NULL)
	{
		return HAL_ERROR;
	}
	HAL_StatusTypeDef status;
	status = AD7606C16_ReadReg(hadc, AD7606_REG_OS_CLK_COUNTER, p_Data);
	if (status != HAL_OK)
	{
		return status;
	}
	status = AD7606C16_Move_to_ADC_Read_Mode(hadc);
	return status;
}
/**
 * @brief  Triggers an ADC conversion and reads conversion results for all 8 channels.
 * @details Validates the handle, SPI/CS pointers, and output buffer pointer, pulses
 *          the CONVST pin to initiate simultaneous sampling, waits for the BUSY pin
 *          to go low, and clocks out eight 16-bit channel conversion values over SPI.
 *
 * @param[in]  hadc   Pointer to the AD7606C-16 handle structure.
 * @param[out] p_Data Pointer to a buffer of at least 8 uint16_t elements to store the ADC results.
 *
 * @retval HAL_OK    ADC conversion values read successfully.
 * @retval HAL_ERROR Invalid parameters or SPI communication failure.
 */
HAL_StatusTypeDef AD7606_Get_ADC_Value (AD7606C16_Handle_t *hadc, int16_t * p_Data)
{
	if (hadc == NULL || hadc->hspi == NULL || hadc->CS_Port == NULL|| p_Data == NULL)
	{
		return HAL_ERROR;
	}
	HAL_StatusTypeDef status;
	uint16_t txx[8];
	memset(txx,0xFFFF,sizeof(txx));
	hadc->CONVST_Port->BSRR = (uint32_t)hadc->CONVST_Pin;
	delay_us(1);
	hadc->CONVST_Port->BSRR = (uint32_t)hadc->CONVST_Pin<<16;

	while(hadc->BUSY_Port->IDR & hadc->BUSY_Pin);

	hadc->CS_Port->BSRR = ((uint32_t)hadc->CS_Pin << 16);

	status = HAL_SPI_TransmitReceive(hadc->hspi, (uint8_t*)&txx, (uint8_t*)p_Data, 8, AD7606C_SPI_DELAY);

	hadc->CS_Port->BSRR = hadc->CS_Pin;

	return status;
}
