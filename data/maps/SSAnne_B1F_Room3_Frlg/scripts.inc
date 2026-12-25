SSAnne_B1F_Room3_Frlg_MapScripts::
	.byte 0

SSAnne_B1F_Room3_EventScript_Dylan::
	trainerbattle_single TRAINER_SAILOR_DYLAN, SSAnne_B1F_Room3_Text_DylanIntro, SSAnne_B1F_Room3_Text_DylanDefeat
	msgbox SSAnne_B1F_Room3_Text_DylanPostBattle, MSGBOX_AUTOCLOSE
	end

SSAnne_B1F_Room3_Text_DylanIntro::
	.string "Gosto de gente valente como você!$"

SSAnne_B1F_Room3_Text_DylanDefeat::
	.string "Arrr! Perdi!$"

SSAnne_B1F_Room3_Text_DylanPostBattle::
	.string "Os POKéMON do mar vivem no fundo. É\n"
	.string "preciso uma VARA para pescá-los!$"

