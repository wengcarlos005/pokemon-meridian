Alola_Malie_Gym_MapScripts::
	.byte 0

Alola_Malie_Gym_EventScript_T1::
	trainerbattle_single TRAINER_ALOLA_MALIE_GYM_T1, Alola_Malie_Gym_EventScript_T1_Intro, Alola_Malie_Gym_EventScript_T1_Lose
	msgbox Alola_Malie_Gym_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Alola_Malie_Gym_EventScript_T1_Intro::
	.string "O meu time é pequeno, mas é família.$"

Alola_Malie_Gym_EventScript_T1_Lose::
	.string "A família precisa de descanso.$"

Alola_Malie_Gym_EventScript_T1_After::
	.string "Ninguém fica para trás. Nunca.$"

Alola_Malie_Gym_EventScript_T2::
	trainerbattle_single TRAINER_ALOLA_MALIE_GYM_T2, Alola_Malie_Gym_EventScript_T2_Intro, Alola_Malie_Gym_EventScript_T2_Lose
	msgbox Alola_Malie_Gym_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Alola_Malie_Gym_EventScript_T2_Intro::
	.string "Vamos ver se o seu laço é de verdade!$"

Alola_Malie_Gym_EventScript_T2_Lose::
	.string "É de verdade, sim.$"

Alola_Malie_Gym_EventScript_T2_After::
	.string "Cuide deles. Eles cuidam de você.$"

Alola_Malie_Gym_EventScript_Leader::
	lock
	faceplayer
	goto_if_set FLAG_BADGE05_GET, Alola_Malie_Gym_EventScript_Leader_Beaten
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 4, Regions_EventScript_NotYet
	msgbox Alola_Malie_Gym_EventScript_Leader_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_ALOLA_LEADER_SOPHOCLES
	trainerbattle_no_intro TRAINER_ALOLA_LEADER_SOPHOCLES, Alola_Malie_Gym_EventScript_Leader_Lose
	setflag FLAG_BADGE05_GET
	setflag FLAG_ALOLA_GATE_ROTA12
	message Alola_Malie_Gym_EventScript_Leader_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_STEELIXITE
Alola_Malie_Gym_EventScript_Leader_Beaten::
	msgbox Alola_Malie_Gym_EventScript_Leader_After, MSGBOX_DEFAULT
	release
	end

Alola_Malie_Gym_EventScript_Leader_Intro::
	.string "SOPHOCLES: E-eu construí o chamador de\n"
	.string "TOTENS! Só que ele apagou a luz... e eu\l"
	.string "odeio escuro!\p"
	.string "Rápido, vamos lutar para fazer faísca!$"

Alola_Malie_Gym_EventScript_Leader_Lose::
	.string "SOPHOCLES: A l-luz voltou!$"

Alola_Malie_Gym_EventScript_Leader_After::
	.string "SOPHOCLES: O CARIMBO DA FAÍSCA! Você é\n"
	.string "a prova de que a ciência precisa de\l"
	.string "amigos.$"

Alola_Malie_Gym_EventScript_Leader_Badge::
	.string "{PLAYER} recebeu a INSÍGNIA FAÍSCA de\n"
	.string "SOPHOCLES!$"

