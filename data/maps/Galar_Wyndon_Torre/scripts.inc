Galar_Wyndon_Torre_MapScripts::
	.byte 0

Galar_Wyndon_Torre_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_GALAR_GIFT_WYNDON_TORRE, Galar_Wyndon_Torre_EventScript_Resident_Done
	msgbox Galar_Wyndon_Torre_EventScript_Resident_Text, MSGBOX_DEFAULT
	giveitem ITEM_BIG_NUGGET
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_GALAR_GIFT_WYNDON_TORRE
Galar_Wyndon_Torre_EventScript_Resident_Done::
	msgbox Galar_Wyndon_Torre_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Galar_Wyndon_Torre_EventScript_Resident_Text::
	.string "O escritório do presidente ficou vazio.\n"
	.string "Levaram tudo, menos o peso de papel!$"

Galar_Wyndon_Torre_EventScript_Resident_After::
	.string "Que peso de papel, hein?$"

