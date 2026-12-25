Alola_Liga_E4_MapScripts::
	.byte 0

Alola_Liga_E4_EventScript_Master::
	lock
	faceplayer
	msgbox Alola_Liga_E4_EventScript_Master_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_ALOLA_LEAGUE_KAHILI
	trainerbattle_no_intro TRAINER_ALOLA_LEAGUE_KAHILI, Alola_Liga_E4_EventScript_Master_Lose
	setflag FLAG_ALOLA_BEAT_E4
	msgbox Alola_Liga_E4_EventScript_Master_After, MSGBOX_DEFAULT
	closemessage
	warp MAP_ALOLA_LIGA_E5, 6, 11
	waitstate
	release
	end

Alola_Liga_E4_EventScript_Master_Intro::
	.string "KAHILI: Passei anos fora, jogando golfe\n"
	.string "pelo mundo. Voltei por esta LIGA.\p"
	.string "Um buraco, uma tacada!$"

Alola_Liga_E4_EventScript_Master_Lose::
	.string "KAHILI: Fora do campo!$"

Alola_Liga_E4_EventScript_Master_After::
	.string "KAHILI: Belo swing. O professor está\n"
	.string "atrás daquela porta.$"

