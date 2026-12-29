@ Weak so each compiled definition overrides its own reference address.
@ Mark Thumb functions explicitly to avoid ARM interworking veneers.
.weak D_0202F19C
.set D_0202F19C, 0x0202F19C
.weak D_0202F1AF
.set D_0202F1AF, 0x0202F1AF
.weak D_0202F1C0
.set D_0202F1C0, 0x0202F1C0
.weak D_0202F310
.set D_0202F310, 0x0202F310
.weak D_0202FCD0
.set D_0202FCD0, 0x0202FCD0
.weak D_0202FCE3
.set D_0202FCE3, 0x0202FCE3
.weak D_0202FCF4
.set D_0202FCF4, 0x0202FCF4
.weak D_0202FE44
.set D_0202FE44, 0x0202FE44
.weak D_02030098
.set D_02030098, 0x02030098
.weak D_020300AB
.set D_020300AB, 0x020300AB
.weak D_020300BC
.set D_020300BC, 0x020300BC
.weak D_0203024C
.set D_0203024C, 0x0203024C
.weak D_02030D80
.set D_02030D80, 0x02030D80
.weak D_030014F0
.set D_030014F0, 0x030014F0
.weak D_030058A0
.set D_030058A0, 0x030058A0
.weak D_030059D0
.set D_030059D0, 0x030059D0
.weak G4SE01__call_via_r0
.thumb_set G4SE01__call_via_r0, 0x0202F098
.weak G4SE01_clientEntry
.thumb_set G4SE01_clientEntry, 0x02025A0C
.weak G4SE01_copy4D10To1540
.thumb_set G4SE01_copy4D10To1540, 0x02026D70
.weak G4SE01_copyThreeHalfwords
.thumb_set G4SE01_copyThreeHalfwords, 0x0202812C
.weak G4SE01_initJoyBus
.thumb_set G4SE01_initJoyBus, 0x02025DB0
.weak G4SE01_joyReceive
.thumb_set G4SE01_joyReceive, 0x02025A8C
.weak G4SE01_joyReset
.thumb_set G4SE01_joyReset, 0x02025CCC
.weak G4SE01_joySendComplete
.thumb_set G4SE01_joySendComplete, 0x02025C20
.weak G4SE01_serialIrq
.thumb_set G4SE01_serialIrq, 0x02025CFC
.weak G4SE01_sub_02025A1C
.thumb_set G4SE01_sub_02025A1C, 0x02025A1C
.weak G4SE01_sub_02025F0C
.thumb_set G4SE01_sub_02025F0C, 0x02025F0C
.weak G4SE01_sub_02025F34
.thumb_set G4SE01_sub_02025F34, 0x02025F34
.weak G4SE01_sub_020265A4
.thumb_set G4SE01_sub_020265A4, 0x020265A4
.weak G4SE01_sub_02026890
.thumb_set G4SE01_sub_02026890, 0x02026890
.weak G4SE01_sub_02027484
.thumb_set G4SE01_sub_02027484, 0x02027484
.weak G4SE01_sub_020274D8
.thumb_set G4SE01_sub_020274D8, 0x020274D8
.weak G4SE01_sub_02027624
.thumb_set G4SE01_sub_02027624, 0x02027624
.weak G4SE01_sub_02028140
.thumb_set G4SE01_sub_02028140, 0x02028140
.weak G4SE01_sub_0202CED4
.thumb_set G4SE01_sub_0202CED4, 0x0202CED4
.weak G4SE01_sub_0202CF24
.thumb_set G4SE01_sub_0202CF24, 0x0202CF24
.weak G4SE01_sub_0202D07C
.thumb_set G4SE01_sub_0202D07C, 0x0202D07C
.weak G4SE01_sub_0202F068
.thumb_set G4SE01_sub_0202F068, 0x0202F068
.weak G4SE01_sub_0202F070
.thumb_set G4SE01_sub_0202F070, 0x0202F070
.weak G4SE01_sub_0202F078
.thumb_set G4SE01_sub_0202F078, 0x0202F078
.weak G4SE01_updateKeys
.thumb_set G4SE01_updateKeys, 0x02026D40
.weak G4SJ01__call_via_r0
.thumb_set G4SJ01__call_via_r0, 0x0202F418
.weak G4SJ01_sub_020265A0
.thumb_set G4SJ01_sub_020265A0, 0x020265A0
.weak G4SJ01_sub_0202688C
.thumb_set G4SJ01_sub_0202688C, 0x0202688C
.weak G4SJ01_sub_02027480
.thumb_set G4SJ01_sub_02027480, 0x02027480
.weak G4SJ01_sub_0202D254
.thumb_set G4SJ01_sub_0202D254, 0x0202D254
.weak G4SJ01_sub_0202D2A4
.thumb_set G4SJ01_sub_0202D2A4, 0x0202D2A4
.weak G4SJ01_sub_0202D3FC
.thumb_set G4SJ01_sub_0202D3FC, 0x0202D3FC
.weak G4SJ01_sub_0202F3E8
.thumb_set G4SJ01_sub_0202F3E8, 0x0202F3E8
.weak G4SJ01_sub_0202F3F8
.thumb_set G4SJ01_sub_0202F3F8, 0x0202F3F8
.weak G4SP01__call_via_r0
.thumb_set G4SP01__call_via_r0, 0x0202E2F8
.weak G4SP01_joyReceive
.thumb_set G4SP01_joyReceive, 0x02024A8C
.weak G4SP01_joyReset
.thumb_set G4SP01_joyReset, 0x02024CCC
.weak G4SP01_joySendComplete
.thumb_set G4SP01_joySendComplete, 0x02024C20
.weak G4SP01_sub_020257FC
.thumb_set G4SP01_sub_020257FC, 0x020257FC
.weak G4SP01_sub_02025AF0
.thumb_set G4SP01_sub_02025AF0, 0x02025AF0
.weak G4SP01_sub_020266E4
.thumb_set G4SP01_sub_020266E4, 0x020266E4
.weak G4SP01_sub_0202C134
.thumb_set G4SP01_sub_0202C134, 0x0202C134
.weak G4SP01_sub_0202C184
.thumb_set G4SP01_sub_0202C184, 0x0202C184
.weak G4SP01_sub_0202C2DC
.thumb_set G4SP01_sub_0202C2DC, 0x0202C2DC
.weak G4SP01_sub_0202E2C8
.thumb_set G4SP01_sub_0202E2C8, 0x0202E2C8
.weak G4SP01_sub_0202E2D8
.thumb_set G4SP01_sub_0202E2D8, 0x0202E2D8
.weak G4SP01_sub_0202E5D4
.thumb_set G4SP01_sub_0202E5D4, 0x0202E5D4
