Unova_Opelucid_Gym_MapScripts::
	.byte 0

Unova_Opelucid_Gym_EventScript_T1::
	trainerbattle_single TRAINER_UNOVA_OPELUCID_GYM_T1, Unova_Opelucid_Gym_EventScript_T1_Intro, Unova_Opelucid_Gym_EventScript_T1_Lose
	msgbox Unova_Opelucid_Gym_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Unova_Opelucid_Gym_EventScript_T1_Intro::
	.string "Eu só batalho em dia bonito. Hoje está\n"
	.string "lindo!$"

Unova_Opelucid_Gym_EventScript_T1_Lose::
	.string "Ficou nublado de repente.$"

Unova_Opelucid_Gym_EventScript_T1_After::
	.string "Amanhã faz sol outra vez.$"

Unova_Opelucid_Gym_EventScript_T2::
	trainerbattle_single TRAINER_UNOVA_OPELUCID_GYM_T2, Unova_Opelucid_Gym_EventScript_T2_Intro, Unova_Opelucid_Gym_EventScript_T2_Lose
	msgbox Unova_Opelucid_Gym_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Unova_Opelucid_Gym_EventScript_T2_Intro::
	.string "Os meus pais não sabem que eu estou\n"
	.string "aqui.$"

Unova_Opelucid_Gym_EventScript_T2_Lose::
	.string "Eles vão saber agora...$"

Unova_Opelucid_Gym_EventScript_T2_After::
	.string "Não conta para eles, por favor!$"

Unova_Opelucid_Gym_EventScript_Leader::
	lock
	faceplayer
	goto_if_set FLAG_BADGE08_GET, Unova_Opelucid_Gym_EventScript_Leader_Beaten
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 7, Regions_EventScript_NotYet
	msgbox Unova_Opelucid_Gym_EventScript_Leader_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_UNOVA_LEADER_DRAYDEN
	trainerbattle_no_intro TRAINER_UNOVA_LEADER_DRAYDEN, Unova_Opelucid_Gym_EventScript_Leader_Lose
	setflag FLAG_BADGE08_GET
	setflag FLAG_UNOVA_GATE_ROTA10
	message Unova_Opelucid_Gym_EventScript_Leader_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_SALAMENCITE
Unova_Opelucid_Gym_EventScript_Leader_Beaten::
	msgbox Unova_Opelucid_Gym_EventScript_Leader_After, MSGBOX_DEFAULT
	release
	end

Unova_Opelucid_Gym_EventScript_Leader_Intro::
	.string "DRAYDEN: Ser humano e POKéMON, juntos,\n"
	.string "vão mais longe que os dragões das\l"
	.string "lendas.\p"
	.string "Mostre se isso é verdade!\p"
	.string "Aqui a luta é em dupla: dois contra dois!$"

Unova_Opelucid_Gym_EventScript_Leader_Lose::
	.string "DRAYDEN: Maravilhoso. Você me fez\n"
	.string "lembrar da juventude.$"

Unova_Opelucid_Gym_EventScript_Leader_After::
	.string "DRAYDEN: A INSÍGNIA DA LENDA! Ao norte\n"
	.string "fica a LIGA. A leste, o mar. Você merece\l"
	.string "os dois.$"

Unova_Opelucid_Gym_EventScript_Leader_Badge::
	.string "{PLAYER} recebeu a INSÍGNIA LENDA de\n"
	.string "DRAYDEN!$"

