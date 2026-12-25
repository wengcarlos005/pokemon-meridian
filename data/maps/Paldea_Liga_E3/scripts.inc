Paldea_Liga_E3_MapScripts::
	.byte 0

Paldea_Liga_E3_EventScript_Master::
	lock
	faceplayer
	msgbox Paldea_Liga_E3_EventScript_Master_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_PALDEA_LEAGUE_LARRY
	trainerbattle_no_intro TRAINER_PALDEA_LEAGUE_LARRY, Paldea_Liga_E3_EventScript_Master_Lose
	setflag FLAG_PALDEA_BEAT_E3
	msgbox Paldea_Liga_E3_EventScript_Master_After, MSGBOX_DEFAULT
	closemessage
	warp MAP_PALDEA_LIGA_E4, 6, 20
	waitstate
	release
	end

Paldea_Liga_E3_EventScript_Master_Intro::
	.string "LARRY: Sim, sou eu de novo. O chefe\n"
	.string "pediu hora extra.\p"
	.string "Desta vez, tipo VOADOR. Por favor,\n"
	.string "comece.$"

Paldea_Liga_E3_EventScript_Master_Lose::
	.string "LARRY: Vou para casa mais cedo, então.$"

Paldea_Liga_E3_EventScript_Master_After::
	.string "LARRY: O HASSEL vai chorar. Ignore.$"

