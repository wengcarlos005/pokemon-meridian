Paldea_Mesagoza_Gym_MapScripts::
	.byte 0

Paldea_Mesagoza_Gym_EventScript_T1::
	trainerbattle_single TRAINER_PALDEA_MESAGOZA_GYM_T1, Paldea_Mesagoza_Gym_EventScript_T1_Intro, Paldea_Mesagoza_Gym_EventScript_T1_Lose
	msgbox Paldea_Mesagoza_Gym_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Paldea_Mesagoza_Gym_EventScript_T1_Intro::
	.string "Peguei o ônibus errado e vim parar aqui.$"

Paldea_Mesagoza_Gym_EventScript_T1_Lose::
	.string "Hoje nada dá certo.$"

Paldea_Mesagoza_Gym_EventScript_T1_After::
	.string "Pelo menos a paisagem é linda.$"

Paldea_Mesagoza_Gym_EventScript_T2::
	trainerbattle_single TRAINER_PALDEA_MESAGOZA_GYM_T2, Paldea_Mesagoza_Gym_EventScript_T2_Intro, Paldea_Mesagoza_Gym_EventScript_T2_Lose
	msgbox Paldea_Mesagoza_Gym_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Paldea_Mesagoza_Gym_EventScript_T2_Intro::
	.string "Eu desenhei esta batalha antes dela\n"
	.string "acontecer!$"

Paldea_Mesagoza_Gym_EventScript_T2_Lose::
	.string "No desenho eu ganhava.$"

Paldea_Mesagoza_Gym_EventScript_T2_After::
	.string "Vou borrar o final.$"

Paldea_Mesagoza_Gym_EventScript_Leader::
	lock
	faceplayer
	goto_if_set FLAG_BADGE08_GET, Paldea_Mesagoza_Gym_EventScript_Leader_Beaten
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 7, Regions_EventScript_NotYet
	msgbox Paldea_Mesagoza_Gym_EventScript_Leader_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_PALDEA_LEADER_GRUSHA
	trainerbattle_no_intro TRAINER_PALDEA_LEADER_GRUSHA, Paldea_Mesagoza_Gym_EventScript_Leader_Lose
	setflag FLAG_BADGE08_GET
	setflag FLAG_PALDEA_GATE_CRATERA
	message Paldea_Mesagoza_Gym_EventScript_Leader_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_GLALITITE
Paldea_Mesagoza_Gym_EventScript_Leader_Beaten::
	msgbox Paldea_Mesagoza_Gym_EventScript_Leader_After, MSGBOX_DEFAULT
	release
	end

Paldea_Mesagoza_Gym_EventScript_Leader_Intro::
	.string "GRUSHA: Eu fazia snowboard. Caí. Agora\n"
	.string "faço os outros caírem.\p"
	.string "Não espere calor de mim.$"

Paldea_Mesagoza_Gym_EventScript_Leader_Lose::
	.string "GRUSHA: ...Derreteu. Que droga.$"

Paldea_Mesagoza_Gym_EventScript_Leader_After::
	.string "GRUSHA: A INSÍGNIA GELO. São oito. A\n"
	.string "CRATERA abriu para você. Leve um\l"
	.string "cachecol.$"

Paldea_Mesagoza_Gym_EventScript_Leader_Badge::
	.string "{PLAYER} recebeu a INSÍGNIA GELO de\n"
	.string "GRUSHA!$"

