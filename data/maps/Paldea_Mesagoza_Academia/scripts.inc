Paldea_Mesagoza_Academia_MapScripts::
	.byte 0

Paldea_Mesagoza_Academia_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_PALDEA_GIFT_MESAGOZA_ACADEMIA, Paldea_Mesagoza_Academia_EventScript_Resident_Done
	msgbox Paldea_Mesagoza_Academia_EventScript_Resident_Text, MSGBOX_DEFAULT
	giveitem ITEM_EXPERT_BELT
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_PALDEA_GIFT_MESAGOZA_ACADEMIA
Paldea_Mesagoza_Academia_EventScript_Resident_Done::
	msgbox Paldea_Mesagoza_Academia_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Paldea_Mesagoza_Academia_EventScript_Resident_Text::
	.string "Eu sou o CLAVELL, diretor. E de noite\n"
	.string "sou... ninguém! Esqueça.\p"
	.string "Tome, por mérito acadêmico.$"

Paldea_Mesagoza_Academia_EventScript_Resident_After::
	.string "Esse penteado? Coisa de um amigo meu.$"

