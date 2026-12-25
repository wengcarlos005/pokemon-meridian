Unova_Liga_E6_MapScripts::
	.byte 0

Unova_Liga_E6_EventScript_Master::
	lock
	faceplayer
	msgbox Unova_Liga_E6_EventScript_Master_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_UNOVA_LEAGUE_GHETSIS
	trainerbattle_no_intro TRAINER_UNOVA_LEAGUE_GHETSIS, Unova_Liga_E6_EventScript_Master_Lose
	setflag FLAG_UNOVA_BEAT_E6
	msgbox Unova_Liga_E6_EventScript_Master_After, MSGBOX_DEFAULT
	goto Unova_EventScript_HallOfFame

Unova_Liga_E6_EventScript_Master_Intro::
	.string "GHETSIS: N, você é um monstro sem\n"
	.string "coração humano! Eu o criei para ser REI,\l"
	.string "e só para isso!\p"
	.string "A libertação era para os outros. No fim,\n"
	.string "só EU teria POKéMON. Só EU!\p"
	.string "Agora apago o único que sabe a verdade!$"

Unova_Liga_E6_EventScript_Master_Lose::
	.string "GHETSIS: Como?! Eu sou perfeito!\n"
	.string "PERFEITO! O governante perfeito de um\l"
	.string "mundo novo!$"

Unova_Liga_E6_EventScript_Master_After::
	.string "GHETSIS: ALDER: Basta, GHETSIS. CHEREN,\n"
	.string "leve-o daqui.\p"
	.string "N... você ainda acha que gente e POKéMON\n"
	.string "não podem viver juntos?\p"
	.string "N: ...Eu preciso ver com os meus olhos.\n"
	.string "Obrigado. Adeus.$"

