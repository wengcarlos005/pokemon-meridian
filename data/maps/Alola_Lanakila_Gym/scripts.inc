Alola_Lanakila_Gym_MapScripts::
	.byte 0

Alola_Lanakila_Gym_EventScript_T1::
	trainerbattle_single TRAINER_ALOLA_LANAKILA_GYM_T1, Alola_Lanakila_Gym_EventScript_T1_Intro, Alola_Lanakila_Gym_EventScript_T1_Lose
	msgbox Alola_Lanakila_Gym_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Alola_Lanakila_Gym_EventScript_T1_Intro::
	.string "Esta trilha só tem gente forte.$"

Alola_Lanakila_Gym_EventScript_T1_Lose::
	.string "E você é uma delas.$"

Alola_Lanakila_Gym_EventScript_T1_After::
	.string "Depois daqui fica ainda mais difícil.$"

Alola_Lanakila_Gym_EventScript_T2::
	trainerbattle_single TRAINER_ALOLA_LANAKILA_GYM_T2, Alola_Lanakila_Gym_EventScript_T2_Intro, Alola_Lanakila_Gym_EventScript_T2_Lose
	msgbox Alola_Lanakila_Gym_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Alola_Lanakila_Gym_EventScript_T2_Intro::
	.string "Eu só batalho em dia bonito. Hoje está\n"
	.string "lindo!$"

Alola_Lanakila_Gym_EventScript_T2_Lose::
	.string "Ficou nublado de repente.$"

Alola_Lanakila_Gym_EventScript_T2_After::
	.string "Amanhã faz sol outra vez.$"

Alola_Lanakila_Gym_EventScript_Leader::
	lock
	faceplayer
	goto_if_set FLAG_BADGE08_GET, Alola_Lanakila_Gym_EventScript_Leader_Beaten
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 7, Regions_EventScript_NotYet
	msgbox Alola_Lanakila_Gym_EventScript_Leader_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_ALOLA_LEADER_MINA
	trainerbattle_no_intro TRAINER_ALOLA_LEADER_MINA, Alola_Lanakila_Gym_EventScript_Leader_Lose
	setflag FLAG_BADGE08_GET
	setflag FLAG_ALOLA_GATE_ROTA15
	message Alola_Lanakila_Gym_EventScript_Leader_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_ABSOLITE
Alola_Lanakila_Gym_EventScript_Leader_Beaten::
	msgbox Alola_Lanakila_Gym_EventScript_Leader_After, MSGBOX_DEFAULT
	release
	end

Alola_Lanakila_Gym_EventScript_Leader_Intro::
	.string "MINA: Ah, oi. Eu sou a MINA. Pinto\n"
	.string "quadros e sou CAPITÃ.\p"
	.string "Eu nunca preparei uma prova. Então a\n"
	.string "prova é: me dê uma cor que eu não\l"
	.string "conheço.$"

Alola_Lanakila_Gym_EventScript_Leader_Lose::
	.string "MINA: Que cor é essa? Eu quero essa cor!$"

Alola_Lanakila_Gym_EventScript_Leader_After::
	.string "MINA: Vou chamar de: cor da sua vitória.\n"
	.string "É a oitava marca. A LIGA fica no topo,\l"
	.string "quentinha por dentro.$"

Alola_Lanakila_Gym_EventScript_Leader_Badge::
	.string "{PLAYER} recebeu a INSÍGNIA PONI FADA\n"
	.string "de MINA!$"

