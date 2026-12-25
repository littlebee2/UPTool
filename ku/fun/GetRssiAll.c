void GetRssiAll(void)  
{
  
    phcaiKEyLLGenFunc_RssiRange_t x;
    uint8_t u8_data1 = 0x1;
    phcaiKEyLLGenFunc_RssiRange_t y;
    phcaiKEyLLGenFunc_RssiRange_t z;

  
    uint16_t u16_ADC_CH1;
    uint16_t u16_ADC_CH2;
    uint16_t u16_ADC_CH3;
    uint16_t u16_AdcOffset;
    phcaiKEyLLGenFunc_RssiRange_t Range_CH1;
    phcaiKEyLLGenFunc_RssiRange_t Range_CH2;
    phcaiKEyLLGenFunc_RssiRange_t Range_CH3;
    uint32_t u32_Rssi_Data;
    //uint32_t u32_Rssi_Data2;
    uint16_t u8Var[2];

    WDRESET;
    // **************calculate rssi about X \ Y \ Z********************
/*1.打开RSSI的电源准备工作*/
	if (0 == PrepareRssi(&u16_AdcOffset))
    {
        PCON0.bits.VDDARGLEN = 0;
        hw_refresh_VBAT_VBATREG_registers();
        return;
   
    }
/*2. 计算3各通道的强度*/
    Range_CH1 = CalculateChRssi(CH1, &u16_ADC_CH1);
    Range_CH2 = CalculateChRssi(CH2, &u16_ADC_CH2);
    Range_CH3 = CalculateChRssi(CH3, &u16_ADC_CH3);
/*3.关闭RSSI*/
    if (0 == StopRssi())
    {
        PCON0.bits.VDDARGLEN = 0;
        hw_refresh_VBAT_VBATREG_registers();
        return;
    }

    // process RSSI measure results
    WDRESET;
    PCON2.val |= 0x2;
/*4.转换数据*/
    u16_ADC_CH1 = ConvertRssi(u16_AdcOffset, u16_ADC_CH1, Range_CH1);
    u16_ADC_CH2 = ConvertRssi(u16_AdcOffset, u16_ADC_CH2, Range_CH2);
    u16_ADC_CH3 = ConvertRssi(u16_AdcOffset, u16_ADC_CH3, Range_CH3);
    
    u16_ADC_CH1 = sub_3C60(0x1,u16_ADC_CH1);
    u16_ADC_CH2 = sub_3C60(0x2,u16_ADC_CH2);
    u16_ADC_CH3 = sub_3C60(0x3,u16_ADC_CH3);
/*5.刷新2ms间隔复位*/
    PCON2.bits.R2MSDET = 0x1;
    g_data_18E = (u16_ADC_CH1 + u16_ADC_CH2 + u16_ADC_CH3) / 0x3; 
    phcaiKEyLLGenFunc_CS_ULPEE_ReadPage(&g_u8_Key0[1],0x7E);
    
    u8Var[1] = (uint16_t)(g_u8_Key0[2] << 0x8);
    u8Var[1] |= (uint16_t)(g_u8_Key0[3]);
    g_key_1B9 = 0x1;
    
    if(g_data_18E < u8Var[1])
    {
        g_key_1B9 = 0x2;
    }
    PCON2.bits.R2MSDET = 0x1;
}