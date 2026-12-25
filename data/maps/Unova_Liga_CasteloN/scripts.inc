Unova_Liga_CasteloN_MapScripts::
	.byte 0

Unova_Liga_CasteloN_EventScript_Boss::
	lock
	faceplayer
	msgbox Unova_Liga_CasteloN_EventScript_Boss_Text, MSGBOX_DEFAULT
	goto_if_defeated TRAINER_UNOVA_TALE_CASTELO_N, Unova_Liga_CasteloN_EventScript_Boss_F1
	msgbox Unova_Liga_CasteloN_EventScript_Boss_F1_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_UNOVA_TALE_CASTELO_N, Unova_Liga_CasteloN_EventScript_Boss_F1_Lose
Unova_Liga_CasteloN_EventScript_Boss_F1::
	msgbox Unova_Liga_CasteloN_EventScript_Boss_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_UNOVA_TALE_CASTELON
	fadescreen FADE_FROM_BLACK
	release
	end

Unova_Liga_CasteloN_EventScript_Boss_Text::
	.string "N: Este é o salão onde eu cresci. Só com\n"
	.string "POKéMON. Todos feridos por gente.\p"
	.string "Eu achava que todo o mundo era assim.\p"
	.string "A sua pedra... ela ouviu o ZEKROM. Os\n"
	.string "meus sábios vão testar você.$"

Unova_Liga_CasteloN_EventScript_Boss_F1_Intro::
	.string "SÁBIO: Só um herói pode chegar ao rei.\n"
	.string "Prove que é um!$"

Unova_Liga_CasteloN_EventScript_Boss_F1_Lose::
	.string "SÁBIO: O rei... decida o rei.$"

Unova_Liga_CasteloN_EventScript_Boss_After::
	.string "A PEDRA CLARA sobe no ar, pega fogo e\n"
	.string "vira ASAS BRANCAS!\p"
	.string "N: O RESHIRAM... escolheu você. Então é\n"
	.string "verdade.\p"
	.string "Mostre a sua força a ele. Depois vença\n"
	.string "os QUATRO da LIGA. Eu espero você no\l"
	.string "trono.$"

Unova_Liga_CasteloN_EventScript_LegendReshiram::
	lock
	faceplayer
	goto_if_unset FLAG_UNOVA_TALE_CASTELON, Unova_Liga_CasteloN_EventScript_LegendReshiram_Asleep
	setwildbattle SPECIES_RESHIRAM, 53
	waitse
	playmoncry SPECIES_RESHIRAM, CRY_MODE_ENCOUNTER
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
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, Unova_Liga_CasteloN_EventScript_LegendReshiram_Fainted
	setflag FLAG_UNOVA_HIDE_RESHIRAM
	release
	end

Unova_Liga_CasteloN_EventScript_LegendReshiram_Fainted::
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	clearflag FLAG_UNOVA_HIDE_RESHIRAM
	fadescreen FADE_FROM_BLACK
	msgbox Regions_Text_LegendFled, MSGBOX_DEFAULT
	release
	end

Unova_Liga_CasteloN_EventScript_LegendReshiram_Asleep::
	msgbox Unova_Liga_CasteloN_EventScript_LegendReshiram_Text, MSGBOX_DEFAULT
	release
	end

Unova_Liga_CasteloN_EventScript_LegendReshiram_Text::
	.string "Um dragão branco de fogo. Ele quer\n"
	.string "saber se a sua VERDADE aguenta.$"

