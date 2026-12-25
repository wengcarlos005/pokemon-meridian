MagmaHideout_2F_2R_MapScripts::
	.byte 0

MagmaHideout_2F_2R_EventScript_Grunt15::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_15, MagmaHideout_2F_2R_Text_Grunt15Intro, MagmaHideout_2F_2R_Text_Grunt15Defeat
	msgbox MagmaHideout_2F_2R_Text_Grunt15PostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_2F_2R_EventScript_Grunt6::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_6, MagmaHideout_2F_2R_Text_Grunt6Intro, MagmaHideout_2F_2R_Text_Grunt6Defeat
	msgbox MagmaHideout_2F_2R_Text_Grunt6PostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_2F_2R_EventScript_Grunt7::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_7, MagmaHideout_2F_2R_Text_Grunt7Intro, MagmaHideout_2F_2R_Text_Grunt7Defeat
	msgbox MagmaHideout_2F_2R_Text_Grunt7PostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_2F_2R_EventScript_Grunt8::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_8, MagmaHideout_2F_2R_Text_Grunt8Intro, MagmaHideout_2F_2R_Text_Grunt8Defeat
	msgbox MagmaHideout_2F_2R_Text_Grunt8PostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_2F_2R_Text_Grunt15Intro:
	.string "Não tenho nada contra você. Só cumpro\n"
	.string "ordens!$"

MagmaHideout_2F_2R_Text_Grunt15Defeat:
	.string "Posso ter perdido, mas…$"

MagmaHideout_2F_2R_Text_Grunt15PostBattle:
	.string "Desenterramos algo inacreditável! E\n"
	.string "temos o BLUE ORB!\p"
	.string "Agora só falta nosso líder… Fufufu…\n"
	.string "Fwahahaha!$"

MagmaHideout_2F_2R_Text_Grunt6Intro:
	.string "Não suporto calor. Talvez eu devesse\n"
	.string "ter entrado na EQUIPE AQUA…$"

MagmaHideout_2F_2R_Text_Grunt6Defeat:
	.string "É, acho que não sirvo mesmo para a\n"
	.string "EQUIPE MAGMA…$"

MagmaHideout_2F_2R_Text_Grunt6PostBattle:
	.string "Você não sente falta do mar num lugar\n"
	.string "destes?$"

MagmaHideout_2F_2R_Text_Grunt7Intro:
	.string "Às vezes dá para sentir tremores aqui.\p"
	.string "Será o vulcão sacudindo? Ou é o GROU…\p"
	.string "Opa! Não, não, esqueça!$"

MagmaHideout_2F_2R_Text_Grunt7Defeat:
	.string "Você luta com ardor. Igual a um vulcão!$"

MagmaHideout_2F_2R_Text_Grunt7PostBattle:
	.string "Você venceu por acaso, mas tanto faz.\p"
	.string "O objetivo da EQUIPE MAGMA está quase\n"
	.string "alcançado!$"

MagmaHideout_2F_2R_Text_Grunt8Intro:
	.string "Um dos nossos estava desesperado\n"
	.string "porque perdeu o MAGMA EMBLEM…\p"
	.string "Espere aí! Foi você quem achou?$"

MagmaHideout_2F_2R_Text_Grunt8Defeat:
	.string "Está difícil de acreditar…$"

MagmaHideout_2F_2R_Text_Grunt8PostBattle:
	.string "Tenho a sensação de que nosso plano\n"
	.string "vai fracassar…$"

