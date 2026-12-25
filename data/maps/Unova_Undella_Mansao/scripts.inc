Unova_Undella_Mansao_MapScripts::
	.byte 0

Unova_Undella_Mansao_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_UNOVA_GIFT_UNDELLA_MANSAO, Unova_Undella_Mansao_EventScript_Resident_Done
	msgbox Unova_Undella_Mansao_EventScript_Resident_Text, MSGBOX_DEFAULT
	giveitem ITEM_MAX_REVIVE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_UNOVA_GIFT_UNDELLA_MANSAO
Unova_Undella_Mansao_EventScript_Resident_Done::
	msgbox Unova_Undella_Mansao_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Unova_Undella_Mansao_EventScript_Resident_Text::
	.string "Cortesia da casa! Hóspede bom é\n"
	.string "hóspede de pé.$"

Unova_Undella_Mansao_EventScript_Resident_After::
	.string "O café da manhã é até as onze.$"

