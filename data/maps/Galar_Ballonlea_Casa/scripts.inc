Galar_Ballonlea_Casa_MapScripts::
	.byte 0

Galar_Ballonlea_Casa_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_GALAR_GIFT_BALLONLEA_CASA, Galar_Ballonlea_Casa_EventScript_Resident_Done
	msgbox Galar_Ballonlea_Casa_EventScript_Resident_Text, MSGBOX_DEFAULT
	giveitem ITEM_BERRY_SWEET
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_GALAR_GIFT_BALLONLEA_CASA
Galar_Ballonlea_Casa_EventScript_Resident_Done::
	msgbox Galar_Ballonlea_Casa_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Galar_Ballonlea_Casa_EventScript_Resident_Text::
	.string "Fiz doce demais para o meu MILCERY.\n"
	.string "Leve um e gire, gire, gire!$"

Galar_Ballonlea_Casa_EventScript_Resident_After::
	.string "Se girar tonto, sente um pouquinho.$"

