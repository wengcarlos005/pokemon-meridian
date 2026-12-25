FiveIsland_LostCave_Room1_Frlg_MapScripts::
	.byte 0

FiveIsland_LostCave_Room1_EventScript_Lawson::
	trainerbattle_single TRAINER_RUIN_MANIAC_LAWSON, FiveIsland_LostCave_Room1_Text_LawsonIntro, FiveIsland_LostCave_Room1_Text_LawsonDefeat
	msgbox FiveIsland_LostCave_Room1_Text_LawsonPostBattle, MSGBOX_AUTOCLOSE
	end

FiveIsland_LostCave_Room1_Text_LawsonIntro::
	.string "Aiiiiiii!\p"
	.string "Achei que fosse uma ruína antiga. Mas\n"
	.string "está cheio de fantasmas!$"

FiveIsland_LostCave_Room1_Text_LawsonDefeat::
	.string "Aiiiiiii! Piedade!$"

FiveIsland_LostCave_Room1_Text_LawsonPostBattle::
	.string "Tento sair daqui, mas sempre volto ao\n"
	.string "mesmo lugar.\p"
	.string "Talvez o número de pedras seja uma\n"
	.string "pista…$"

