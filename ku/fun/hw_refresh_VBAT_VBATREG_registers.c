void hw_refresh_VBAT_VBATREG_registers()
{
	uint8_t u8_save_bits; // sp + 0
	uint8_t u8data[10]; // 1 2 3 4 5 6 7 8 9 A
	if (BATSYS0.bits.BATPORFLAG == 1U)
	{
		hw_power_off();
	}
	BEGIN_CRITICAL_SECTION();
	phcaiKEyLLGenFunc_CS_SetBatPORFlag(TRUE);
	PRESWUP0.val = D_PRESWUP0;
	PRESWUP1.val = D_PRESWUP1;
	PRESWUP2.val = D_PRESWUP2;
	u8_save_bits = PRECON2.val & 0x02U;

	PRECON2.val = u8_save_bits | 0xC5;
	//上述为修改值，下述为原值
	//PRECON2.val = (uint8_t)(D_PRECON2 & 0xFDU) | 0xC0U | u8_save_bits;

	PRECON3.val = D_PRECON3;
	PRECON4.val = D_PRECON4;
	PRECON5.val = D_PRECON5;
	u8_save_bits = PRECON6.val & 0x1FU;
	PRECON6.val = u8_save_bits;
	//唤醒长度均为1
	PRECON7.val = D_PRECON7;//0x00
	PRECON8.val = D_PRECON8;//0x00
	PRECON9.val = D_PRECON9;//0x00
	PRECON10.val = D_PRECON10;
	PRECON11.val = D_PRECON11;
	PREPD.val = D_PREPD;
	PRET.val = D_PRET;
	PRE3T.val = D_PRE3T;
	phcaiKEyLLGenFunc_CS_ULPEE_ReadPage(u8data, 0x1C);
	u8data[4] = u8data[1];
	u8data[5] = u8data[2];
	u8data[6] = (((u8data[2] << 4) + ((u8data[3] >> 4) & 0xC)) + 0x3) << 4;
	WUP2W0.byte.lo = u8data[7];
	WUP2W0.byte.hi = u8data[6];
	WUP2W1.byte.lo = u8data[5];
	WUP2W1.byte.hi = u8data[4];
	PRECON2.val &= 0xBF;
	PRECON2.val &= 0x7F;
	PRESTAT.val = 0x7F;
	if ((BATSYS0.bits.BATRGLEN == 0U) || (BATSYS0.bits.BATRGLRST == 1U))hw_power_off();
	phcaiKEyLLGenFunc_CS_SetBatPORFlag(FALSE);
	END_CRITICAL_SECTION();
	return;
}