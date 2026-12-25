Johto_Olivine_Gym_MapScripts::
	.byte 0

Johto_Olivine_Gym_EventScript_Olivine_Gym_1::
	trainerbattle_single TRAINER_JOHTO_OLIVINE_GYM_1, Johto_Olivine_Gym_EventScript_Olivine_Gym_1_Intro, Johto_Olivine_Gym_EventScript_Olivine_Gym_1_Lose
	msgbox Johto_Olivine_Gym_EventScript_Olivine_Gym_1_After, MSGBOX_AUTOCLOSE
	end

Johto_Olivine_Gym_EventScript_Olivine_Gym_1_Intro::
	.string "O LÍDER está logo ali. Primeiro, eu!$"

Johto_Olivine_Gym_EventScript_Olivine_Gym_1_Lose::
	.string "Você é para valer!$"

Johto_Olivine_Gym_EventScript_Olivine_Gym_1_After::
	.string "A estrada à frente é sua.$"

Johto_Olivine_Gym_EventScript_Olivine_Gym_2::
	trainerbattle_single TRAINER_JOHTO_OLIVINE_GYM_2, Johto_Olivine_Gym_EventScript_Olivine_Gym_2_Intro, Johto_Olivine_Gym_EventScript_Olivine_Gym_2_Lose
	msgbox Johto_Olivine_Gym_EventScript_Olivine_Gym_2_After, MSGBOX_AUTOCLOSE
	end

Johto_Olivine_Gym_EventScript_Olivine_Gym_2_Intro::
	.string "O LÍDER está logo ali. Primeiro, eu!$"

Johto_Olivine_Gym_EventScript_Olivine_Gym_2_Lose::
	.string "Você é para valer!$"

Johto_Olivine_Gym_EventScript_Olivine_Gym_2_After::
	.string "A estrada à frente é sua.$"

Johto_Olivine_Gym_EventScript_JASMINE::
	lock
	faceplayer
	goto_if_set FLAG_BADGE06_GET, Johto_Olivine_Gym_EventScript_JASMINE_Beaten
	callnative Saga_CountJohtoBadges
	goto_if_lt VAR_RESULT, 5, Johto_EventScript_NotYet
	msgbox Johto_Olivine_Gym_EventScript_JASMINE_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_JOHTO_JASMINE
	trainerbattle_no_intro TRAINER_JOHTO_JASMINE, Johto_Olivine_Gym_EventScript_JASMINE_Lose
	setflag FLAG_BADGE06_GET
	setflag FLAG_SAGA_JOHTO_GATE_ECRUTEAK_E
	message Johto_Olivine_Gym_EventScript_JASMINE_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_STEELIXITE
Johto_Olivine_Gym_EventScript_JASMINE_Beaten::
	msgbox Johto_Olivine_Gym_EventScript_JASMINE_After, MSGBOX_DEFAULT
	release
	end

Johto_Olivine_Gym_EventScript_JASMINE_Intro::
	.string "…Eu sou JASMINE. Uso o tipo aço. Clang!\p"
	.string "A luz do nosso farol nunca se apaga. Eu\n"
	.string "também não.$"

Johto_Olivine_Gym_EventScript_JASMINE_Lose::
	.string "…Você me supera em talento e em\n"
	.string "gentileza.$"

Johto_Olivine_Gym_EventScript_JASMINE_After::
	.string "Hum… Não sei bem como dizer isto, mas\n"
	.string "boa sorte. A leste de ECRUTEAK…$"

Johto_Olivine_Gym_EventScript_JASMINE_Badge::
	.string "{PLAYER} recebeu a MINERALBADGE de\n"
	.string "JASMINE!$"

