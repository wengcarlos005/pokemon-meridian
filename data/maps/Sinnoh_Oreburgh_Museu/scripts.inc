Sinnoh_Oreburgh_Museu_MapScripts::
	.byte 0

Sinnoh_Oreburgh_Museu_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_SINNOH_GIFT_OREBURGH_MUSEU, Sinnoh_Oreburgh_Museu_EventScript_Resident_Done
	msgbox Sinnoh_Oreburgh_Museu_EventScript_Resident_Text, MSGBOX_DEFAULT
	giveitem ITEM_SKULL_FOSSIL
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_SINNOH_GIFT_OREBURGH_MUSEU
Sinnoh_Oreburgh_Museu_EventScript_Resident_Done::
	msgbox Sinnoh_Oreburgh_Museu_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Sinnoh_Oreburgh_Museu_EventScript_Resident_Text::
	.string "Achamos este fóssil na mina, mas ele\n"
	.string "pertence a quem viaja.$"

Sinnoh_Oreburgh_Museu_EventScript_Resident_After::
	.string "Um fóssil é um POKéMON muito paciente.$"

