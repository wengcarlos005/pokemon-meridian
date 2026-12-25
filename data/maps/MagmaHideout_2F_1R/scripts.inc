MagmaHideout_2F_1R_MapScripts::
	.byte 0

MagmaHideout_2F_1R_EventScript_Grunt14::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_14, MagmaHideout_2F_1R_Text_Grunt14Intro, MagmaHideout_2F_1R_Text_Grunt14Defeat
	msgbox MagmaHideout_2F_1R_Text_Grunt14PostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_2F_1R_EventScript_Grunt3::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_3, MagmaHideout_2F_1R_Text_Grunt3Intro, MagmaHideout_2F_1R_Text_Grunt3Defeat
	msgbox MagmaHideout_2F_1R_Text_Grunt3PostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_2F_1R_EventScript_Grunt4::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_4, MagmaHideout_2F_1R_Text_Grunt4Intro, MagmaHideout_2F_1R_Text_Grunt4Defeat
	msgbox MagmaHideout_2F_1R_Text_Grunt4PostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_2F_1R_EventScript_Grunt5::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_5, MagmaHideout_2F_1R_Text_Grunt5Intro, MagmaHideout_2F_1R_Text_Grunt5Defeat
	msgbox MagmaHideout_2F_1R_Text_Grunt5PostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_2F_1R_Text_Grunt14Intro:
	.string "O quê, o quê, o quê?\p"
	.string "Só membros da EQUIPE MAGMA podem\n"
	.string "entrar aqui!\p"
	.string "Mas você não está com o uniforme…\p"
	.string "Que suspeito! Batalhe comigo!$"

MagmaHideout_2F_1R_Text_Grunt14Defeat:
	.string "Aiaiai… Meu orgulho de membro da EQUIPE\n"
	.string "MAGMA…$"

MagmaHideout_2F_1R_Text_Grunt14PostBattle:
	.string "Se você sente muito frio, devia entrar\n"
	.string "na EQUIPE MAGMA.$"

MagmaHideout_2F_1R_Text_Grunt3Intro:
	.string "Parado aí!\p"
	.string "Acha mesmo que vou ficar quieto e\n"
	.string "deixar você passar dançando?$"

MagmaHideout_2F_1R_Text_Grunt3Defeat:
	.string "Uuh, uau! Eu me rendo!$"

MagmaHideout_2F_1R_Text_Grunt3PostBattle:
	.string "Talvez fosse melhor ter deixado você\n"
	.string "passar…$"

MagmaHideout_2F_1R_Text_Grunt4Intro:
	.string "Ahá! Um invasor!$"

MagmaHideout_2F_1R_Text_Grunt4Defeat:
	.string "Graaah!$"

MagmaHideout_2F_1R_Text_Grunt4PostBattle:
	.string "Eu já perdi.\p"
	.string "Preciso mesmo continuar correndo em\n"
	.string "círculos?$"

MagmaHideout_2F_1R_Text_Grunt5Intro:
	.string "Oh, oh! Um invasor!$"

MagmaHideout_2F_1R_Text_Grunt5Defeat:
	.string "Resmungo…$"

MagmaHideout_2F_1R_Text_Grunt5PostBattle:
	.string "Na verdade, não sou nenhum\n"
	.string "especialista em batalha…$"

