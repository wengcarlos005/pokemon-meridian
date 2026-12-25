FiveIsland_LostCave_Room4_Frlg_MapScripts::
	.byte 0

FiveIsland_LostCave_Room4_EventScript_Laura::
	trainerbattle_single TRAINER_PSYCHIC_LAURA, FiveIsland_LostCave_Room4_Text_LauraIntro, FiveIsland_LostCave_Room4_Text_LauraDefeat
	msgbox FiveIsland_LostCave_Room4_Text_LauraPostBattle, MSGBOX_AUTOCLOSE
	end

FiveIsland_LostCave_Room4_Text_LauraIntro::
	.string "Acho que há um poder misterioso nesta\n"
	.string "caverna.$"

FiveIsland_LostCave_Room4_Text_LauraDefeat::
	.string "Se não entrar no túnel certo, você não\n"
	.string "avança.$"

FiveIsland_LostCave_Room4_Text_LauraPostBattle::
	.string "Agora há pouco, uma moça entrou nas\n"
	.string "cavernas ali na frente.$"

