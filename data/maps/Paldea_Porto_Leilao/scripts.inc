Paldea_Porto_Leilao_MapScripts::
	.byte 0

Paldea_Porto_Leilao_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_PALDEA_GIFT_PORTO_LEILAO, Paldea_Porto_Leilao_EventScript_Resident_Done
	msgbox Paldea_Porto_Leilao_EventScript_Resident_Text, MSGBOX_DEFAULT
	giveitem ITEM_WATERIUM_Z
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_PALDEA_GIFT_PORTO_LEILAO
Paldea_Porto_Leilao_EventScript_Resident_Done::
	msgbox Paldea_Porto_Leilao_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Paldea_Porto_Leilao_EventScript_Resident_Text::
	.string "Sobrou do leilão. Lance mínimo: um\n"
	.string "sorriso. Vendido!$"

Paldea_Porto_Leilao_EventScript_Resident_After::
	.string "Amanhã tem barco de HOENN.$"

