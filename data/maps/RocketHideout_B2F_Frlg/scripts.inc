RocketHideout_B2F_Frlg_MapScripts::
	.byte 0

RocketHideout_B2F_EventScript_Grunt::
	trainerbattle_single TRAINER_TEAM_ROCKET_GRUNT_13, RocketHideout_B2F_Text_GruntIntro, RocketHideout_B2F_Text_GruntDefeat
	msgbox RocketHideout_B2F_Text_GruntPostBattle, MSGBOX_AUTOCLOSE
	end

RocketHideout_B2F_Text_GruntIntro::
	.string "O CHEFE disse que o SILPH SCOPE faz ver\n"
	.string "fantasmas.$"

RocketHideout_B2F_Text_GruntDefeat::
	.string "Eu me rendo!$"

RocketHideout_B2F_Text_GruntPostBattle::
	.string "O QG da EQUIPE ROCKET tem quatro\n"
	.string "subsolos.\p"
	.string "Acha que consegue chegar ao CHEFE?$"

