Orange_Pomelo_E1_MapScripts::
	.byte 0

Orange_Pomelo_E1_EventScript_Master::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 4, Regions_EventScript_NeedBadges
	msgbox Orange_Pomelo_E1_EventScript_Master_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_ORANGE_LEAGUE_DRAKE
	trainerbattle_no_intro TRAINER_ORANGE_LEAGUE_DRAKE, Orange_Pomelo_E1_EventScript_Master_Lose
	setflag FLAG_ORANGE_BEAT_E1
	msgbox Orange_Pomelo_E1_EventScript_Master_After, MSGBOX_DEFAULT
	goto Orange_EventScript_HallOfFame

Orange_Pomelo_E1_EventScript_Master_Intro::
	.string "DRAKE: Seis contra seis. Sem truques,\n"
	.string "sem pressa.\p"
	.string "Os CAMPEÕES destas ilhas nunca foram\n"
	.string "os mais fortes. Foram os que não\l"
	.string "soltaram a mão dos amigos.\p"
	.string "Mostre a sua!$"

Orange_Pomelo_E1_EventScript_Master_Lose::
	.string "DRAKE: ...Finalmente. Finalmente alguém!$"

Orange_Pomelo_E1_EventScript_Master_After::
	.string "DRAKE: O meu DRAGONITE está sorrindo.\n"
	.string "Faz anos que ele não sorri depois de uma\l"
	.string "batalha.$"

