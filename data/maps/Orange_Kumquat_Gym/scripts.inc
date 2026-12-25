Orange_Kumquat_Gym_MapScripts::
	.byte 0

Orange_Kumquat_Gym_EventScript_T1::
	trainerbattle_single TRAINER_ORANGE_KUMQUAT_GYM_T1, Orange_Kumquat_Gym_EventScript_T1_Intro, Orange_Kumquat_Gym_EventScript_T1_Lose
	msgbox Orange_Kumquat_Gym_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Orange_Kumquat_Gym_EventScript_T1_Intro::
	.string "O chão daqui treme quando alguém forte\n"
	.string "chega.$"

Orange_Kumquat_Gym_EventScript_T1_Lose::
	.string "Tremeu tudo!$"

Orange_Kumquat_Gym_EventScript_T1_After::
	.string "Ou será que era a minha perna?$"

Orange_Kumquat_Gym_EventScript_T2::
	trainerbattle_single TRAINER_ORANGE_KUMQUAT_GYM_T2, Orange_Kumquat_Gym_EventScript_T2_Intro, Orange_Kumquat_Gym_EventScript_T2_Lose
	msgbox Orange_Kumquat_Gym_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Orange_Kumquat_Gym_EventScript_T2_Intro::
	.string "Vi você andando e pensei: é agora!$"

Orange_Kumquat_Gym_EventScript_T2_Lose::
	.string "Pensei errado.$"

Orange_Kumquat_Gym_EventScript_T2_After::
	.string "Eu penso rápido demais.$"

Orange_Kumquat_Gym_EventScript_Leader::
	lock
	faceplayer
	goto_if_set FLAG_BADGE04_GET, Orange_Kumquat_Gym_EventScript_Leader_Beaten
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 3, Regions_EventScript_NotYet
	msgbox Orange_Kumquat_Gym_EventScript_Leader_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_ORANGE_LEADER_LUANA
	trainerbattle_no_intro TRAINER_ORANGE_LEADER_LUANA, Orange_Kumquat_Gym_EventScript_Leader_Lose
	setflag FLAG_BADGE04_GET
	setflag FLAG_ORANGE_GATE_PINKAN
	message Orange_Kumquat_Gym_EventScript_Leader_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_ALAKAZITE
Orange_Kumquat_Gym_EventScript_Leader_Beaten::
	msgbox Orange_Kumquat_Gym_EventScript_Leader_After, MSGBOX_DEFAULT
	release
	end

Orange_Kumquat_Gym_EventScript_Leader_Intro::
	.string "LUANA: Você me lembra tanto o meu\n"
	.string "filho...\p"
	.string "Mas aqui dentro eu não tenho pena de\n"
	.string "hóspede!\p"
	.string "Aqui a luta é em dupla: dois contra dois!$"

Orange_Kumquat_Gym_EventScript_Leader_Lose::
	.string "LUANA: Que sincronia! Vocês pensam\n"
	.string "juntos.$"

Orange_Kumquat_Gym_EventScript_Leader_After::
	.string "LUANA: As quatro INSÍGNIAS são suas.\n"
	.string "Descanse esta noite. DRAKE não\l"
	.string "descansa nunca.$"

Orange_Kumquat_Gym_EventScript_Leader_Badge::
	.string "{PLAYER} recebeu a INSÍGNIA ESTRELA DE\n"
	.string "JADE de LUANA!$"

