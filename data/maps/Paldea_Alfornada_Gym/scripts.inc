Paldea_Alfornada_Gym_MapScripts::
	.byte 0

Paldea_Alfornada_Gym_EventScript_T1::
	trainerbattle_single TRAINER_PALDEA_ALFORNADA_GYM_T1, Paldea_Alfornada_Gym_EventScript_T1_Intro, Paldea_Alfornada_Gym_EventScript_T1_Lose
	msgbox Paldea_Alfornada_Gym_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Paldea_Alfornada_Gym_EventScript_T1_Intro::
	.string "A minha avó me ensinou esse golpe!$"

Paldea_Alfornada_Gym_EventScript_T1_Lose::
	.string "Ela vai ficar sabendo disso.$"

Paldea_Alfornada_Gym_EventScript_T1_After::
	.string "Ela pediu para você visitar um dia.$"

Paldea_Alfornada_Gym_EventScript_T2::
	trainerbattle_single TRAINER_PALDEA_ALFORNADA_GYM_T2, Paldea_Alfornada_Gym_EventScript_T2_Intro, Paldea_Alfornada_Gym_EventScript_T2_Lose
	msgbox Paldea_Alfornada_Gym_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Paldea_Alfornada_Gym_EventScript_T2_Intro::
	.string "O meu parceiro veio de muito longe,\n"
	.string "sabia?$"

Paldea_Alfornada_Gym_EventScript_T2_Lose::
	.string "Ele estranhou o clima.$"

Paldea_Alfornada_Gym_EventScript_T2_After::
	.string "Um dia volto com ele para a terra dele.$"

Paldea_Alfornada_Gym_EventScript_Leader::
	lock
	faceplayer
	goto_if_set FLAG_BADGE07_GET, Paldea_Alfornada_Gym_EventScript_Leader_Beaten
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 6, Regions_EventScript_NotYet
	msgbox Paldea_Alfornada_Gym_EventScript_Leader_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_PALDEA_LEADER_TULIP
	trainerbattle_no_intro TRAINER_PALDEA_LEADER_TULIP, Paldea_Alfornada_Gym_EventScript_Leader_Lose
	setflag FLAG_BADGE07_GET
	message Paldea_Alfornada_Gym_EventScript_Leader_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_GARDEVOIRITE
Paldea_Alfornada_Gym_EventScript_Leader_Beaten::
	msgbox Paldea_Alfornada_Gym_EventScript_Leader_After, MSGBOX_DEFAULT
	release
	end

Paldea_Alfornada_Gym_EventScript_Leader_Intro::
	.string "TULIP: Postura, respiração, foco. A\n"
	.string "beleza é treino.\p"
	.string "E eu treino MUITO.$"

Paldea_Alfornada_Gym_EventScript_Leader_Lose::
	.string "TULIP: Impecável. Nem um fio fora do\n"
	.string "lugar.$"

Paldea_Alfornada_Gym_EventScript_Leader_After::
	.string "TULIP: A INSÍGNIA PSÍQUICA. Falta só a\n"
	.string "do GRUSHA. Ele mudou o GINÁSIO para\l"
	.string "MESAGOZA neste inverno. Hidrate-se.$"

Paldea_Alfornada_Gym_EventScript_Leader_Badge::
	.string "{PLAYER} recebeu a INSÍGNIA PSÍQUICA\n"
	.string "de TULIP!$"

