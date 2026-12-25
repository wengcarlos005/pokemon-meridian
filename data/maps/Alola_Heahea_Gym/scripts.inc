Alola_Heahea_Gym_MapScripts::
	.byte 0

Alola_Heahea_Gym_EventScript_T1::
	trainerbattle_single TRAINER_ALOLA_HEAHEA_GYM_T1, Alola_Heahea_Gym_EventScript_T1_Intro, Alola_Heahea_Gym_EventScript_T1_Lose
	msgbox Alola_Heahea_Gym_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Alola_Heahea_Gym_EventScript_T1_Intro::
	.string "Vi você andando e pensei: é agora!$"

Alola_Heahea_Gym_EventScript_T1_Lose::
	.string "Pensei errado.$"

Alola_Heahea_Gym_EventScript_T1_After::
	.string "Eu penso rápido demais.$"

Alola_Heahea_Gym_EventScript_T2::
	trainerbattle_single TRAINER_ALOLA_HEAHEA_GYM_T2, Alola_Heahea_Gym_EventScript_T2_Intro, Alola_Heahea_Gym_EventScript_T2_Lose
	msgbox Alola_Heahea_Gym_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Alola_Heahea_Gym_EventScript_T2_Intro::
	.string "Eu desenhei esta batalha antes dela\n"
	.string "acontecer!$"

Alola_Heahea_Gym_EventScript_T2_Lose::
	.string "No desenho eu ganhava.$"

Alola_Heahea_Gym_EventScript_T2_After::
	.string "Vou borrar o final.$"

Alola_Heahea_Gym_EventScript_Leader::
	lock
	faceplayer
	goto_if_set FLAG_BADGE02_GET, Alola_Heahea_Gym_EventScript_Leader_Beaten
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 1, Regions_EventScript_NotYet
	msgbox Alola_Heahea_Gym_EventScript_Leader_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_ALOLA_LEADER_LANA
	trainerbattle_no_intro TRAINER_ALOLA_LEADER_LANA, Alola_Heahea_Gym_EventScript_Leader_Lose
	setflag FLAG_BADGE02_GET
	setflag FLAG_ALOLA_GATE_ROTA5
	message Alola_Heahea_Gym_EventScript_Leader_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_SHARPEDONITE
Alola_Heahea_Gym_EventScript_Leader_Beaten::
	msgbox Alola_Heahea_Gym_EventScript_Leader_After, MSGBOX_DEFAULT
	release
	end

Alola_Heahea_Gym_EventScript_Leader_Intro::
	.string "LANA: Cuidado, há um KYOGRE vermelho\n"
	.string "atrás de você!\p"
	.string "...Mentira. Mas o ARAQUANID é de\n"
	.string "verdade.$"

Alola_Heahea_Gym_EventScript_Leader_Lose::
	.string "LANA: Fui pescada!$"

Alola_Heahea_Gym_EventScript_Leader_After::
	.string "LANA: O CARIMBO DO RIACHO. E é verdade:\n"
	.string "você luta lindamente.$"

Alola_Heahea_Gym_EventScript_Leader_Badge::
	.string "{PLAYER} recebeu a INSÍGNIA RIACHO de\n"
	.string "LANA!$"

