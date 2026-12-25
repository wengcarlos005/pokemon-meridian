SSAnne_B1F_Room4_Frlg_MapScripts::
	.byte 0

SSAnne_B1F_Room4_EventScript_Leonard::
	trainerbattle_single TRAINER_SAILOR_LEONARD, SSAnne_B1F_Room4_Text_LeonardIntro, SSAnne_B1F_Room4_Text_LeonardDefeat
	msgbox SSAnne_B1F_Room4_Text_LeonardPostBattle, MSGBOX_AUTOCLOSE
	end

SSAnne_B1F_Room4_EventScript_Duncan::
	trainerbattle_single TRAINER_SAILOR_DUNCAN, SSAnne_B1F_Room4_Text_DuncanIntro, SSAnne_B1F_Room4_Text_DuncanDefeat
	msgbox SSAnne_B1F_Room4_Text_DuncanPostBattle, MSGBOX_AUTOCLOSE
	end

SSAnne_B1F_Room4_Text_LeonardIntro::
	.string "Você sabe o que dizem dos marinheiros e\n"
	.string "das batalhas!$"

SSAnne_B1F_Room4_Text_LeonardDefeat::
	.string "Isso! Boa batalha!$"

SSAnne_B1F_Room4_Text_LeonardPostBattle::
	.string "Hahaha! Quer vir para o mar com a gente?$"

SSAnne_B1F_Room4_Text_DuncanIntro::
	.string "Pode vir! O meu orgulho de marinheiro\n"
	.string "está em jogo!$"

SSAnne_B1F_Room4_Text_DuncanDefeat::
	.string "A sua garra me afundou!$"

SSAnne_B1F_Room4_Text_DuncanPostBattle::
	.string "Você viu o GURU DA PESCA em VERMILION\n"
	.string "CITY?$"

