Johto_Mahogany_Gym_MapScripts::
	.byte 0

Johto_Mahogany_Gym_EventScript_Mahogany_Gym_1::
	trainerbattle_single TRAINER_JOHTO_MAHOGANY_GYM_1, Johto_Mahogany_Gym_EventScript_Mahogany_Gym_1_Intro, Johto_Mahogany_Gym_EventScript_Mahogany_Gym_1_Lose
	msgbox Johto_Mahogany_Gym_EventScript_Mahogany_Gym_1_After, MSGBOX_AUTOCLOSE
	end

Johto_Mahogany_Gym_EventScript_Mahogany_Gym_1_Intro::
	.string "O LÍDER está logo ali. Primeiro, eu!$"

Johto_Mahogany_Gym_EventScript_Mahogany_Gym_1_Lose::
	.string "Você é para valer!$"

Johto_Mahogany_Gym_EventScript_Mahogany_Gym_1_After::
	.string "A estrada à frente é sua.$"

Johto_Mahogany_Gym_EventScript_Mahogany_Gym_2::
	trainerbattle_single TRAINER_JOHTO_MAHOGANY_GYM_2, Johto_Mahogany_Gym_EventScript_Mahogany_Gym_2_Intro, Johto_Mahogany_Gym_EventScript_Mahogany_Gym_2_Lose
	msgbox Johto_Mahogany_Gym_EventScript_Mahogany_Gym_2_After, MSGBOX_AUTOCLOSE
	end

Johto_Mahogany_Gym_EventScript_Mahogany_Gym_2_Intro::
	.string "O LÍDER está logo ali. Primeiro, eu!$"

Johto_Mahogany_Gym_EventScript_Mahogany_Gym_2_Lose::
	.string "Você é para valer!$"

Johto_Mahogany_Gym_EventScript_Mahogany_Gym_2_After::
	.string "A estrada à frente é sua.$"

Johto_Mahogany_Gym_EventScript_PRYCE::
	lock
	faceplayer
	goto_if_set FLAG_BADGE07_GET, Johto_Mahogany_Gym_EventScript_PRYCE_Beaten
	callnative Saga_CountJohtoBadges
	goto_if_lt VAR_RESULT, 6, Johto_EventScript_NotYet
	msgbox Johto_Mahogany_Gym_EventScript_PRYCE_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_JOHTO_PRYCE
	trainerbattle_no_intro TRAINER_JOHTO_PRYCE, Johto_Mahogany_Gym_EventScript_PRYCE_Lose
	setflag FLAG_BADGE07_GET
	setflag FLAG_SAGA_JOHTO_GATE_MAHOGANY_E
	message Johto_Mahogany_Gym_EventScript_PRYCE_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_GLALITITE
Johto_Mahogany_Gym_EventScript_PRYCE_Beaten::
	msgbox Johto_Mahogany_Gym_EventScript_PRYCE_After, MSGBOX_DEFAULT
	release
	end

Johto_Mahogany_Gym_EventScript_PRYCE_Intro::
	.string "Vivo com POKéMON desde antes de você\n"
	.string "nascer.\p"
	.string "Eu, o TREINADOR do inverno, vou mostrar\n"
	.string "o que é experiência.$"

Johto_Mahogany_Gym_EventScript_PRYCE_Lose::
	.string "Ah, o seu talento me impressiona.$"

Johto_Mahogany_Gym_EventScript_PRYCE_After::
	.string "O lago chorou e eu não fiz nada.\n"
	.string "Obrigado por correr aonde eu não pude.$"

Johto_Mahogany_Gym_EventScript_PRYCE_Badge::
	.string "{PLAYER} recebeu a GLACIERBADGE de\n"
	.string "PRYCE!$"

