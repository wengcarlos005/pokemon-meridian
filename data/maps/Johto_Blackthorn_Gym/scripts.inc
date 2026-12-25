Johto_Blackthorn_Gym_MapScripts::
	.byte 0

Johto_Blackthorn_Gym_EventScript_Blackthorn_Gym_1::
	trainerbattle_single TRAINER_JOHTO_BLACKTHORN_GYM_1, Johto_Blackthorn_Gym_EventScript_Blackthorn_Gym_1_Intro, Johto_Blackthorn_Gym_EventScript_Blackthorn_Gym_1_Lose
	msgbox Johto_Blackthorn_Gym_EventScript_Blackthorn_Gym_1_After, MSGBOX_AUTOCLOSE
	end

Johto_Blackthorn_Gym_EventScript_Blackthorn_Gym_1_Intro::
	.string "O LÍDER está logo ali. Primeiro, eu!$"

Johto_Blackthorn_Gym_EventScript_Blackthorn_Gym_1_Lose::
	.string "Você é para valer!$"

Johto_Blackthorn_Gym_EventScript_Blackthorn_Gym_1_After::
	.string "A estrada à frente é sua.$"

Johto_Blackthorn_Gym_EventScript_Blackthorn_Gym_2::
	trainerbattle_single TRAINER_JOHTO_BLACKTHORN_GYM_2, Johto_Blackthorn_Gym_EventScript_Blackthorn_Gym_2_Intro, Johto_Blackthorn_Gym_EventScript_Blackthorn_Gym_2_Lose
	msgbox Johto_Blackthorn_Gym_EventScript_Blackthorn_Gym_2_After, MSGBOX_AUTOCLOSE
	end

Johto_Blackthorn_Gym_EventScript_Blackthorn_Gym_2_Intro::
	.string "O LÍDER está logo ali. Primeiro, eu!$"

Johto_Blackthorn_Gym_EventScript_Blackthorn_Gym_2_Lose::
	.string "Você é para valer!$"

Johto_Blackthorn_Gym_EventScript_Blackthorn_Gym_2_After::
	.string "A estrada à frente é sua.$"

Johto_Blackthorn_Gym_EventScript_CLAIR::
	lock
	faceplayer
	goto_if_set FLAG_BADGE08_GET, Johto_Blackthorn_Gym_EventScript_CLAIR_Beaten
	callnative Saga_CountJohtoBadges
	goto_if_lt VAR_RESULT, 7, Johto_EventScript_NotYet
	msgbox Johto_Blackthorn_Gym_EventScript_CLAIR_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_JOHTO_CLAIR
	trainerbattle_no_intro TRAINER_JOHTO_CLAIR, Johto_Blackthorn_Gym_EventScript_CLAIR_Lose
	setflag FLAG_BADGE08_GET
	setflag FLAG_SAGA_JOHTO_GATE_NEWBARK_E
	message Johto_Blackthorn_Gym_EventScript_CLAIR_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_DRAGONINITE
Johto_Blackthorn_Gym_EventScript_CLAIR_Beaten::
	msgbox Johto_Blackthorn_Gym_EventScript_CLAIR_After, MSGBOX_DEFAULT
	release
	end

Johto_Blackthorn_Gym_EventScript_CLAIR_Intro::
	.string "Eu sou CLAIR, a melhor mestra de\n"
	.string "dragões do mundo.\p"
	.string "Ainda quer me enfrentar? Muito bem. Sem\n"
	.string "dó!$"

Johto_Blackthorn_Gym_EventScript_CLAIR_Lose::
	.string "Eu perdi? Não acredito. Deve haver\n"
	.string "algum engano…$"

Johto_Blackthorn_Gym_EventScript_CLAIR_After::
	.string "…Está bem. Você mereceu. Meu primo\n"
	.string "LANCE espera no fim da SILVER PATH, a\l"
	.string "leste de NEW BARK.$"

Johto_Blackthorn_Gym_EventScript_CLAIR_Badge::
	.string "{PLAYER} recebeu a RISINGBADGE de\n"
	.string "CLAIR!$"

