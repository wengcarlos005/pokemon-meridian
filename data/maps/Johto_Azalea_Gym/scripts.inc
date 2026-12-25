Johto_Azalea_Gym_MapScripts::
	.byte 0

Johto_Azalea_Gym_EventScript_Azalea_Gym_1::
	trainerbattle_single TRAINER_JOHTO_AZALEA_GYM_1, Johto_Azalea_Gym_EventScript_Azalea_Gym_1_Intro, Johto_Azalea_Gym_EventScript_Azalea_Gym_1_Lose
	msgbox Johto_Azalea_Gym_EventScript_Azalea_Gym_1_After, MSGBOX_AUTOCLOSE
	end

Johto_Azalea_Gym_EventScript_Azalea_Gym_1_Intro::
	.string "O LÍDER está logo ali. Primeiro, eu!$"

Johto_Azalea_Gym_EventScript_Azalea_Gym_1_Lose::
	.string "Você é para valer!$"

Johto_Azalea_Gym_EventScript_Azalea_Gym_1_After::
	.string "A estrada à frente é sua.$"

Johto_Azalea_Gym_EventScript_Azalea_Gym_2::
	trainerbattle_single TRAINER_JOHTO_AZALEA_GYM_2, Johto_Azalea_Gym_EventScript_Azalea_Gym_2_Intro, Johto_Azalea_Gym_EventScript_Azalea_Gym_2_Lose
	msgbox Johto_Azalea_Gym_EventScript_Azalea_Gym_2_After, MSGBOX_AUTOCLOSE
	end

Johto_Azalea_Gym_EventScript_Azalea_Gym_2_Intro::
	.string "O LÍDER está logo ali. Primeiro, eu!$"

Johto_Azalea_Gym_EventScript_Azalea_Gym_2_Lose::
	.string "Você é para valer!$"

Johto_Azalea_Gym_EventScript_Azalea_Gym_2_After::
	.string "A estrada à frente é sua.$"

Johto_Azalea_Gym_EventScript_BUGSY::
	lock
	faceplayer
	goto_if_set FLAG_BADGE02_GET, Johto_Azalea_Gym_EventScript_BUGSY_Beaten
	callnative Saga_CountJohtoBadges
	goto_if_lt VAR_RESULT, 1, Johto_EventScript_NotYet
	msgbox Johto_Azalea_Gym_EventScript_BUGSY_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_JOHTO_BUGSY
	trainerbattle_no_intro TRAINER_JOHTO_BUGSY, Johto_Azalea_Gym_EventScript_BUGSY_Lose
	setflag FLAG_BADGE02_GET
	setflag FLAG_SAGA_JOHTO_GATE_AZALEA_W
	message Johto_Azalea_Gym_EventScript_BUGSY_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_SCIZORITE
Johto_Azalea_Gym_EventScript_BUGSY_Beaten::
	msgbox Johto_Azalea_Gym_EventScript_BUGSY_After, MSGBOX_DEFAULT
	release
	end

Johto_Azalea_Gym_EventScript_BUGSY_Intro::
	.string "Eu sou BUGSY! Ninguém conhece POKéMON\n"
	.string "inseto como eu.\p"
	.string "Minha pesquisa vai fazer de mim a maior\n"
	.string "autoridade. Venha, seja meus dados!$"

Johto_Azalea_Gym_EventScript_BUGSY_Lose::
	.string "Uau, incrível! Você entende de POKéMON!$"

Johto_Azalea_Gym_EventScript_BUGSY_After::
	.string "Os insetos da ILEX FOREST olham todos\n"
	.string "para o mesmo lado. Para o oeste. Para a\l"
	.string "torre.$"

Johto_Azalea_Gym_EventScript_BUGSY_Badge::
	.string "{PLAYER} recebeu a HIVEBADGE de BUGSY!$"

