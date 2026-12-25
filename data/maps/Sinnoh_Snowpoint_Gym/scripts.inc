Sinnoh_Snowpoint_Gym_MapScripts::
	.byte 0

Sinnoh_Snowpoint_Gym_EventScript_T1::
	trainerbattle_single TRAINER_SINNOH_SNOWPOINT_GYM_T1, Sinnoh_Snowpoint_Gym_EventScript_T1_Intro, Sinnoh_Snowpoint_Gym_EventScript_T1_Lose
	msgbox Sinnoh_Snowpoint_Gym_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Snowpoint_Gym_EventScript_T1_Intro::
	.string "Shhh! Tem um POKéMON raro por aqui.$"

Sinnoh_Snowpoint_Gym_EventScript_T1_Lose::
	.string "Assustei todo mundo com o meu grito.$"

Sinnoh_Snowpoint_Gym_EventScript_T1_After::
	.string "Se você ouvir um barulhinho, é ele!$"

Sinnoh_Snowpoint_Gym_EventScript_T2::
	trainerbattle_single TRAINER_SINNOH_SNOWPOINT_GYM_T2, Sinnoh_Snowpoint_Gym_EventScript_T2_Intro, Sinnoh_Snowpoint_Gym_EventScript_T2_Lose
	msgbox Sinnoh_Snowpoint_Gym_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Snowpoint_Gym_EventScript_T2_Intro::
	.string "O meu time é pequeno, mas é família.$"

Sinnoh_Snowpoint_Gym_EventScript_T2_Lose::
	.string "A família precisa de descanso.$"

Sinnoh_Snowpoint_Gym_EventScript_T2_After::
	.string "Ninguém fica para trás. Nunca.$"

Sinnoh_Snowpoint_Gym_EventScript_Leader::
	lock
	faceplayer
	goto_if_set FLAG_BADGE07_GET, Sinnoh_Snowpoint_Gym_EventScript_Leader_Beaten
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 6, Regions_EventScript_NotYet
	msgbox Sinnoh_Snowpoint_Gym_EventScript_Leader_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_SINNOH_LEADER_CANDICE
	trainerbattle_no_intro TRAINER_SINNOH_LEADER_CANDICE, Sinnoh_Snowpoint_Gym_EventScript_Leader_Lose
	setflag FLAG_BADGE07_GET
	setflag FLAG_SINNOH_GATE_ROTA222
	message Sinnoh_Snowpoint_Gym_EventScript_Leader_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_GLALITITE
Sinnoh_Snowpoint_Gym_EventScript_Leader_Beaten::
	msgbox Sinnoh_Snowpoint_Gym_EventScript_Leader_After, MSGBOX_DEFAULT
	release
	end

Sinnoh_Snowpoint_Gym_EventScript_Leader_Intro::
	.string "CANDICE: Ohô! Você quer lutar comigo? O\n"
	.string "segredo de POKéMON, moda, amor... é\l"
	.string "FOCO!\p"
	.string "Eu vou mostrar!\p"
	.string "Aqui a luta é em dupla: dois contra dois!$"

Sinnoh_Snowpoint_Gym_EventScript_Leader_Lose::
	.string "CANDICE: Uau! O seu foco é maior que o\n"
	.string "meu!$"

Sinnoh_Snowpoint_Gym_EventScript_Leader_After::
	.string "CANDICE: A INSÍGNIA DO GELO é sua! O\n"
	.string "VOLKNER anda triste. Dê uma luta boa\l"
	.string "para ele, tá?$"

Sinnoh_Snowpoint_Gym_EventScript_Leader_Badge::
	.string "{PLAYER} recebeu a INSÍGNIA GELO de\n"
	.string "CANDICE!$"

