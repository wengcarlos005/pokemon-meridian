Galar_Stow_Feira_MapScripts::
	.byte 0

Galar_Stow_Feira_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_GALAR_GIFT_STOW_FEIRA, Galar_Stow_Feira_EventScript_Resident_Done
	msgbox Galar_Stow_Feira_EventScript_Resident_Text, MSGBOX_DEFAULT
	giveitem ITEM_GALARICA_CUFF
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_GALAR_GIFT_STOW_FEIRA
Galar_Stow_Feira_EventScript_Resident_Done::
	msgbox Galar_Stow_Feira_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Galar_Stow_Feira_EventScript_Resident_Text::
	.string "Compro, vendo, troco! Esta pulseira é de\n"
	.string "galhos de GALAR.\p"
	.string "Um SLOWPOKE me perseguiu por ela.$"

Galar_Stow_Feira_EventScript_Resident_After::
	.string "Amanhã a feira tem coisa nova. E velha.$"

