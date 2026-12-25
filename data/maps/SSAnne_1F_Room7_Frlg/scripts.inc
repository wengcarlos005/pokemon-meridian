SSAnne_1F_Room7_Frlg_MapScripts::
	.byte 0

SSAnne_1F_Room7_EventScript_Thomas::
	trainerbattle_single TRAINER_GENTLEMAN_THOMAS, SSAnne_1F_Room7_Text_ThomasIntro, SSAnne_1F_Room7_Text_ThomasDefeat
	msgbox SSAnne_1F_Room7_Text_ThomasPostBattle, MSGBOX_AUTOCLOSE
	end

SSAnne_1F_Room7_Text_ThomasIntro::
	.string "Sou apenas um viajante solitário…\p"
	.string "Os meus únicos companheiros são os\n"
	.string "POKéMON que capturei nas viagens…$"

SSAnne_1F_Room7_Text_ThomasDefeat::
	.string "M-meus amigos…$"

SSAnne_1F_Room7_Text_ThomasPostBattle::
	.string "Trate bem os seus amigos!$"

