Hisui_Templo_E3_MapScripts::
	.byte 0

Hisui_Templo_E3_EventScript_Master::
	lock
	faceplayer
	msgbox Hisui_Templo_E3_EventScript_Master_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_HISUI_LEAGUE_BENI
	trainerbattle_no_intro TRAINER_HISUI_LEAGUE_BENI, Hisui_Templo_E3_EventScript_Master_Lose
	setflag FLAG_HISUI_BEAT_E3
	msgbox Hisui_Templo_E3_EventScript_Master_After, MSGBOX_DEFAULT
	closemessage
	warp MAP_HISUI_TEMPLO_E4, 6, 13
	waitstate
	release
	end

Hisui_Templo_E3_EventScript_Master_Intro::
	.string "BENI: Faço bolinhos de batata. E outras\n"
	.string "coisas, no escuro.\p"
	.string "O comandante confia em você. Eu\n"
	.string "confiro.$"

Hisui_Templo_E3_EventScript_Master_Lose::
	.string "BENI: Nem vi a sombra.$"

Hisui_Templo_E3_EventScript_Master_After::
	.string "BENI: Sobrou bolinho. Leve um para a\n"
	.string "subida.$"

