Hisui_Templo_E1_MapScripts::
	.byte 0

Hisui_Templo_E1_EventScript_Master::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 8, Regions_EventScript_NeedBadges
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

