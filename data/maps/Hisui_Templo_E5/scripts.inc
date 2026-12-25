Hisui_Templo_E5_MapScripts::
	.byte 0

Hisui_Templo_E5_EventScript_Master::
	lock
	faceplayer
	msgbox Hisui_Templo_E5_EventScript_Master_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_HISUI_LEAGUE_VOLO
	trainerbattle_no_intro TRAINER_HISUI_LEAGUE_VOLO, Hisui_Templo_E5_EventScript_Master_Lose
	setflag FLAG_HISUI_BEAT_E5
	msgbox Hisui_Templo_E5_EventScript_Master_After, MSGBOX_DEFAULT
	goto Hisui_EventScript_HallOfFame

Hisui_Templo_E5_EventScript_Master_Intro::
	.string "VOLO: Surpresa! Um mercador, no topo do\n"
	.string "mundo!\p"
	.string "Fui eu que chamei o raio. Quero\n"
	.string "encontrar ARCEUS e pedir um mundo novo,\l"
	.string "sem dor. Dez regiões você cruzou, e o\l"
	.string "céu ainda rachou.\p"
	.string "Por que ELE escolheria VOCÊ, e não a\n"
	.string "mim? POR QUÊ?!$"

Hisui_Templo_E5_EventScript_Master_Lose::
	.string "VOLO: Dez regiões... e nenhuma delas\n"
	.string "você quis trocar.$"

Hisui_Templo_E5_EventScript_Master_After::
	.string "VOLO: ...Entendi. Eu queria outro mundo.\n"
	.string "Você quis conhecer este.\p"
	.string "O céu está fechando. Vá. Ele quer ver\n"
	.string "você.$"

