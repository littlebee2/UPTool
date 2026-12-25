void Test1(uint8_t number)
{
    P1ALTF.val = 0;
    P1ALTF.bits.P17AF = 1;
    P2ALTF.val = 0;

    uint8_t LEDSta = P1OUT.bits.P17O;

    if (LEDSta == 0) {
        P1OUT.bits.P17O = 1;
    }

    for (uint8_t i = 0; i < number; i++)
    {
        P1OUT.bits.P17O = 1;
        phcaiKEyLLGenFunc_timer0_delay_us(10);
        P1OUT.bits.P17O = 0;
        phcaiKEyLLGenFunc_timer0_delay_us(10);
    }

    if (LEDSta == 0) {
        P1OUT.bits.P17O = 1;
        phcaiKEyLLGenFunc_timer0_delay_us(10);
    }
    P1OUT.bits.P17O = LEDSta;
}


void Test2(uint8_t *dat,uint8_t len)
{
    P1ALTF.val = 0;
    P1ALTF.bits.P17AF = 1;
    P2ALTF.val = 0;
    uint8_t LEDSta = P1OUT.bits.P17O;
     phcaiKEyLLGenFunc_timer0_delay_us(10);
    if (LEDSta == 0) {
        P1OUT.bits.P17O = 1;
        phcaiKEyLLGenFunc_timer0_delay_us(10);
    }
	for(uint8_t index = 0; index < len; index++)
	{
	    for (uint8_t i = 0; i < 8; i++)
	    {   
	        P1OUT.bits.P17O = 0;
	        if (dat[index] >> (7 - i) & 0x01){
	            phcaiKEyLLGenFunc_timer0_delay_us(30);
	        }else{
	            phcaiKEyLLGenFunc_timer0_delay_us(10);
	        }
	        P1OUT.bits.P17O = 1;
	        phcaiKEyLLGenFunc_timer0_delay_us(10);
	    }
	}
    if (LEDSta == 0) {
        P1OUT.bits.P17O = 1;
    }
    P1OUT.bits.P17O = LEDSta;
}