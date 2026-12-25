Johto_Ecruteak_Gym_MapScripts::
	.byte 0

Johto_Ecruteak_Gym_EventScript_Ecruteak_Gym_1::
	trainerbattle_single TRAINER_JOHTO_ECRUTEAK_GYM_1, Johto_Ecruteak_Gym_EventScript_Ecruteak_Gym_1_Intro, Johto_Ecruteak_Gym_EventScript_Ecruteak_Gym_1_Lose
	msgbox Johto_Ecruteak_Gym_EventScript_Ecruteak_Gym_1_After, MSGBOX_AUTOCLOSE
	end

Johto_Ecruteak_Gym_EventScript_Ecruteak_Gym_1_Intro::
	.string "O LÍDER está logo ali. Primeiro, eu!$"

Johto_Ecruteak_Gym_EventScript_Ecruteak_Gym_1_Lose::
	.string "Você é para valer!$"

Johto_Ecruteak_Gym_EventScript_Ecruteak_Gym_1_After::
	.string "A estrada à frente é sua.$"

Johto_Ecruteak_Gym_EventScript_Ecruteak_Gym_2::
	trainerbattle_single TRAINER_JOHTO_ECRUTEAK_GYM_2, Johto_Ecruteak_Gym_EventScript_Ecruteak_Gym_2_Intro, Johto_Ecruteak_Gym_EventScript_Ecruteak_Gym_2_Lose
	msgbox Johto_Ecruteak_Gym_EventScript_Ecruteak_Gym_2_After, MSGBOX_AUTOCLOSE
	end

Johto_Ecruteak_Gym_EventScript_Ecruteak_Gym_2_Intro::
	.string "O LÍDER está logo ali. Primeiro, eu!$"

Johto_Ecruteak_Gym_EventScript_Ecruteak_Gym_2_Lose::
	.string "Você é para valer!$"

Johto_Ecruteak_Gym_EventScript_Ecruteak_Gym_2_After::
	.string "A estrada à frente é sua.$"

Johto_Ecruteak_Gym_EventScript_MORTY::
	lock
	faceplayer
	goto_if_set FLAG_BADGE04_GET, Johto_Ecruteak_Gym_EventScript_MORTY_Beaten
	callnative Saga_CountJohtoBadges
	goto_if_lt VAR_RESULT, 3, Johto_EventScript_NotYet
	msgbox Johto_Ecruteak_Gym_EventScript_MORTY_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_JOHTO_MORTY
	trainerbattle_no_intro TRAINER_JOHTO_MORTY, Johto_Ecruteak_Gym_EventScript_MORTY_Lose
	setflag FLAG_BADGE04_GET
	setflag FLAG_SAGA_JOHTO_GATE_ECRUTEAK_W
	message Johto_Ecruteak_Gym_EventScript_MORTY_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_GENGARITE
Johto_Ecruteak_Gym_EventScript_MORTY_Beaten::
	msgbox Johto_Ecruteak_Gym_EventScript_MORTY_After, MSGBOX_DEFAULT
	release
	end

Johto_Ecruteak_Gym_EventScript_MORTY_Intro::
	.string "Que bom que veio.\p"
	.string "Aqui veneramos um pássaro arco-íris\n"
	.string "que espera por um TREINADOR\l"
	.string "verdadeiro.\p"
	.string "Quero ver se ele espera por você.$"

Johto_Ecruteak_Gym_EventScript_MORTY_Lose::
	.string "Ainda não sou bom o bastante…$"

Johto_Ecruteak_Gym_EventScript_MORTY_After::
	.string "Eu vi: você, no telhado da TIN TOWER.\n"
	.string "Complete as suas INSÍGNIAS.\p"
	.string "Siga pela estrada do oeste e depois\n"
	.string "pelo mar.$"

Johto_Ecruteak_Gym_EventScript_MORTY_Badge::
	.string "{PLAYER} recebeu a FOGBADGE de MORTY!$"

