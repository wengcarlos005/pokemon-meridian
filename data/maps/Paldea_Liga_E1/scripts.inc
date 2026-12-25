Paldea_Liga_E1_MapScripts::
	.byte 0

Paldea_Liga_E1_EventScript_Master::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 8, Regions_EventScript_NeedBadges
	msgbox Paldea_Liga_E1_EventScript_Master_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_PALDEA_LEAGUE_RIKA
	trainerbattle_no_intro TRAINER_PALDEA_LEAGUE_RIKA, Paldea_Liga_E1_EventScript_Master_Lose
	setflag FLAG_PALDEA_BEAT_E1
	msgbox Paldea_Liga_E1_EventScript_Master_After, MSGBOX_DEFAULT
	closemessage
	warp MAP_PALDEA_LIGA_E2, 7, 17
	waitstate
	release
	end

Paldea_Liga_E1_EventScript_Master_Intro::
	.string "RIKA: Oi, oi! Fui eu que te entrevistei,\n"
	.string "lembra? Você passou por um triz.\p"
	.string "Aqui não tem triz!$"

Paldea_Liga_E1_EventScript_Master_Lose::
	.string "RIKA: Contratado! Digo, aprovado!$"

Paldea_Liga_E1_EventScript_Master_After::
	.string "RIKA: Próxima sala! Não ria do tamanho\n"
	.string "dela.$"

