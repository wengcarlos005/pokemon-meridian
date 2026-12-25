SSAnne_B1F_Room1_Frlg_MapScripts::
	.byte 0

SSAnne_B1F_Room1_EventScript_Barny::
	trainerbattle_single TRAINER_FISHERMAN_BARNY, SSAnne_B1F_Room1_Text_BarnyIntro, SSAnne_B1F_Room1_Text_BarnyDefeat
	msgbox SSAnne_B1F_Room1_Text_BarnyPostBattle, MSGBOX_AUTOCLOSE
	end

SSAnne_B1F_Room1_EventScript_Phillip::
	trainerbattle_single TRAINER_SAILOR_PHILLIP, SSAnne_B1F_Room1_Text_PhillipIntro, SSAnne_B1F_Room1_Text_PhillipDefeat
	msgbox SSAnne_B1F_Room1_Text_PhillipPostBattle, MSGBOX_AUTOCLOSE
	end

SSAnne_B1F_Room1_Text_PhillipIntro::
	.string "Se perder, vai andar na prancha!$"

SSAnne_B1F_Room1_Text_PhillipDefeat::
	.string "Arrr! Perdi para uma criança!$"

SSAnne_B1F_Room1_Text_PhillipPostBattle::
	.string "Em alto-mar, às vezes passam POKéMON\n"
	.string "água-viva boiando.$"

SSAnne_B1F_Room1_Text_BarnyIntro::
	.string "Olá, gente nova!\p"
	.string "Não sei se você vem do mar ou da\n"
	.string "montanha, mas pare e converse.\p"
	.string "Todos os meus POKéMON são do mar.$"

SSAnne_B1F_Room1_Text_BarnyDefeat::
	.string "Droga! Deixei esse escapar!$"

SSAnne_B1F_Room1_Text_BarnyPostBattle::
	.string "E eu ia chamar você para trabalhar\n"
	.string "comigo!$"

