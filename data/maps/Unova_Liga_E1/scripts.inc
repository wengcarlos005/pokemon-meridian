Unova_Liga_E1_MapScripts::
	.byte 0

Unova_Liga_E1_EventScript_Master_Wait::
	msgbox Unova_Liga_E1_EventScript_Master_WaitText, MSGBOX_DEFAULT
	release
	end

Unova_Liga_E1_EventScript_Master_WaitText::
	.string "O castelo do N se ergueu do chão e\n"
	.string "cercou a LIGA! Passe por ele primeiro. A\l"
	.string "PEDRA CLARA está quente na sua\l"
	.string "mochila.$"

Unova_Liga_E1_EventScript_Master::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 8, Regions_EventScript_NeedBadges
	goto_if_unset FLAG_UNOVA_TALE_CASTELON, Unova_Liga_E1_EventScript_Master_Wait
	msgbox Unova_Liga_E1_EventScript_Master_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_UNOVA_LEAGUE_SHAUNTAL
	trainerbattle_no_intro TRAINER_UNOVA_LEAGUE_SHAUNTAL, Unova_Liga_E1_EventScript_Master_Lose
	setflag FLAG_UNOVA_BEAT_E1
	msgbox Unova_Liga_E1_EventScript_Master_After, MSGBOX_DEFAULT
	closemessage
	warp MAP_UNOVA_LIGA_E2, 6, 18
	waitstate
	release
	end

Unova_Liga_E1_EventScript_Master_Intro::
	.string "SHAUNTAL: Capítulo um: um viajante\n"
	.string "entra na sala. Capítulo dois... vamos\l"
	.string "descobrir!$"

Unova_Liga_E1_EventScript_Master_Lose::
	.string "SHAUNTAL: Que reviravolta! Preciso\n"
	.string "anotar.$"

Unova_Liga_E1_EventScript_Master_After::
	.string "SHAUNTAL: O seu livro vai vender muito.\n"
	.string "O próximo capítulo é uma aposta.$"

