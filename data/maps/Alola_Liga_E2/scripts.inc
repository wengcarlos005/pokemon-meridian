Alola_Liga_E2_MapScripts::
	.byte 0

Alola_Liga_E2_EventScript_Master::
	lock
	faceplayer
	msgbox Alola_Liga_E2_EventScript_Master_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_ALOLA_LEAGUE_OLIVIA
	trainerbattle_no_intro TRAINER_ALOLA_LEAGUE_OLIVIA, Alola_Liga_E2_EventScript_Master_Lose
	setflag FLAG_ALOLA_BEAT_E2
	msgbox Alola_Liga_E2_EventScript_Master_After, MSGBOX_DEFAULT
	closemessage
	warp MAP_ALOLA_LIGA_E3, 6, 17
	waitstate
	release
	end

Alola_Liga_E2_EventScript_Master_Intro::
	.string "OLIVIA: Você de novo! Agora sem prova.\n"
	.string "Só pedra contra vontade!$"

Alola_Liga_E2_EventScript_Master_Lose::
	.string "OLIVIA: Continuo solteira e derrotada!$"

Alola_Liga_E2_EventScript_Master_After::
	.string "OLIVIA: Vá em frente, joia rara.$"

