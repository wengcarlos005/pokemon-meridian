Hisui_Lago_Casa_MapScripts::
	.byte 0

Hisui_Lago_Casa_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_HISUI_GIFT_LAGO_CASA, Hisui_Lago_Casa_EventScript_Resident_Done
	msgbox Hisui_Lago_Casa_EventScript_Resident_Text, MSGBOX_DEFAULT
	giveitem ITEM_SWAMPERTITE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_HISUI_GIFT_LAGO_CASA
Hisui_Lago_Casa_EventScript_Resident_Done::
	msgbox Hisui_Lago_Casa_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Hisui_Lago_Casa_EventScript_Resident_Text::
	.string "O lago baixou e isto apareceu na lama.\n"
	.string "Não é daqui. Nem deste tempo.$"

Hisui_Lago_Casa_EventScript_Resident_After::
	.string "Você também não é, certo?$"

