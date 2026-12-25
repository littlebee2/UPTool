uint8_t PrepareRssi(uint16_t *pucAdcOffset)
{
/*1.RSSI高灵敏度使能*/
    RSSICON.bits.RSSI_RANGEEXTDIS = RSSI_RANGEEXT_EN;         // RSSI range extension enabled (high sensitivity)

/*2.1 VDD供电充足的情况下*/
    if (PCON1.bits.VDDBRNFLAG == 0)
    {
    /*激活VDDA调整器*/
        PCON0.bits.VDDARGLEN = 1;
        phcaiKEyLLGenFunc_timer0_delay_us( t_VDDA_PON_us );
	/*释放VDDA提供的部分的重置*/
        PCON0.bits.VDDARST = 0;
        if (PCON1.bits.VDDABRNFLAG == 0)
        {
            PCON2.bits.VDDABRNREG = 0;
        }
        else
        {
            return 0;
        }
    }
    else
    {
        return 0;
    }
    // step2:start critical section
    BEGIN_CRITICAL_SECTION();
    phcaiKEyLLGenFunc_CS_SetBatPORFlag( TRUE ); // set BATPORFLAG
    // step3:prepare for rssi measurement
    PRECON3.bits.DISCH1ACT = 1; // disable AGC of 3 channel
    PRECON4.bits.DISCH2ACT = 1;
    PRECON5.bits.DISCH3ACT = 1;
    PRECON10.bits.QLIM = 0;     // disable QLIM
    //******active QFACT if necessary
    // step4:preparation before power on
    if (SUCCESS != phcaiKEyLLGenFunc_RSSI_ADCInit(TRUE))
    {
        return	0;
    }
    // step5:power-on rssi and adc blocks 		// ????????????
    // step6:perform offset measurement
    *pucAdcOffset = phcaiKEyLLGenFunc_RSSI_MeasOffset(4,10);   //4times sample,interval 10us

    return 1;
}