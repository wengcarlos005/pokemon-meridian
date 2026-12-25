Johto_Cianwood_Gym_MapScripts::
	.byte 0

Johto_Cianwood_Gym_EventScript_Cianwood_Gym_1::
	trainerbattle_single TRAINER_JOHTO_CIANWOOD_GYM_1, Johto_Cianwood_Gym_EventScript_Cianwood_Gym_1_Intro, Johto_Cianwood_Gym_EventScript_Cianwood_Gym_1_Lose
	msgbox Johto_Cianwood_Gym_EventScript_Cianwood_Gym_1_After, MSGBOX_AUTOCLOSE
	end

Johto_Cianwood_Gym_EventScript_Cianwood_Gym_1_Intro::
	.string "O LÍDER está logo ali. Primeiro, eu!$"

Johto_Cianwood_Gym_EventScript_Cianwood_Gym_1_Lose::
	.string "Você é para valer!$"

Johto_Cianwood_Gym_EventScript_Cianwood_Gym_1_After::
	.string "A estrada à frente é sua.$"

Johto_Cianwood_Gym_EventScript_Cianwood_Gym_2::
	trainerbattle_single TRAINER_JOHTO_CIANWOOD_GYM_2, Johto_Cianwood_Gym_EventScript_Cianwood_Gym_2_Intro, Johto_Cianwood_Gym_EventScript_Cianwood_Gym_2_Lose
	msgbox Johto_Cianwood_Gym_EventScript_Cianwood_Gym_2_After, MSGBOX_AUTOCLOSE
	end

Johto_Cianwood_Gym_EventScript_Cianwood_Gym_2_Intro::
	.string "O LÍDER está logo ali. Primeiro, eu!$"

Johto_Cianwood_Gym_EventScript_Cianwood_Gym_2_Lose::
	.string "Você é para valer!$"

Johto_Cianwood_Gym_EventScript_Cianwood_Gym_2_After::
	.string "A estrada à frente é sua.$"

Johto_Cianwood_Gym_EventScript_CHUCK::
	lock
	faceplayer
	goto_if_set FLAG_BADGE05_GET, Johto_Cianwood_Gym_EventScript_CHUCK_Beaten
	callnative Saga_CountJohtoBadges
	goto_if_lt VAR_RESULT, 4, Johto_EventScript_NotYet
	msgbox Johto_Cianwood_Gym_EventScript_CHUCK_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_JOHTO_CHUCK
	trainerbattle_no_intro TRAINER_JOHTO_CHUCK, Johto_Cianwood_Gym_EventScript_CHUCK_Lose
	setflag FLAG_BADGE05_GET
	message Johto_Cianwood_Gym_EventScript_CHUCK_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_HERACRONITE
Johto_Cianwood_Gym_EventScript_CHUCK_Beaten::
	msgbox Johto_Cianwood_Gym_EventScript_CHUCK_After, MSGBOX_DEFAULT
	release
	end

Johto_Cianwood_Gym_EventScript_CHUCK_Intro::
	.string "HUAHAHAH! Então você chegou até aqui!\p"
	.string "Eu esmago rochas antes do café! Treino\n"
	.string "debaixo de uma cachoeira!\p"
	.string "Não tem nada a ver com POKéMON!$"

Johto_Cianwood_Gym_EventScript_CHUCK_Lose::
	.string "Quê? Hã? Eu perdi?$"

Johto_Cianwood_Gym_EventScript_CHUCK_After::
	.string "HUAHAHAH! Eu adorei! Diga a JASMINE que\n"
	.string "você tem o meu respeito.$"

Johto_Cianwood_Gym_EventScript_CHUCK_Badge::
	.string "{PLAYER} recebeu a STORMBADGE de\n"
	.string "CHUCK!$"

