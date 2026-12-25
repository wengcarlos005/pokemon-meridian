Sinnoh_Liga_E4_MapScripts::
	.byte 0

Sinnoh_Liga_E4_EventScript_Master::
	lock
	faceplayer
	msgbox Sinnoh_Liga_E4_EventScript_Master_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_SINNOH_LEAGUE_LUCIAN
	trainerbattle_no_intro TRAINER_SINNOH_LEAGUE_LUCIAN, Sinnoh_Liga_E4_EventScript_Master_Lose
	setflag FLAG_SINNOH_BEAT_E4
	msgbox Sinnoh_Liga_E4_EventScript_Master_After, MSGBOX_DEFAULT
	closemessage
	warp MAP_SINNOH_LIGA_E5, 6, 15
	waitstate
	release
	end

Sinnoh_Liga_E4_EventScript_Master_Intro::
	.string "LUCIAN: Mais três páginas... Pronto.\n"
	.string "Este livro termina com a sua derrota.$"

Sinnoh_Liga_E4_EventScript_Master_Lose::
	.string "LUCIAN: Um final que eu não previ.$"

Sinnoh_Liga_E4_EventScript_Master_After::
	.string "LUCIAN: Depois desta porta está a mais\n"
	.string "forte de todas. Cabeça erguida.$"

