RocketHideout_B3F_Frlg_MapScripts::
	.byte 0

RocketHideout_B3F_EventScript_Grunt1::
	trainerbattle_single TRAINER_TEAM_ROCKET_GRUNT_14, RocketHideout_B3F_Text_Grunt1Intro, RocketHideout_B3F_Text_Grunt1Defeat
	msgbox RocketHideout_B3F_Text_Grunt1PostBattle, MSGBOX_AUTOCLOSE
	end

RocketHideout_B3F_EventScript_Grunt2::
	trainerbattle_single TRAINER_TEAM_ROCKET_GRUNT_15, RocketHideout_B3F_Text_Grunt2Intro, RocketHideout_B3F_Text_Grunt2Defeat
	msgbox RocketHideout_B3F_Text_Grunt2PostBattle, MSGBOX_AUTOCLOSE
	end

RocketHideout_B3F_Text_Grunt1Intro::
	.string "Pare de se meter com a EQUIPE ROCKET,\n"
	.string "senão…!$"

RocketHideout_B3F_Text_Grunt1Defeat::
	.string "Uf! Fui derrubado!$"

RocketHideout_B3F_Text_Grunt1PostBattle::
	.string "SILPH SCOPE? Ah, aquela máquina que o\n"
	.string "CHEFE roubou.\p"
	.string "Está por aqui em algum lugar.$"

RocketHideout_B3F_Text_Grunt2Intro::
	.string "Lá de cima avisaram que você vinha!$"

RocketHideout_B3F_Text_Grunt2Defeat::
	.string "O quê? Eu perdi? Não!$"

RocketHideout_B3F_Text_Grunt2PostBattle::
	.string "Pode ir em frente!\p"
	.string "Mas o elevador não funciona sem a LIFT\n"
	.string "KEY.$"

