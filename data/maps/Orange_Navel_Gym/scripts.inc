Orange_Navel_Gym_MapScripts::
	.byte 0

Orange_Navel_Gym_EventScript_T1::
	trainerbattle_single TRAINER_ORANGE_NAVEL_GYM_T1, Orange_Navel_Gym_EventScript_T1_Intro, Orange_Navel_Gym_EventScript_T1_Lose
	msgbox Orange_Navel_Gym_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Orange_Navel_Gym_EventScript_T1_Intro::
	.string "Isso no seu cinto é uma POKé BALL ou\n"
	.string "está feliz em me ver?$"

Orange_Navel_Gym_EventScript_T1_Lose::
	.string "Era uma POKé BALL. Seis.$"

Orange_Navel_Gym_EventScript_T1_After::
	.string "Eu devia contar antes de falar.$"

Orange_Navel_Gym_EventScript_T2::
	trainerbattle_single TRAINER_ORANGE_NAVEL_GYM_T2, Orange_Navel_Gym_EventScript_T2_Intro, Orange_Navel_Gym_EventScript_T2_Lose
	msgbox Orange_Navel_Gym_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Orange_Navel_Gym_EventScript_T2_Intro::
	.string "Eu sigo os treinadores fortes por aí.$"

Orange_Navel_Gym_EventScript_T2_Lose::
	.string "Achei quem eu procurava!$"

Orange_Navel_Gym_EventScript_T2_After::
	.string "Vou seguir você de longe. Bem de longe.$"

Orange_Navel_Gym_EventScript_Leader::
	lock
	faceplayer
	goto_if_set FLAG_BADGE02_GET, Orange_Navel_Gym_EventScript_Leader_Beaten
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 1, Regions_EventScript_NotYet
	msgbox Orange_Navel_Gym_EventScript_Leader_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_ORANGE_LEADER_DANNY
	trainerbattle_no_intro TRAINER_ORANGE_LEADER_DANNY, Orange_Navel_Gym_EventScript_Leader_Lose
	setflag FLAG_BADGE02_GET
	setflag FLAG_ORANGE_GATE_MANDARIN
	message Orange_Navel_Gym_EventScript_Leader_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_AERODACTYLITE
Orange_Navel_Gym_EventScript_Leader_Beaten::
	msgbox Orange_Navel_Gym_EventScript_Leader_After, MSGBOX_DEFAULT
	release
	end

Orange_Navel_Gym_EventScript_Leader_Intro::
	.string "DANNY: Se você chegou até aqui a pé, já\n"
	.string "tem o meu respeito.\p"
	.string "Falta ter a minha INSÍGNIA!$"

Orange_Navel_Gym_EventScript_Leader_Lose::
	.string "DANNY: Ha! Fazia tempo que eu não\n"
	.string "escorregava assim.$"

Orange_Navel_Gym_EventScript_Leader_After::
	.string "DANNY: O que vale é a subida. Boa sorte\n"
	.string "com o RUDY, e leve sapato de dança!$"

Orange_Navel_Gym_EventScript_Leader_Badge::
	.string "{PLAYER} recebeu a INSÍGNIA OLHO DO\n"
	.string "MAR de DANNY!$"

