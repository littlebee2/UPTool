 uint16_t ConvertRssi(uint16_t u16_ADCOffset, 
					  uint16_t u16_ADC, 
					  phcaiKEyLLGenFunc_RssiRange_t e_range)
{
    uint32_t	u32_ADC = 0;
    uint32_t	u32_ADCOffset = 0;
    uint16_t	u16_Res = 0;

    PCON2.bits.R2MSDET = 1U; 

    if (u16_ADC < u16_ADCOffset)
    {
        return (u32_ADC);
    }
    else
    {
        u16_ADC -= u16_ADCOffset;
    }

    if (e_range==RSSI_RANGE_54dB)
        u32_ADC = u16_ADC / 8;

    else if (e_range==RSSI_RANGE_36dB)
        u32_ADC = u16_ADC;

    else if (e_range==RSSI_RANGE_18dB)
        u32_ADC = (uint32_t)u16_ADC *(uint32_t)8;

    else if (e_range==RSSI_RANGE_0dB)
        u32_ADC = (uint32_t)u16_ADC * (uint32_t)64;

    else if (e_range==RSSI_RANGE_m18dB)	
        u32_ADC = (uint32_t)u16_ADC * (uint32_t)512;

    else if (e_range==RSSI_RANGE_LIM)
        u32_ADC	=	0xFFFF;

    else
        u32_ADC = 0xFFFF;


    if (u32_ADC >= (uint32_t)0xffff)
    {
        u16_Res	=	0xffff;
    }
    else
    {
        u16_Res = (uint16_t)u32_ADC;
    }
    return (u16_Res);
}