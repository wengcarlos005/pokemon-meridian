Unova_Liga_E2_MapScripts::
	.byte 0

Unova_Liga_E2_EventScript_Master::
	lock
	faceplayer
	msgbox Unova_Liga_E2_EventScript_Master_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_UNOVA_LEAGUE_GRIMSLEY
	trainerbattle_no_intro TRAINER_UNOVA_LEAGUE_GRIMSLEY, Unova_Liga_E2_EventScript_Master_Lose
	setflag FLAG_UNOVA_BEAT_E2
	msgbox Unova_Liga_E2_EventScript_Master_After, MSGBOX_DEFAULT
	closemessage
	warp MAP_UNOVA_LIGA_E3, 5, 17
	waitstate
	release
	end

Unova_Liga_E2_EventScript_Master_Intro::
	.string "GRIMSLEY: Cara ou coroa? A vida é um\n"
	.string "jogo sério. Quem perde, perde tudo.$"

Unova_Liga_E2_EventScript_Master_Lose::
	.string "GRIMSLEY: Saiu coroa. Eu pedi cara.$"

Unova_Liga_E2_EventScript_Master_After::
	.string "GRIMSLEY: Perder com classe também é\n"
	.string "uma arte. Siga.$"

