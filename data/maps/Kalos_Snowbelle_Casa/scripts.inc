Kalos_Snowbelle_Casa_MapScripts::
	.byte 0

Kalos_Snowbelle_Casa_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_KALOS_GIFT_SNOWBELLE_CASA, Kalos_Snowbelle_Casa_EventScript_Resident_Done
	msgbox Kalos_Snowbelle_Casa_EventScript_Resident_Text, MSGBOX_DEFAULT
	giveitem ITEM_NEVERMELTICE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_KALOS_GIFT_SNOWBELLE_CASA
Kalos_Snowbelle_Casa_EventScript_Resident_Done::
	msgbox Kalos_Snowbelle_Casa_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Kalos_Snowbelle_Casa_EventScript_Resident_Text::
	.string "Está na família há cem anos e nunca\n"
	.string "pingou uma gota.$"

Kalos_Snowbelle_Casa_EventScript_Resident_After::
	.string "Na minha sopa ele não entra. Já tentei.$"

