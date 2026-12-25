Galar_Spikemuth_Gym_MapScripts::
	.byte 0

Galar_Spikemuth_Gym_EventScript_T1::
	trainerbattle_single TRAINER_GALAR_SPIKEMUTH_GYM_T1, Galar_Spikemuth_Gym_EventScript_T1_Intro, Galar_Spikemuth_Gym_EventScript_T1_Lose
	msgbox Galar_Spikemuth_Gym_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Galar_Spikemuth_Gym_EventScript_T1_Intro::
	.string "O café acabou, a coragem não!$"

Galar_Spikemuth_Gym_EventScript_T1_Lose::
	.string "Agora acabaram os dois.$"

Galar_Spikemuth_Gym_EventScript_T1_After::
	.string "O próximo café é por sua conta.$"

Galar_Spikemuth_Gym_EventScript_T2::
	trainerbattle_single TRAINER_GALAR_SPIKEMUTH_GYM_T2, Galar_Spikemuth_Gym_EventScript_T2_Intro, Galar_Spikemuth_Gym_EventScript_T2_Lose
	msgbox Galar_Spikemuth_Gym_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Galar_Spikemuth_Gym_EventScript_T2_Intro::
	.string "Eu estava esperando alguém melhor que\n"
	.string "o eco.$"

Galar_Spikemuth_Gym_EventScript_T2_Lose::
	.string "O eco nunca me venceu.$"

Galar_Spikemuth_Gym_EventScript_T2_After::
	.string "Olá-á-á! Viu? Ele é educado.$"

Galar_Spikemuth_Gym_EventScript_Leader::
	lock
	faceplayer
	goto_if_set FLAG_BADGE07_GET, Galar_Spikemuth_Gym_EventScript_Leader_Beaten
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 6, Regions_EventScript_NotYet
	msgbox Galar_Spikemuth_Gym_EventScript_Leader_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_GALAR_LEADER_PIERS
	trainerbattle_no_intro TRAINER_GALAR_LEADER_PIERS, Galar_Spikemuth_Gym_EventScript_Leader_Lose
	setflag FLAG_BADGE07_GET
	message Galar_Spikemuth_Gym_EventScript_Leader_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_SHARPEDONITE
Galar_Spikemuth_Gym_EventScript_Leader_Beaten::
	msgbox Galar_Spikemuth_Gym_EventScript_Leader_After, MSGBOX_DEFAULT
	release
	end

Galar_Spikemuth_Gym_EventScript_Leader_Intro::
	.string "PIERS: Eu sou o PIERS, o cara do refrão\n"
	.string "triste. Aqui não tem POKéMON gigante.\p"
	.string "Só um palco, a gente e o ERRO de vocês!$"

Galar_Spikemuth_Gym_EventScript_Leader_Lose::
	.string "PIERS: Fim do show. Sem bis.$"

Galar_Spikemuth_Gym_EventScript_Leader_After::
	.string "PIERS: A INSÍGNIA SOMBRA. A MACRO\n"
	.string "COSMOS fechou a estrada do castelo. A\l"
	.string "gente faz barulho, você entra pela\l"
	.string "porta.$"

Galar_Spikemuth_Gym_EventScript_Leader_Badge::
	.string "{PLAYER} recebeu a INSÍGNIA SOMBRA de\n"
	.string "PIERS!$"

