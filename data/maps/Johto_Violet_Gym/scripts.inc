Johto_Violet_Gym_MapScripts::
	.byte 0

Johto_Violet_Gym_EventScript_Violet_Gym_1::
	trainerbattle_single TRAINER_JOHTO_VIOLET_GYM_1, Johto_Violet_Gym_EventScript_Violet_Gym_1_Intro, Johto_Violet_Gym_EventScript_Violet_Gym_1_Lose
	msgbox Johto_Violet_Gym_EventScript_Violet_Gym_1_After, MSGBOX_AUTOCLOSE
	end

Johto_Violet_Gym_EventScript_Violet_Gym_1_Intro::
	.string "O LÍDER está logo ali. Primeiro, eu!$"

Johto_Violet_Gym_EventScript_Violet_Gym_1_Lose::
	.string "Você é para valer!$"

Johto_Violet_Gym_EventScript_Violet_Gym_1_After::
	.string "A estrada à frente é sua.$"

Johto_Violet_Gym_EventScript_Violet_Gym_2::
	trainerbattle_single TRAINER_JOHTO_VIOLET_GYM_2, Johto_Violet_Gym_EventScript_Violet_Gym_2_Intro, Johto_Violet_Gym_EventScript_Violet_Gym_2_Lose
	msgbox Johto_Violet_Gym_EventScript_Violet_Gym_2_After, MSGBOX_AUTOCLOSE
	end

Johto_Violet_Gym_EventScript_Violet_Gym_2_Intro::
	.string "O LÍDER está logo ali. Primeiro, eu!$"

Johto_Violet_Gym_EventScript_Violet_Gym_2_Lose::
	.string "Você é para valer!$"

Johto_Violet_Gym_EventScript_Violet_Gym_2_After::
	.string "A estrada à frente é sua.$"

Johto_Violet_Gym_EventScript_FALKNER::
	lock
	faceplayer
	goto_if_set FLAG_BADGE01_GET, Johto_Violet_Gym_EventScript_FALKNER_Beaten
	msgbox Johto_Violet_Gym_EventScript_FALKNER_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_JOHTO_FALKNER
	trainerbattle_no_intro TRAINER_JOHTO_FALKNER, Johto_Violet_Gym_EventScript_FALKNER_Lose
	setflag FLAG_BADGE01_GET
	setflag FLAG_SAGA_JOHTO_GATE_VIOLET_W
	message Johto_Violet_Gym_EventScript_FALKNER_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_PIDGEOTITE
Johto_Violet_Gym_EventScript_FALKNER_Beaten::
	msgbox Johto_Violet_Gym_EventScript_FALKNER_After, MSGBOX_DEFAULT
	release
	end

Johto_Violet_Gym_EventScript_FALKNER_Intro::
	.string "Eu sou FALKNER, do GINÁSIO de VIOLET\n"
	.string "CITY!\p"
	.string "Dizem que um choque corta as asas de\n"
	.string "qualquer pássaro. Não admito esse\l"
	.string "insulto!$"

Johto_Violet_Gym_EventScript_FALKNER_Lose::
	.string "Os pássaros queridos do meu pai… no\n"
	.string "chão?$"

Johto_Violet_Gym_EventScript_FALKNER_After::
	.string "O vento mudou quando você chegou. A\n"
	.string "oeste fica a ROTA 33. Vá com elegância.$"

Johto_Violet_Gym_EventScript_FALKNER_Badge::
	.string "{PLAYER} recebeu a ZEPHYRBADGE de\n"
	.string "FALKNER!$"

