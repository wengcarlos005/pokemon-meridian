Unova_Liga_E4_MapScripts::
	.byte 0

Unova_Liga_E4_EventScript_Master::
	lock
	faceplayer
	msgbox Unova_Liga_E4_EventScript_Master_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_UNOVA_LEAGUE_MARSHAL
	trainerbattle_no_intro TRAINER_UNOVA_LEAGUE_MARSHAL, Unova_Liga_E4_EventScript_Master_Lose
	setflag FLAG_UNOVA_BEAT_E4
	msgbox Unova_Liga_E4_EventScript_Master_After, MSGBOX_DEFAULT
	closemessage
	warp MAP_UNOVA_LIGA_E5, 6, 11
	waitstate
	release
	end

Unova_Liga_E4_EventScript_Master_Intro::
	.string "MARSHAL: O mestre ALDER me ensinou\n"
	.string "tudo. Eu honro cada golpe. EM GUARDA!$"

Unova_Liga_E4_EventScript_Master_Lose::
	.string "MARSHAL: O meu corpo treme. De alegria!$"

Unova_Liga_E4_EventScript_Master_After::
	.string "MARSHAL: O mestre espera por você.$"

