Kalos_Laverre_Gym_MapScripts::
	.byte 0

Kalos_Laverre_Gym_EventScript_T1::
	trainerbattle_single TRAINER_KALOS_LAVERRE_GYM_T1, Kalos_Laverre_Gym_EventScript_T1_Intro, Kalos_Laverre_Gym_EventScript_T1_Lose
	msgbox Kalos_Laverre_Gym_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Kalos_Laverre_Gym_EventScript_T1_Intro::
	.string "Vi você andando e pensei: é agora!$"

Kalos_Laverre_Gym_EventScript_T1_Lose::
	.string "Pensei errado.$"

Kalos_Laverre_Gym_EventScript_T1_After::
	.string "Eu penso rápido demais.$"

Kalos_Laverre_Gym_EventScript_T2::
	trainerbattle_single TRAINER_KALOS_LAVERRE_GYM_T2, Kalos_Laverre_Gym_EventScript_T2_Intro, Kalos_Laverre_Gym_EventScript_T2_Lose
	msgbox Kalos_Laverre_Gym_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Kalos_Laverre_Gym_EventScript_T2_Intro::
	.string "O meu time comeu bem hoje. Azar o seu!$"

Kalos_Laverre_Gym_EventScript_T2_Lose::
	.string "Comeram demais, eu acho.$"

Kalos_Laverre_Gym_EventScript_T2_After::
	.string "Barriga cheia não ganha batalha,\n"
	.string "aprendi.$"

Kalos_Laverre_Gym_EventScript_Leader::
	lock
	faceplayer
	goto_if_set FLAG_BADGE06_GET, Kalos_Laverre_Gym_EventScript_Leader_Beaten
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 5, Regions_EventScript_NotYet
	msgbox Kalos_Laverre_Gym_EventScript_Leader_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_KALOS_LEADER_VALERIE
	trainerbattle_no_intro TRAINER_KALOS_LEADER_VALERIE, Kalos_Laverre_Gym_EventScript_Leader_Lose
	setflag FLAG_BADGE06_GET
	message Kalos_Laverre_Gym_EventScript_Leader_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_MAWILITE
Kalos_Laverre_Gym_EventScript_Leader_Beaten::
	msgbox Kalos_Laverre_Gym_EventScript_Leader_After, MSGBOX_DEFAULT
	release
	end

Kalos_Laverre_Gym_EventScript_Leader_Intro::
	.string "VALERIE: Que as minhas asas de seda não\n"
	.string "o distraiam...\p"
	.string "Oh, já distraíram.$"

Kalos_Laverre_Gym_EventScript_Leader_Lose::
	.string "VALERIE: Que ponto delicado... e firme.$"

Kalos_Laverre_Gym_EventScript_Leader_After::
	.string "VALERIE: A INSÍGNIA FADA combina com\n"
	.string "tudo. A EQUIPE FLARE bloqueou a\l"
	.string "estrada para ANISTAR. O laboratório\l"
	.string "deles fica em LUMIOSE!$"

Kalos_Laverre_Gym_EventScript_Leader_Badge::
	.string "{PLAYER} recebeu a INSÍGNIA FADA de\n"
	.string "VALERIE!$"

