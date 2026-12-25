Sinnoh_Liga_E2_MapScripts::
	.byte 0

Sinnoh_Liga_E2_EventScript_Master::
	lock
	faceplayer
	msgbox Sinnoh_Liga_E2_EventScript_Master_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_SINNOH_LEAGUE_BERTHA
	trainerbattle_no_intro TRAINER_SINNOH_LEAGUE_BERTHA, Sinnoh_Liga_E2_EventScript_Master_Lose
	setflag FLAG_SINNOH_BEAT_E2
	msgbox Sinnoh_Liga_E2_EventScript_Master_After, MSGBOX_DEFAULT
	closemessage
	warp MAP_SINNOH_LIGA_E3, 7, 16
	waitstate
	release
	end

Sinnoh_Liga_E2_EventScript_Master_Intro::
	.string "BERTHA: Ora, ora. Uma visita! Sente-se.\n"
	.string "Ou melhor, lute.$"

Sinnoh_Liga_E2_EventScript_Master_Lose::
	.string "BERTHA: Ora, ora! Que juventude boa.$"

Sinnoh_Liga_E2_EventScript_Master_After::
	.string "BERTHA: Vá, querido. O fogo está logo\n"
	.string "ali.$"

