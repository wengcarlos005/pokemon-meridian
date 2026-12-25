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
	cleartrainerflag TRAINER_ALOLA_LEADER_NANU
	trainerbattle_no_intro TRAINER_ALOLA_LEADER_NANU, Alola_Lanakila_Gym_EventScript_Leader_Lose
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
	.string "NANU: Ah, que preguiça. Tem certeza? A\n"
	.string "LIGA não vai fugir.\p"
	.string "Tá, tá. Mas depois eu volto a dormir.$"

Alola_Lanakila_Gym_EventScript_Leader_Lose::
	.string "NANU: Hm. Acordei.$"

Alola_Lanakila_Gym_EventScript_Leader_After::
	.string "NANU: Toma, a GRANDE PROVA DE ULA ULA.\n"
	.string "Com essa são oito. Sobe logo e fecha a\l"
	.string "porta, que entra vento.$"

Alola_Lanakila_Gym_EventScript_Leader_Badge::
	.string "{PLAYER} recebeu a INSÍGNIA ULA ULA de\n"
	.string "NANU!$"

