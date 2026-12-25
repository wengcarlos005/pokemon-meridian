Galar_Turffield_Gym_MapScripts::
	.byte 0

Galar_Turffield_Gym_EventScript_T1::
	trainerbattle_single TRAINER_GALAR_TURFFIELD_GYM_T1, Galar_Turffield_Gym_EventScript_T1_Intro, Galar_Turffield_Gym_EventScript_T1_Lose
	msgbox Galar_Turffield_Gym_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Galar_Turffield_Gym_EventScript_T1_Intro::
	.string "Eu só batalho em dia bonito. Hoje está\n"
	.string "lindo!$"

Galar_Turffield_Gym_EventScript_T1_Lose::
	.string "Ficou nublado de repente.$"

Galar_Turffield_Gym_EventScript_T1_After::
	.string "Amanhã faz sol outra vez.$"

Galar_Turffield_Gym_EventScript_T2::
	trainerbattle_single TRAINER_GALAR_TURFFIELD_GYM_T2, Galar_Turffield_Gym_EventScript_T2_Intro, Galar_Turffield_Gym_EventScript_T2_Lose
	msgbox Galar_Turffield_Gym_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Galar_Turffield_Gym_EventScript_T2_Intro::
	.string "Fiz uma promessa: não perder hoje.$"

Galar_Turffield_Gym_EventScript_T2_Lose::
	.string "O dia ainda não acabou... acabou?$"

Galar_Turffield_Gym_EventScript_T2_After::
	.string "Prometo de novo amanhã.$"

Galar_Turffield_Gym_EventScript_Leader::
	lock
	faceplayer
	goto_if_set FLAG_BADGE01_GET, Galar_Turffield_Gym_EventScript_Leader_Beaten
	msgbox Galar_Turffield_Gym_EventScript_Leader_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_GALAR_LEADER_MILO
	trainerbattle_no_intro TRAINER_GALAR_LEADER_MILO, Galar_Turffield_Gym_EventScript_Leader_Lose
	setflag FLAG_BADGE01_GET
	setflag FLAG_GALAR_GATE_ROTA5
	message Galar_Turffield_Gym_EventScript_Leader_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_ABOMASITE
Galar_Turffield_Gym_EventScript_Leader_Beaten::
	msgbox Galar_Turffield_Gym_EventScript_Leader_After, MSGBOX_DEFAULT
	release
	end

Galar_Turffield_Gym_EventScript_Leader_Intro::
	.string "MILO: Olá, olá! Você tratou bem as\n"
	.string "minhas WOOLOO. Já gostei!\p"
	.string "Mas a terra só cede para quem insiste!$"

Galar_Turffield_Gym_EventScript_Leader_Lose::
	.string "MILO: O pasto é seu!$"

Galar_Turffield_Gym_EventScript_Leader_After::
	.string "MILO: A INSÍGNIA PLANTA! Siga a ponte\n"
	.string "até a NESSA, e leve um queijinho.$"

Galar_Turffield_Gym_EventScript_Leader_Badge::
	.string "{PLAYER} recebeu a INSÍGNIA PLANTA de\n"
	.string "MILO!$"

