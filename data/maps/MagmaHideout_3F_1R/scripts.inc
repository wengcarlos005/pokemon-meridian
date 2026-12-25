MagmaHideout_3F_1R_MapScripts::
	.byte 0

MagmaHideout_3F_1R_EventScript_Grunt9::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_9, MagmaHideout_3F_1R_Text_Grunt9Intro, MagmaHideout_3F_1R_Text_Grunt9Defeat
	msgbox MagmaHideout_3F_1R_Text_Grunt9PostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_3F_1R_EventScript_Grunt16::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_16, MagmaHideout_3F_1R_Text_Grunt16Intro, MagmaHideout_3F_1R_Text_Grunt16Defeat
	msgbox MagmaHideout_3F_1R_Text_Grunt16PostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_3F_1R_Text_Grunt9Intro:
	.string "O que fiz para merecer este posto?\p"
	.string "Minha orelha esquerda está pegando\n"
	.string "fogo!$"

MagmaHideout_3F_1R_Text_Grunt9Defeat:
	.string "Estou passando mal de calor…$"

MagmaHideout_3F_1R_Text_Grunt9PostBattle:
	.string "Não acha estranho a gente usar capuz\n"
	.string "num vulcão cheio de magma?$"

MagmaHideout_3F_1R_Text_Grunt16Intro:
	.string "Entramos para ajudar nosso líder a\n"
	.string "realizar sua visão fantástica.\p"
	.string "Não importa se você é da EQUIPE AQUA ou\n"
	.string "se só está de passagem.\p"
	.string "Ninguém se mete com a gente e sai\n"
	.string "impune!$"

MagmaHideout_3F_1R_Text_Grunt16Defeat:
	.string "Ah, não! Não dá para confiar em você!$"

MagmaHideout_3F_1R_Text_Grunt16PostBattle:
	.string "Escute. A EQUIPE MAGMA está certa!\p"
	.string "Não dê ouvidos à EQUIPE AQUA. Não\n"
	.string "acredite nas mentiras deles!$"

