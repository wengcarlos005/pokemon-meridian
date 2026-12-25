SSAnne_B1F_Room2_Frlg_MapScripts::
	.byte 0

SSAnne_B1F_Room2_EventScript_Huey::
	trainerbattle_single TRAINER_SAILOR_HUEY, SSAnne_B1F_Room2_Text_HueyIntro, SSAnne_B1F_Room2_Text_HueyDefeat
	msgbox SSAnne_B1F_Room2_Text_HueyPostBattle, MSGBOX_AUTOCLOSE
	end

SSAnne_B1F_Room2_Text_HueyIntro::
	.string "Nós, marinheiros, também temos POKéMON!$"

SSAnne_B1F_Room2_Text_HueyDefeat::
	.string "Tá, você não joga mal.$"

SSAnne_B1F_Room2_Text_HueyPostBattle::
	.string "Capturamos todos os nossos POKéMON em\n"
	.string "alto-mar.$"

