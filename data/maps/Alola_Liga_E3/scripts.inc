Alola_Liga_E3_MapScripts::
	.byte 0

Alola_Liga_E3_EventScript_Master::
	lock
	faceplayer
	msgbox Alola_Liga_E3_EventScript_Master_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_ALOLA_LEAGUE_ACEROLA
	trainerbattle_no_intro TRAINER_ALOLA_LEAGUE_ACEROLA, Alola_Liga_E3_EventScript_Master_Lose
	setflag FLAG_ALOLA_BEAT_E3
	msgbox Alola_Liga_E3_EventScript_Master_After, MSGBOX_DEFAULT
	closemessage
	warp MAP_ALOLA_LIGA_E4, 5, 21
	waitstate
	release
	end

Alola_Liga_E3_EventScript_Master_Intro::
	.string "ACEROLA: Bu outra vez! Os fantasmas\n"
	.string "estavam com saudade!$"

Alola_Liga_E3_EventScript_Master_Lose::
	.string "ACEROLA: Eles torceram para você.\n"
	.string "Traidores!$"

Alola_Liga_E3_EventScript_Master_After::
	.string "ACEROLA: Falta um avião e um professor!$"

