SSAnne_1F_Room2_Frlg_MapScripts::
	.byte 0

SSAnne_1F_Room2_EventScript_Woman::
	msgbox SSAnne_1F_Room2_Text_CruisingAroundWorld, MSGBOX_NPC
	end

SSAnne_1F_Room2_EventScript_Ann::
	trainerbattle_single TRAINER_LASS_ANN, SSAnne_1F_Room2_Text_AnnIntro, SSAnne_1F_Room2_Text_AnnDefeat
	msgbox SSAnne_1F_Room2_Text_AnnPostBattle, MSGBOX_AUTOCLOSE
	end

SSAnne_1F_Room2_EventScript_Tyler::
	trainerbattle_single TRAINER_YOUNGSTER_TYLER, SSAnne_1F_Room2_Text_TylerIntro, SSAnne_1F_Room2_Text_TylerDefeat
	msgbox SSAnne_1F_Room2_Text_TylerPostBattle, MSGBOX_AUTOCLOSE
	end

SSAnne_1F_Room2_Text_TylerIntro::
	.string "Eu amo POKéMON! E você?$"

SSAnne_1F_Room2_Text_TylerDefeat::
	.string "Uau! Você é demais!$"

SSAnne_1F_Room2_Text_TylerPostBattle::
	.string "Ei, ei! Vamos ser amigos?\p"
	.string "Aí a gente pode trocar POKéMON e tudo\n"
	.string "mais.$"

SSAnne_1F_Room2_Text_AnnIntro::
	.string "Reuni estes POKéMON do mundo inteiro!$"

SSAnne_1F_Room2_Text_AnnDefeat::
	.string "Ah, não! Dei a volta ao mundo por eles!$"

SSAnne_1F_Room2_Text_AnnPostBattle::
	.string "Você machucou os meus pobres POKéMON!\p"
	.string "Exijo que os cure em um CENTRO POKéMON!$"

SSAnne_1F_Room2_Text_CruisingAroundWorld::
	.string "Estamos dando a volta ao mundo de\n"
	.string "navio, os meus filhos e eu.$"

