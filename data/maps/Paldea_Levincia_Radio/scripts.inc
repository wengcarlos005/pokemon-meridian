Paldea_Levincia_Radio_MapScripts::
	.byte 0

Paldea_Levincia_Radio_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_PALDEA_GIFT_LEVINCIA_RADIO, Paldea_Levincia_Radio_EventScript_Resident_Done
	msgbox Paldea_Levincia_Radio_EventScript_Resident_Text, MSGBOX_DEFAULT
	giveitem ITEM_AMPHAROSITE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_PALDEA_GIFT_LEVINCIA_RADIO
Paldea_Levincia_Radio_EventScript_Resident_Done::
	msgbox Paldea_Levincia_Radio_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Paldea_Levincia_Radio_EventScript_Resident_Text::
	.string "A antena da rádio pegava um sinal\n"
	.string "estranho. Era esta pedra, cantando.$"

Paldea_Levincia_Radio_EventScript_Resident_After::
	.string "Agora só pega propaganda.$"

