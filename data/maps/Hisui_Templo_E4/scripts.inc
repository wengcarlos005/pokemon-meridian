Hisui_Templo_E4_MapScripts::
	.byte 0

Hisui_Templo_E4_EventScript_Master::
	lock
	faceplayer
	msgbox Hisui_Templo_E4_EventScript_Master_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_HISUI_LEAGUE_COGITA
	trainerbattle_no_intro TRAINER_HISUI_LEAGUE_COGITA, Hisui_Templo_E4_EventScript_Master_Lose
	setflag FLAG_HISUI_BEAT_E4
	msgbox Hisui_Templo_E4_EventScript_Master_After, MSGBOX_DEFAULT
	closemessage
	warp MAP_HISUI_TEMPLO_E5, 6, 11
	waitstate
	release
	end

Hisui_Templo_E4_EventScript_Master_Intro::
	.string "COGITA: Sou a última de um povo que já\n"
	.string "esqueceu o próprio nome.\p"
	.string "Esperei muito por esta visita. Não me\n"
	.string "faça ter esperado à toa.$"

Hisui_Templo_E4_EventScript_Master_Lose::
	.string "COGITA: Então eram vocês, afinal.$"

Hisui_Templo_E4_EventScript_Master_After::
	.string "COGITA: Atrás da porta está um homem\n"
	.string "que sorri demais. Cuidado.$"

