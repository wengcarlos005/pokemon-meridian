Hisui_Templo_E2_MapScripts::
	.byte 0

Hisui_Templo_E2_EventScript_Master::
	lock
	faceplayer
	msgbox Hisui_Templo_E2_EventScript_Master_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_HISUI_LEAGUE_IRIDA
	trainerbattle_no_intro TRAINER_HISUI_LEAGUE_IRIDA, Hisui_Templo_E2_EventScript_Master_Lose
	setflag FLAG_HISUI_BEAT_E2
	msgbox Hisui_Templo_E2_EventScript_Master_After, MSGBOX_DEFAULT
	closemessage
	warp MAP_HISUI_TEMPLO_E3, 7, 15
	waitstate
	release
	end

Hisui_Templo_E2_EventScript_Master_Intro::
	.string "IRIDA: IRIDA, do CLÃ PÉROLA. Para nós, o\n"
	.string "deus é o ESPAÇO.\p"
	.string "E num espaço tão grande, você veio\n"
	.string "parar bem aqui. Não é acaso!$"

Hisui_Templo_E2_EventScript_Master_Lose::
	.string "IRIDA: Tão perto... e tão longe!$"

Hisui_Templo_E2_EventScript_Master_After::
	.string "IRIDA: O ADAMAN lutou bem? ...Não conte\n"
	.string "que perguntei.$"

