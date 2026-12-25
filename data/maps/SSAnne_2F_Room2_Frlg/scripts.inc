SSAnne_2F_Room2_Frlg_MapScripts::
	.byte 0

SSAnne_2F_Room2_EventScript_Dale::
	trainerbattle_single TRAINER_FISHERMAN_DALE, SSAnne_2F_Room2_Text_DaleIntro, SSAnne_2F_Room2_Text_DaleDefeat
	msgbox SSAnne_2F_Room2_Text_DalePostBattle, MSGBOX_AUTOCLOSE
	end

SSAnne_2F_Room2_EventScript_Brooks::
	trainerbattle_single TRAINER_GENTLEMAN_BROOKS, SSAnne_2F_Room2_Text_BrooksIntro, SSAnne_2F_Room2_Text_BrooksDefeat
	msgbox SSAnne_2F_Room2_Text_BrooksPostBattle, MSGBOX_AUTOCLOSE
	end

SSAnne_2F_Room2_Text_BrooksIntro::
	.string "Competir com gente jovem me mantém\n"
	.string "jovem.$"

SSAnne_2F_Room2_Text_BrooksDefeat::
	.string "Boa batalha! Ah, sinto-me jovem de\n"
	.string "novo!$"

SSAnne_2F_Room2_Text_BrooksPostBattle::
	.string "Quinze anos atrás, eu teria vencido!$"

SSAnne_2F_Room2_Text_DaleIntro::
	.string "Olha só o que eu pesquei!$"

SSAnne_2F_Room2_Text_DaleDefeat::
	.string "Acabaram os meus!$"

SSAnne_2F_Room2_Text_DalePostBattle::
	.string "Festa?\p"
	.string "A festa do navio já deve ter acabado.$"

