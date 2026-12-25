Alola_Tapu_Gym_MapScripts::
	.byte 0

Alola_Tapu_Gym_EventScript_T1::
	trainerbattle_single TRAINER_ALOLA_TAPU_GYM_T1, Alola_Tapu_Gym_EventScript_T1_Intro, Alola_Tapu_Gym_EventScript_T1_Lose
	msgbox Alola_Tapu_Gym_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Alola_Tapu_Gym_EventScript_T1_Intro::
	.string "Meus POKéMON estavam com saudade de\n"
	.string "batalha.$"

Alola_Tapu_Gym_EventScript_T1_Lose::
	.string "Agora estão com saudade da cama.$"

Alola_Tapu_Gym_EventScript_T1_After::
	.string "Eles gostaram de você. Eu também.$"

Alola_Tapu_Gym_EventScript_T2::
	trainerbattle_single TRAINER_ALOLA_TAPU_GYM_T2, Alola_Tapu_Gym_EventScript_T2_Intro, Alola_Tapu_Gym_EventScript_T2_Lose
	msgbox Alola_Tapu_Gym_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Alola_Tapu_Gym_EventScript_T2_Intro::
	.string "Rápido, antes que comece a chover!$"

Alola_Tapu_Gym_EventScript_T2_Lose::
	.string "Choveu em cima de mim.$"

Alola_Tapu_Gym_EventScript_T2_After::
	.string "Eu devia ter trazido um guarda-chuva.$"

Alola_Tapu_Gym_EventScript_Leader::
	lock
	faceplayer
	goto_if_set FLAG_BADGE06_GET, Alola_Tapu_Gym_EventScript_Leader_Beaten
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 5, Regions_EventScript_NotYet
	msgbox Alola_Tapu_Gym_EventScript_Leader_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_ALOLA_LEADER_ACEROLA
	trainerbattle_no_intro TRAINER_ALOLA_LEADER_ACEROLA, Alola_Tapu_Gym_EventScript_Leader_Lose
	setflag FLAG_BADGE06_GET
	setflag FLAG_ALOLA_GATE_ROTA17
	message Alola_Tapu_Gym_EventScript_Leader_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_BANETTITE
Alola_Tapu_Gym_EventScript_Leader_Beaten::
	msgbox Alola_Tapu_Gym_EventScript_Leader_After, MSGBOX_DEFAULT
	release
	end

Alola_Tapu_Gym_EventScript_Leader_Intro::
	.string "ACEROLA: Bu! Você nem piscou? Que\n"
	.string "coragem!\p"
	.string "Então a princesa ACEROLA vai brincar a\n"
	.string "sério!$"

Alola_Tapu_Gym_EventScript_Leader_Lose::
	.string "ACEROLA: Bu... hu... hu.$"

Alola_Tapu_Gym_EventScript_Leader_After::
	.string "ACEROLA: O CARIMBO FANTASMA! A EQUIPE\n"
	.string "SKULL toma conta da vila PO. O chefe\l"
	.string "deles não é mau. Só está perdido.$"

Alola_Tapu_Gym_EventScript_Leader_Badge::
	.string "{PLAYER} recebeu a INSÍGNIA FANTASMA\n"
	.string "de ACEROLA!$"

