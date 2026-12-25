Alola_Konikoni_Gym_MapScripts::
	.byte 0

Alola_Konikoni_Gym_EventScript_T1::
	trainerbattle_single TRAINER_ALOLA_KONIKONI_GYM_T1, Alola_Konikoni_Gym_EventScript_T1_Intro, Alola_Konikoni_Gym_EventScript_T1_Lose
	msgbox Alola_Konikoni_Gym_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Alola_Konikoni_Gym_EventScript_T1_Intro::
	.string "Dizem que uma lenda dorme nesta região.$"

Alola_Konikoni_Gym_EventScript_T1_Lose::
	.string "Quem dormiu no ponto fui eu.$"

Alola_Konikoni_Gym_EventScript_T1_After::
	.string "Se ela acordar, eu quero estar perto.$"

Alola_Konikoni_Gym_EventScript_T2::
	trainerbattle_single TRAINER_ALOLA_KONIKONI_GYM_T2, Alola_Konikoni_Gym_EventScript_T2_Intro, Alola_Konikoni_Gym_EventScript_T2_Lose
	msgbox Alola_Konikoni_Gym_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Alola_Konikoni_Gym_EventScript_T2_Intro::
	.string "Você tem INSÍGNIAS? Então serve!$"

Alola_Konikoni_Gym_EventScript_T2_Lose::
	.string "Agora eu sei como você as ganhou.$"

Alola_Konikoni_Gym_EventScript_T2_After::
	.string "Vou atrás das minhas também.$"

Alola_Konikoni_Gym_EventScript_Leader::
	lock
	faceplayer
	goto_if_set FLAG_BADGE04_GET, Alola_Konikoni_Gym_EventScript_Leader_Beaten
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 3, Regions_EventScript_NotYet
	msgbox Alola_Konikoni_Gym_EventScript_Leader_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_ALOLA_LEADER_OLIVIA
	trainerbattle_no_intro TRAINER_ALOLA_LEADER_OLIVIA, Alola_Konikoni_Gym_EventScript_Leader_Lose
	setflag FLAG_BADGE04_GET
	setflag FLAG_ALOLA_GATE_ROTA10
	message Alola_Konikoni_Gym_EventScript_Leader_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_DIANCITE
Alola_Konikoni_Gym_EventScript_Leader_Beaten::
	msgbox Alola_Konikoni_Gym_EventScript_Leader_After, MSGBOX_DEFAULT
	release
	end

Alola_Konikoni_Gym_EventScript_Leader_Intro::
	.string "OLIVIA: Sou dura feito diamante e,\n"
	.string "dizem, sensível feito diamante\l"
	.string "lapidado.\p"
	.string "Mostre o seu brilho!$"

Alola_Konikoni_Gym_EventScript_Leader_Lose::
	.string "OLIVIA: Rachei... de emoção.$"

Alola_Konikoni_Gym_EventScript_Leader_After::
	.string "OLIVIA: A GRANDE PROVA DE AKALA é sua.\n"
	.string "Se conhecer alguém solteiro que goste\l"
	.string "de pedras, avise.$"

Alola_Konikoni_Gym_EventScript_Leader_Badge::
	.string "{PLAYER} recebeu a INSÍGNIA AKALA de\n"
	.string "OLIVIA!$"

