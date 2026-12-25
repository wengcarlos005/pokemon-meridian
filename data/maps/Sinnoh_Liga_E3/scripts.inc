Sinnoh_Liga_E3_MapScripts::
	.byte 0

Sinnoh_Liga_E3_EventScript_Master::
	lock
	faceplayer
	msgbox Sinnoh_Liga_E3_EventScript_Master_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_SINNOH_LEAGUE_FLINT
	trainerbattle_no_intro TRAINER_SINNOH_LEAGUE_FLINT, Sinnoh_Liga_E3_EventScript_Master_Lose
	setflag FLAG_SINNOH_BEAT_E3
	msgbox Sinnoh_Liga_E3_EventScript_Master_After, MSGBOX_DEFAULT
	closemessage
	warp MAP_SINNOH_LIGA_E4, 5, 18
	waitstate
	release
	end

Sinnoh_Liga_E3_EventScript_Master_Intro::
	.string "FLINT: O VOLKNER me ligou rindo. RINDO!\n"
	.string "Foi você, não foi?\p"
	.string "Então a minha chama vai no máximo!$"

Sinnoh_Liga_E3_EventScript_Master_Lose::
	.string "FLINT: Queimei tudo e você está de pé!$"

Sinnoh_Liga_E3_EventScript_Master_After::
	.string "FLINT: O LUCIAN lê enquanto espera.\n"
	.string "Atrapalhe a leitura dele.$"

