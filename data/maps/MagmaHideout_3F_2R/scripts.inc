MagmaHideout_3F_2R_MapScripts::
	.byte 0

MagmaHideout_3F_2R_EventScript_Grunt10::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_10, MagmaHideout_3F_2R_Text_Grunt10Intro, MagmaHideout_3F_2R_Text_Grunt10Defeat
	msgbox MagmaHideout_3F_2R_Text_Grunt10PostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_3F_2R_Text_Grunt10Intro:
	.string "Entendo tudo o que nosso líder diz. Mas\n"
	.string "sabe?\p"
	.string "Desenterrar um POKéMON superantigo e\n"
	.string "roubar o METEORITE dos outros…\p"
	.string "Acho que estamos indo longe demais. O\n"
	.string "que você acha?$"

MagmaHideout_3F_2R_Text_Grunt10Defeat:
	.string "É, acho que estamos fazendo algo\n"
	.string "errado.$"

MagmaHideout_3F_2R_Text_Grunt10PostBattle:
	.string "Sabe, perder para você clareou minha\n"
	.string "mente.\p"
	.string "Quando eu vir nosso líder, vou\n"
	.string "perguntar sobre o que fazemos.$"

