SeafloorCavern_Room1_MapScripts::
	.byte 0

SeafloorCavern_Room1_EventScript_Grunt1::
	trainerbattle_single TRAINER_GRUNT_SEAFLOOR_CAVERN_1, SeafloorCavern_Room1_Text_Grunt1Intro, SeafloorCavern_Room1_Text_Grunt1Defeat
	msgbox SeafloorCavern_Room1_Text_Grunt1PostBattle, MSGBOX_AUTOCLOSE
	end

SeafloorCavern_Room1_EventScript_Grunt2::
	trainerbattle_single TRAINER_GRUNT_SEAFLOOR_CAVERN_2, SeafloorCavern_Room1_Text_Grunt2Intro, SeafloorCavern_Room1_Text_Grunt2Defeat
	msgbox SeafloorCavern_Room1_Text_Grunt2PostBattle, MSGBOX_AUTOCLOSE
	end

SeafloorCavern_Room1_Text_Grunt1Intro:
	.string "Não precisamos de criança aqui! Vá logo\n"
	.string "para casa!$"

SeafloorCavern_Room1_Text_Grunt1Defeat:
	.string "Quero ir para casa…$"

SeafloorCavern_Room1_Text_Grunt1PostBattle:
	.string "Quero ser promovido para mandar nos\n"
	.string "RECRUTAS…$"

SeafloorCavern_Room1_Text_Grunt2Intro:
	.string "Aquele submarino… É minúsculo por\n"
	.string "dentro. Estou todo dolorido!$"

SeafloorCavern_Room1_Text_Grunt2Defeat:
	.string "Perder me deixa dolorido!$"

SeafloorCavern_Room1_Text_Grunt2PostBattle:
	.string "O submarino que roubamos é um horror,\n"
	.string "cara. É apertado demais lá dentro!$"

