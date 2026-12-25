Unova_Castelia_Liberdade_MapScripts::
	.byte 0

Unova_Castelia_Liberdade_EventScript_G1::
	trainerbattle_single TRAINER_UNOVA_LIBERDADE_G1, Unova_Castelia_Liberdade_EventScript_G1_Intro, Unova_Castelia_Liberdade_EventScript_G1_Lose
	msgbox Unova_Castelia_Liberdade_EventScript_G1_After, MSGBOX_AUTOCLOSE
	end

Unova_Castelia_Liberdade_EventScript_G1_Intro::
	.string "PLASMA: A ilha está fechada para\n"
	.string "libertação!$"

Unova_Castelia_Liberdade_EventScript_G1_Lose::
	.string "PLASMA: Fechou para mim.$"

Unova_Castelia_Liberdade_EventScript_G1_After::
	.string "PLASMA: Ele fica lá embaixo, sozinho, há\n"
	.string "duzentos anos.$"

Unova_Castelia_Liberdade_EventScript_G2::
	trainerbattle_single TRAINER_UNOVA_LIBERDADE_G2, Unova_Castelia_Liberdade_EventScript_G2_Intro, Unova_Castelia_Liberdade_EventScript_G2_Lose
	msgbox Unova_Castelia_Liberdade_EventScript_G2_After, MSGBOX_AUTOCLOSE
	end

Unova_Castelia_Liberdade_EventScript_G2_Intro::
	.string "PLASMA: O POKéMON da vitória é nosso!$"

Unova_Castelia_Liberdade_EventScript_G2_Lose::
	.string "PLASMA: Então por que eu perdi?$"

Unova_Castelia_Liberdade_EventScript_G2_After::
	.string "PLASMA: Ele nem olhou para a gente...$"

Unova_Castelia_Liberdade_EventScript_Boss::
	lock
	faceplayer
	msgbox Unova_Castelia_Liberdade_EventScript_Boss_Text, MSGBOX_DEFAULT
	goto_if_defeated TRAINER_UNOVA_TALE_LIBERDADE, Unova_Castelia_Liberdade_EventScript_Boss_F1
	trainerbattle_no_intro TRAINER_UNOVA_TALE_LIBERDADE, Unova_Castelia_Liberdade_EventScript_Boss_F1_Lose
Unova_Castelia_Liberdade_EventScript_Boss_F1::
	msgbox Unova_Castelia_Liberdade_EventScript_Boss_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	removeobject 1
	removeobject 2
	setflag FLAG_UNOVA_TALE_LIBERDADE
	fadescreen FADE_FROM_BLACK
	release
	end

Unova_Castelia_Liberdade_EventScript_Boss_Text::
	.string "PLASMA: Este elevador desce até o\n"
	.string "VICTINI. Um milionário o trancou aqui\l"
	.string "para que ninguém abusasse dele.\p"
	.string "Nós vamos abusar com educação.$"

Unova_Castelia_Liberdade_EventScript_Boss_F1_Lose::
	.string "PLASMA: A vitória escolheu outro lado.$"

Unova_Castelia_Liberdade_EventScript_Boss_After::
	.string "O elevador se abre. Lá dentro, dois\n"
	.string "olhos azuis espiam o sol pela primeira\l"
	.string "vez em duzentos anos.$"

Unova_Castelia_Liberdade_EventScript_LegendVictini::
	lock
	faceplayer
	goto_if_unset FLAG_UNOVA_TALE_LIBERDADE, Unova_Castelia_Liberdade_EventScript_LegendVictini_Asleep
	setwildbattle SPECIES_VICTINI, 31
	waitse
	playmoncry SPECIES_VICTINI, CRY_MODE_ENCOUNTER
	message Text_Gyaoo
	waitmessage
	waitmoncry
	delay 10
	playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
	waitbuttonpress
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, Regions_EventScript_Release
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, Regions_EventScript_Release
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, Unova_Castelia_Liberdade_EventScript_LegendVictini_Fainted
	setflag FLAG_UNOVA_HIDE_VICTINI
	release
	end

Unova_Castelia_Liberdade_EventScript_LegendVictini_Fainted::
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	clearflag FLAG_UNOVA_HIDE_VICTINI
	fadescreen FADE_FROM_BLACK
	msgbox Regions_Text_LegendFled, MSGBOX_DEFAULT
	release
	end

Unova_Castelia_Liberdade_EventScript_LegendVictini_Asleep::
	msgbox Unova_Castelia_Liberdade_EventScript_LegendVictini_Text, MSGBOX_DEFAULT
	release
	end

Unova_Castelia_Liberdade_EventScript_LegendVictini_Text::
	.string "Alguém pequeno se esconde atrás do\n"
	.string "elevador.$"

