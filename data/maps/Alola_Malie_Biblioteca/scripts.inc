Alola_Malie_Biblioteca_MapScripts::
	.byte 0

Alola_Malie_Biblioteca_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_ALOLA_GIFT_MALIE_BIBLIOTECA, Alola_Malie_Biblioteca_EventScript_Resident_Done
	msgbox Alola_Malie_Biblioteca_EventScript_Resident_Text, MSGBOX_DEFAULT
	giveitem ITEM_LUNALIUM_Z
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_ALOLA_GIFT_MALIE_BIBLIOTECA
Alola_Malie_Biblioteca_EventScript_Resident_Done::
	msgbox Alola_Malie_Biblioteca_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Alola_Malie_Biblioteca_EventScript_Resident_Text::
	.string "Eu sou a ACEROLA! Descendente de reis e\n"
	.string "babá de fantasmas!\p"
	.string "Este cristal pertence à noite. Você vai\n"
	.string "precisar.$"

Alola_Malie_Biblioteca_EventScript_Resident_After::
	.string "Os fantasmas gostaram de você. Isso é\n"
	.string "bom, eu acho.$"

