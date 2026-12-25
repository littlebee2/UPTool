uint8_t StopRssi(void)
{
    PCON2.bits.R2MSDET = 1U;

    phcaiKEyLLGenFunc_RSSI_ADCStop();

    PRECON3.bits.DISCH1ACT = 0;
    PRECON4.bits.DISCH2ACT = 0;
    PRECON5.bits.DISCH3ACT = 0;

    if ((BATSYS0.bits.BATRGLEN == 0U) || (BATSYS0.bits.BATRGLRST == 1U))
    {
        hw_power_off();;
    }

    phcaiKEyLLGenFunc_CS_SetBatPORFlag( FALSE );

    END_CRITICAL_SECTION();

    if (PCON2.bits.VDDABRNREG == 1)
    {
        return 0;
    }

    return 1;
}