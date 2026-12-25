Unova_Nacrene_Casa_MapScripts::
	.byte 0

Unova_Nacrene_Casa_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_UNOVA_GIFT_NACRENE_CASA, Unova_Nacrene_Casa_EventScript_Resident_Done
	msgbox Unova_Nacrene_Casa_EventScript_Resident_Text, MSGBOX_DEFAULT
	giveitem ITEM_PLUME_FOSSIL
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_UNOVA_GIFT_NACRENE_CASA
Unova_Nacrene_Casa_EventScript_Resident_Done::
	msgbox Unova_Nacrene_Casa_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Unova_Nacrene_Casa_EventScript_Resident_Text::
	.string "A LENORA disse que este fóssil tem\n"
	.string "penas. Um pássaro de pedra!\p"
	.string "Você vai voar com ele antes de mim.$"

Unova_Nacrene_Casa_EventScript_Resident_After::
	.string "Os primeiros pássaros não voavam. Eles\n"
	.string "pulavam com muita fé.$"

