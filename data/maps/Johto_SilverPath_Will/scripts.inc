Johto_SilverPath_Will_MapScripts::
	.byte 0

Johto_SilverPath_Will_EventScript_WILL::
	lock
	faceplayer
	callnative Saga_CountJohtoBadges
	goto_if_lt VAR_RESULT, 8, Johto_EventScript_NeedBadges
	msgbox Johto_SilverPath_Will_EventScript_WILL_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_JOHTO_WILL
	trainerbattle_no_intro TRAINER_JOHTO_WILL, Johto_SilverPath_Will_EventScript_WILL_Lose
	setflag FLAG_SAGA_JOHTO_BEAT_WILL
	msgbox Johto_SilverPath_Will_EventScript_WILL_After, MSGBOX_DEFAULT
	closemessage
	warp MAP_JOHTO_SILVER_PATH_KOGA, 7, 15
	waitstate
	release
	end

Johto_SilverPath_Will_EventScript_WILL_Intro::
	.string "Eu sou WILL. Treinei pelo mundo todo\n"
	.string "para fortalecer meus POKéMON\l"
	.string "psíquicos.\p"
	.string "Não posso perder agora!$"

Johto_SilverPath_Will_EventScript_WILL_Lose::
	.string "Eu… Eu não acredito…$"

Johto_SilverPath_Will_EventScript_WILL_After::
	.string "Mesmo derrotado, meu caminho continua.\n"
	.string "Siga em frente.$"

