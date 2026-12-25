Hisui_Templo_E1_MapScripts::
	.byte 0

Hisui_Templo_E1_EventScript_Master_Wait::
	msgbox Hisui_Templo_E1_EventScript_Master_WaitText, MSGBOX_DEFAULT
	release
	end

Hisui_Templo_E1_EventScript_Master_WaitText::
	.string "O portão do templo não abre. O céu ainda\n"
	.string "está rasgado! Os líderes dos clãs\l"
	.string "esperam por você na trilha do CORONET.$"

Hisui_Templo_E1_EventScript_Master::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 8, Regions_EventScript_NeedBadges
	goto_if_unset FLAG_HISUI_TALE_FENDACEU, Hisui_Templo_E1_EventScript_Master_Wait
	msgbox Hisui_Templo_E1_EventScript_Master_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_HISUI_LEAGUE_ADAMAN
	trainerbattle_no_intro TRAINER_HISUI_LEAGUE_ADAMAN, Hisui_Templo_E1_EventScript_Master_Lose
	setflag FLAG_HISUI_BEAT_E1
	msgbox Hisui_Templo_E1_EventScript_Master_After, MSGBOX_DEFAULT
	closemessage
	warp MAP_HISUI_TEMPLO_E2, 6, 20
	waitstate
	release
	end

Hisui_Templo_E1_EventScript_Master_Intro::
	.string "ADAMAN: Eu sou o ADAMAN, do CLÃ\n"
	.string "DIAMANTE. Para nós, o deus é o TEMPO.\p"
	.string "Você veio de muito longe nele. Cinco\n"
	.string "segundos para se preparar. Quatro.\l"
	.string "Três...$"

Hisui_Templo_E1_EventScript_Master_Lose::
	.string "ADAMAN: O tempo parou para olhar.$"

Hisui_Templo_E1_EventScript_Master_After::
	.string "ADAMAN: A IRIDA está aí na frente. Diga\n"
	.string "que eu... não. Eu mesmo digo.$"

