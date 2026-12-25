Alola_Po_Casa_MapScripts::
	.byte 0

Alola_Po_Casa_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_ALOLA_GIFT_PO_CASA, Alola_Po_Casa_EventScript_Resident_Done
	msgbox Alola_Po_Casa_EventScript_Resident_Text, MSGBOX_DEFAULT
	giveitem ITEM_BUGINIUM_Z
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_ALOLA_GIFT_PO_CASA
Alola_Po_Casa_EventScript_Resident_Done::
	msgbox Alola_Po_Casa_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Alola_Po_Casa_EventScript_Resident_Text::
	.string "Yo! O chefão GUZMA jogou isto na\n"
	.string "parede. Ficou presa no gesso, yo.\p"
	.string "Pega aí antes que ele volte, yo!$"

Alola_Po_Casa_EventScript_Resident_After::
	.string "Eu só tô aqui por causa da comida, yo.$"

