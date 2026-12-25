Alola_Lanakila_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Alola_Lanakila_OnTransition
	.byte 0

Alola_Lanakila_OnTransition::
	call Alola_Lanakila_ShowMagearna
	end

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
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_ge VAR_RESULT, 8, Alola_Lanakila_EventScript_GateN_Open
	msgbox Alola_Lanakila_EventScript_GateN_Text, MSGBOX_DEFAULT
	release
	end

Alola_Lanakila_EventScript_GateN_Open::
	setflag FLAG_ALOLA_GATE_ROTA15
	goto Regions_EventScript_GateOpens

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

Alola_Lanakila_ShowMagearna::
	goto_if_set FLAG_ALOLA_TALE_MAGEARNA, Alola_Lanakila_HideMagearna
	goto_if_unset FLAG_SYS_GAME_CLEAR, Alola_Lanakila_HideMagearna
	clearflag FLAG_TEMP_14
	return

Alola_Lanakila_HideMagearna::
	setflag FLAG_TEMP_14
	return

Alola_Lanakila_EventScript_TaleMagearna::
	lock
	faceplayer
	msgbox Alola_Lanakila_EventScript_TaleMagearna_Text, MSGBOX_DEFAULT
	givemon SPECIES_MAGEARNA, 679
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Regions_EventScript_NoRoom
	playfanfare MUS_OBTAIN_ITEM
	message Alola_Lanakila_EventScript_TaleMagearna_Got0
	waitmessage
	waitfanfare
	msgbox Alola_Lanakila_EventScript_TaleMagearna_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_ALOLA_TALE_MAGEARNA
	fadescreen FADE_FROM_BLACK
	release
	end

Alola_Lanakila_EventScript_TaleMagearna_Text::
	.string "O meu tataravô construiu uma máquina\n"
	.string "com coração para uma princesa triste,\l"
	.string "há quinhentos anos.\p"
	.string "Ela dormiu na minha garagem todo esse\n"
	.string "tempo. Ontem... abriu os olhos e apontou\l"
	.string "para o seu retrato no jornal!$"

Alola_Lanakila_EventScript_TaleMagearna_After::
	.string "O nome dela é MAGEARNA. Ela sente o que\n"
	.string "você sente. Então fique feliz, tá?$"

Alola_Lanakila_EventScript_TaleMagearna_Got0::
	.string "{PLAYER} recebeu MAGEARNA!$"

