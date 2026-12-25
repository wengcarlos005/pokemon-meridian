Johto_Goldenrod_Gym_MapScripts::
	.byte 0

Johto_Goldenrod_Gym_EventScript_Goldenrod_Gym_1::
	trainerbattle_single TRAINER_JOHTO_GOLDENROD_GYM_1, Johto_Goldenrod_Gym_EventScript_Goldenrod_Gym_1_Intro, Johto_Goldenrod_Gym_EventScript_Goldenrod_Gym_1_Lose
	msgbox Johto_Goldenrod_Gym_EventScript_Goldenrod_Gym_1_After, MSGBOX_AUTOCLOSE
	end

Johto_Goldenrod_Gym_EventScript_Goldenrod_Gym_1_Intro::
	.string "O LÍDER está logo ali. Primeiro, eu!$"

Johto_Goldenrod_Gym_EventScript_Goldenrod_Gym_1_Lose::
	.string "Você é para valer!$"

Johto_Goldenrod_Gym_EventScript_Goldenrod_Gym_1_After::
	.string "A estrada à frente é sua.$"

Johto_Goldenrod_Gym_EventScript_Goldenrod_Gym_2::
	trainerbattle_single TRAINER_JOHTO_GOLDENROD_GYM_2, Johto_Goldenrod_Gym_EventScript_Goldenrod_Gym_2_Intro, Johto_Goldenrod_Gym_EventScript_Goldenrod_Gym_2_Lose
	msgbox Johto_Goldenrod_Gym_EventScript_Goldenrod_Gym_2_After, MSGBOX_AUTOCLOSE
	end

Johto_Goldenrod_Gym_EventScript_Goldenrod_Gym_2_Intro::
	.string "O LÍDER está logo ali. Primeiro, eu!$"

Johto_Goldenrod_Gym_EventScript_Goldenrod_Gym_2_Lose::
	.string "Você é para valer!$"

Johto_Goldenrod_Gym_EventScript_Goldenrod_Gym_2_After::
	.string "A estrada à frente é sua.$"

Johto_Goldenrod_Gym_EventScript_WHITNEY::
	lock
	faceplayer
	goto_if_set FLAG_BADGE03_GET, Johto_Goldenrod_Gym_EventScript_WHITNEY_Beaten
	callnative Saga_CountJohtoBadges
	goto_if_lt VAR_RESULT, 2, Johto_EventScript_NotYet
	msgbox Johto_Goldenrod_Gym_EventScript_WHITNEY_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_JOHTO_WHITNEY
	trainerbattle_no_intro TRAINER_JOHTO_WHITNEY, Johto_Goldenrod_Gym_EventScript_WHITNEY_Lose
	setflag FLAG_BADGE03_GET
	setflag FLAG_SAGA_JOHTO_GATE_GOLDENROD_N
	message Johto_Goldenrod_Gym_EventScript_WHITNEY_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_KANGASKHANITE
Johto_Goldenrod_Gym_EventScript_WHITNEY_Beaten::
	msgbox Johto_Goldenrod_Gym_EventScript_WHITNEY_After, MSGBOX_DEFAULT
	release
	end

Johto_Goldenrod_Gym_EventScript_WHITNEY_Intro::
	.string "Oi! Eu sou WHITNEY! Todo mundo gostava\n"
	.string "de POKéMON, então entrei na onda!\p"
	.string "POKéMON são fofos demais! E eu sou boa\n"
	.string "nisso!$"

Johto_Goldenrod_Gym_EventScript_WHITNEY_Lose::
	.string "Snif… Buáááá! Que maldade!$"

Johto_Goldenrod_Gym_EventScript_WHITNEY_After::
	.string "Eu não estou chorando! …ECRUTEAK fica\n"
	.string "ao norte. Diga ao MORTY que não estou\l"
	.string "chorando.$"

Johto_Goldenrod_Gym_EventScript_WHITNEY_Badge::
	.string "{PLAYER} recebeu a PLAINBADGE de\n"
	.string "WHITNEY!$"

