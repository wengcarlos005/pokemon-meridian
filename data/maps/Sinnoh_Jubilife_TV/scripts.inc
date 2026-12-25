Sinnoh_Jubilife_TV_MapScripts::
	.byte 0

Sinnoh_Jubilife_TV_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_SINNOH_GIFT_JUBILIFE_TV, Sinnoh_Jubilife_TV_EventScript_Resident_Done
	msgbox Sinnoh_Jubilife_TV_EventScript_Resident_Text, MSGBOX_DEFAULT
	giveitem ITEM_EXP_SHARE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_SINNOH_GIFT_JUBILIFE_TV
Sinnoh_Jubilife_TV_EventScript_Resident_Done::
	msgbox Sinnoh_Jubilife_TV_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Sinnoh_Jubilife_TV_EventScript_Resident_Text::
	.string "Sorria! Você é o visitante número mil da\n"
	.string "TV!\p"
	.string "Este é o seu prêmio.$"

Sinnoh_Jubilife_TV_EventScript_Resident_After::
	.string "O número mil e um vai ficar com inveja.$"

