SSAnne_Deck_Frlg_MapScripts::
	.byte 0

SSAnne_Deck_EventScript_Youngster::
	msgbox SSAnne_Deck_Text_ShipDepartingSoon, MSGBOX_NPC
	end

SSAnne_Deck_EventScript_BaldingMan::
	msgbox SSAnne_Deck_Text_FeelSeasick, MSGBOX_NPC
	end

SSAnne_Deck_EventScript_Sailor::
	msgbox SSAnne_Deck_Text_ScrubbingDecksHardWork, MSGBOX_NPC
	end

SSAnne_Deck_EventScript_Edmond::
	trainerbattle_single TRAINER_SAILOR_EDMOND, SSAnne_Deck_Text_EdmondIntro, SSAnne_Deck_Text_EdmondDefeat
	msgbox SSAnne_Deck_Text_EdmondPostBattle, MSGBOX_AUTOCLOSE
	end

SSAnne_Deck_EventScript_Trevor::
	trainerbattle_single TRAINER_SAILOR_TREVOR, SSAnne_Deck_Text_TrevorIntro, SSAnne_Deck_Text_TrevorDefeat
	msgbox SSAnne_Deck_Text_TrevorPostBattle, MSGBOX_AUTOCLOSE
	end

SSAnne_Deck_Text_ShipDepartingSoon::
	.string "A festa acabou. O navio vai partir em\n"
	.string "breve.$"

SSAnne_Deck_Text_ScrubbingDecksHardWork::
	.string "Ufa! Esfregar o convés dá trabalho!$"

SSAnne_Deck_Text_FeelSeasick::
	.string "Urf… Estou mal…\p"
	.string "Enjoei, então saí para tomar um ar…$"

SSAnne_Deck_Text_EdmondIntro::
	.string "Ei, você aí!\p"
	.string "Vamos dançar um pouquinho!$"

SSAnne_Deck_Text_EdmondDefeat::
	.string "Você impressiona!$"

SSAnne_Deck_Text_EdmondPostBattle::
	.string "Quantas espécies de POKéMON você acha\n"
	.string "que há neste mundão?$"

SSAnne_Deck_Text_TrevorIntro::
	.string "Olá, marujada! Está com enjoo?$"

SSAnne_Deck_Text_TrevorDefeat::
	.string "Foi só descuido meu!$"

SSAnne_Deck_Text_TrevorPostBattle::
	.string "O meu pai disse que existem 100\n"
	.string "espécies de POKéMON. Eu acho que são\l"
	.string "mais.$"

