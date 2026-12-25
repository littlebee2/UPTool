phcaiKEyLLGenFunc_RssiRange_t CalculateChRssi(phcaiKEyLLGenFunc_RssiChannel_t Chan, uint16_t *pu16_Adc)
{
    phcaiKEyLLGenFunc_RssiRange_t Range_CH;

    // step7:measure RSSI
    Range_CH	=	phcaiKEyLLGenFunc_RSSI_SelectRange(Chan,RSSI_RANGE_0dB,TRUE);
    *pu16_Adc	=	phcaiKEyLLGenFunc_RSSI_MeasChannel(4,10);     //4times,interval 10us
    return (Range_CH);
}