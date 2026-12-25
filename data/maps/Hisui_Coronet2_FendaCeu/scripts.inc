Hisui_Coronet2_FendaCeu_MapScripts::
	.byte 0

Hisui_Coronet2_FendaCeu_EventScript_Boss::
	lock
	faceplayer
	msgbox Hisui_Coronet2_FendaCeu_EventScript_Boss_Text, MSGBOX_DEFAULT
	goto_if_defeated TRAINER_HISUI_TALE_FENDA_CEU, Hisui_Coronet2_FendaCeu_EventScript_Boss_F1
	msgbox Hisui_Coronet2_FendaCeu_EventScript_Boss_F1_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_HISUI_TALE_FENDA_CEU, Hisui_Coronet2_FendaCeu_EventScript_Boss_F1_Lose
Hisui_Coronet2_FendaCeu_EventScript_Boss_F1::
	goto_if_defeated TRAINER_HISUI_TALE_FENDA_CEU_2, Hisui_Coronet2_FendaCeu_EventScript_Boss_F2
	msgbox Hisui_Coronet2_FendaCeu_EventScript_Boss_F2_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_HISUI_TALE_FENDA_CEU_2, Hisui_Coronet2_FendaCeu_EventScript_Boss_F2_Lose
Hisui_Coronet2_FendaCeu_EventScript_Boss_F2::
	msgbox Hisui_Coronet2_FendaCeu_EventScript_Boss_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_HISUI_TALE_FENDACEU
	fadescreen FADE_FROM_BLACK
	release
	end

Hisui_Coronet2_FendaCeu_EventScript_Boss_Text::
	.string "A fenda ocupa o céu todo. Dois rugidos\n"
	.string "lá dentro: um faz o relógio parar, o\l"
	.string "outro faz a montanha encolher.$"

Hisui_Coronet2_FendaCeu_EventScript_Boss_F1_Intro::
	.string "ADAMAN: Mas antes, preciso saber se a\n"
	.string "sua mão não vai tremer lá em cima!$"

Hisui_Coronet2_FendaCeu_EventScript_Boss_F1_Lose::
	.string "ADAMAN: Pronto. Estamos aquecidos.$"

Hisui_Coronet2_FendaCeu_EventScript_Boss_F2_Intro::
	.string "IRIDA: Agora eu. Com o coração inteiro!$"

Hisui_Coronet2_FendaCeu_EventScript_Boss_F2_Lose::
	.string "IRIDA: Eu confio em você.$"

Hisui_Coronet2_FendaCeu_EventScript_Boss_After::
	.string "A CORRENTE VERMELHA brilha e se parte,\n"
	.string "mas a sua mão não solta.\p"
	.string "A fenda se fecha devagar. O céu fica\n"
	.string "azul. AZUL!\p"
	.string "IRIDA: Eram dois. Sempre foram dois.\p"
	.string "ADAMAN: Então os nossos avós brigaram\n"
	.string "à toa. Vamos comer batata com mochi.\l"
	.string "Juntos.$"

Hisui_Coronet2_FendaCeu_EventScript_LegendDialga::
	lock
	faceplayer
	goto_if_unset FLAG_HISUI_TALE_FENDACEU, Hisui_Coronet2_FendaCeu_EventScript_LegendDialga_Asleep
	setwildbattle SPECIES_DIALGA, 55
	waitse
	playmoncry SPECIES_DIALGA, CRY_MODE_ENCOUNTER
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
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, Hisui_Coronet2_FendaCeu_EventScript_LegendDialga_Fainted
	setflag FLAG_HISUI_HIDE_DIALGA
	release
	end

Hisui_Coronet2_FendaCeu_EventScript_LegendDialga_Fainted::
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	clearflag FLAG_HISUI_HIDE_DIALGA
	fadescreen FADE_FROM_BLACK
	msgbox Regions_Text_LegendFled, MSGBOX_DEFAULT
	release
	end

Hisui_Coronet2_FendaCeu_EventScript_LegendDialga_Asleep::
	msgbox Hisui_Coronet2_FendaCeu_EventScript_LegendDialga_Text, MSGBOX_DEFAULT
	release
	end

Hisui_Coronet2_FendaCeu_EventScript_LegendDialga_Text::
	.string "O TEMPO tem quatro patas e um coração\n"
	.string "de diamante.$"

Hisui_Coronet2_FendaCeu_EventScript_LegendPalkia::
	lock
	faceplayer
	goto_if_unset FLAG_HISUI_TALE_FENDACEU, Hisui_Coronet2_FendaCeu_EventScript_LegendPalkia_Asleep
	setwildbattle SPECIES_PALKIA, 55
	waitse
	playmoncry SPECIES_PALKIA, CRY_MODE_ENCOUNTER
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
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, Hisui_Coronet2_FendaCeu_EventScript_LegendPalkia_Fainted
	setflag FLAG_HISUI_HIDE_PALKIA
	release
	end

Hisui_Coronet2_FendaCeu_EventScript_LegendPalkia_Fainted::
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	clearflag FLAG_HISUI_HIDE_PALKIA
	fadescreen FADE_FROM_BLACK
	msgbox Regions_Text_LegendFled, MSGBOX_DEFAULT
	release
	end

Hisui_Coronet2_FendaCeu_EventScript_LegendPalkia_Asleep::
	msgbox Hisui_Coronet2_FendaCeu_EventScript_LegendPalkia_Text, MSGBOX_DEFAULT
	release
	end

Hisui_Coronet2_FendaCeu_EventScript_LegendPalkia_Text::
	.string "O ESPAÇO tem asas curtas e ombros de\n"
	.string "pérola.$"

