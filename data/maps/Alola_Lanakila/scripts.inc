Alola_Lanakila_MapScripts::
	.byte 0

Alola_Lanakila_EventScript_Sign1::
	msgbox Alola_Lanakila_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Alola_Lanakila_EventScript_Sign1_Text::
	.string "MONTE LANAKILA\p"
	.string "O único lugar de ALOLA que precisa de\n"
	.string "casaco.$"

Alola_Lanakila_EventScript_Sign2::
	msgbox Alola_Lanakila_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Alola_Lanakila_EventScript_Sign2_Text::
	.string "GRANDE PROVA\p"
	.string "KAHUNA: NANU\p"
	.string "Policial, gato e preguiça!$"

Alola_Lanakila_EventScript_GateN::
	msgbox Alola_Lanakila_EventScript_GateN_Text, MSGBOX_NPC
	end

Alola_Lanakila_EventScript_GateN_Text::
	.string "Neblina fechada adiante.\p"
	.string "Quem tem 8 INSÍGNIAs sabe o que faz. Os\n"
	.string "outros esperam.$"

Alola_Lanakila_EventScript_Npc1::
	msgbox Alola_Lanakila_EventScript_Npc1_Text, MSGBOX_NPC
	end

Alola_Lanakila_EventScript_Npc1_Text::
	.string "Neve em ALOLA! Trouxe sandálias e me\n"
	.string "arrependi.$"

Alola_Lanakila_EventScript_Npc2::
	msgbox Alola_Lanakila_EventScript_Npc2_Text, MSGBOX_NPC
	end

Alola_Lanakila_EventScript_Npc2_Text::
	.string "O chefe NANU? Subiu para tirar uma\n"
	.string "soneca. No pico.$"

Alola_Lanakila_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_VULPIX_ALOLA, CRY_MODE_NORMAL
	msgbox Alola_Lanakila_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Alola_Lanakila_EventScript_Pet1_Text::
	.string "Vuuu! (Sopra neve no seu nariz.)$"

