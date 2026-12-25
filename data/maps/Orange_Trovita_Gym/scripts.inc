Orange_Trovita_Gym_MapScripts::
	.byte 0

Orange_Trovita_Gym_EventScript_T1::
	trainerbattle_single TRAINER_ORANGE_TROVITA_GYM_T1, Orange_Trovita_Gym_EventScript_T1_Intro, Orange_Trovita_Gym_EventScript_T1_Lose
	msgbox Orange_Trovita_Gym_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Orange_Trovita_Gym_EventScript_T1_Intro::
	.string "Se eu ganhar, você me conta o seu\n"
	.string "segredo!$"

Orange_Trovita_Gym_EventScript_T1_Lose::
	.string "Então conta mesmo assim?$"

Orange_Trovita_Gym_EventScript_T1_After::
	.string "Amizade? Só isso? Uau.$"

Orange_Trovita_Gym_EventScript_T2::
	trainerbattle_single TRAINER_ORANGE_TROVITA_GYM_T2, Orange_Trovita_Gym_EventScript_T2_Intro, Orange_Trovita_Gym_EventScript_T2_Lose
	msgbox Orange_Trovita_Gym_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Orange_Trovita_Gym_EventScript_T2_Intro::
	.string "Quase cochilei. Que bom que você veio!$"

Orange_Trovita_Gym_EventScript_T2_Lose::
	.string "Agora sim, vou dormir.$"

Orange_Trovita_Gym_EventScript_T2_After::
	.string "Zzz... mais uma... zzz...$"

Orange_Trovita_Gym_EventScript_Leader::
	lock
	faceplayer
	goto_if_set FLAG_BADGE03_GET, Orange_Trovita_Gym_EventScript_Leader_Beaten
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 2, Regions_EventScript_NotYet
	msgbox Orange_Trovita_Gym_EventScript_Leader_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_ORANGE_LEADER_RUDY
	trainerbattle_no_intro TRAINER_ORANGE_LEADER_RUDY, Orange_Trovita_Gym_EventScript_Leader_Lose
	setflag FLAG_BADGE03_GET
	setflag FLAG_ORANGE_GATE_SUNBURST
	message Orange_Trovita_Gym_EventScript_Leader_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_STARMINITE
Orange_Trovita_Gym_EventScript_Leader_Beaten::
	msgbox Orange_Trovita_Gym_EventScript_Leader_After, MSGBOX_DEFAULT
	release
	end

Orange_Trovita_Gym_EventScript_Leader_Intro::
	.string "RUDY: Escute a música. Agora mande o\n"
	.string "seu POKéMON dançar com ela!\p"
	.string "Um, dois, e... BATALHA!$"

Orange_Trovita_Gym_EventScript_Leader_Lose::
	.string "RUDY: Que passo final! Bravo!$"

Orange_Trovita_Gym_EventScript_Leader_After::
	.string "RUDY: A INSÍGNIA RUBI ESTELAR combina\n"
	.string "com você. Volte para o baile, um dia.$"

Orange_Trovita_Gym_EventScript_Leader_Badge::
	.string "{PLAYER} recebeu a INSÍGNIA RUBI\n"
	.string "ESTELAR de RUDY!$"

