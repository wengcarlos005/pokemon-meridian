Alola_Paniola_Gym_MapScripts::
	.byte 0

Alola_Paniola_Gym_EventScript_T1::
	trainerbattle_single TRAINER_ALOLA_PANIOLA_GYM_T1, Alola_Paniola_Gym_EventScript_T1_Intro, Alola_Paniola_Gym_EventScript_T1_Lose
	msgbox Alola_Paniola_Gym_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Alola_Paniola_Gym_EventScript_T1_Intro::
	.string "O chão daqui treme quando alguém forte\n"
	.string "chega.$"

Alola_Paniola_Gym_EventScript_T1_Lose::
	.string "Tremeu tudo!$"

Alola_Paniola_Gym_EventScript_T1_After::
	.string "Ou será que era a minha perna?$"

Alola_Paniola_Gym_EventScript_T2::
	trainerbattle_single TRAINER_ALOLA_PANIOLA_GYM_T2, Alola_Paniola_Gym_EventScript_T2_Intro, Alola_Paniola_Gym_EventScript_T2_Lose
	msgbox Alola_Paniola_Gym_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Alola_Paniola_Gym_EventScript_T2_Intro::
	.string "Esse caminho leva longe. Você aguenta?$"

Alola_Paniola_Gym_EventScript_T2_Lose::
	.string "Aguenta e sobra.$"

Alola_Paniola_Gym_EventScript_T2_After::
	.string "Bebe água e não corre na descida.$"

Alola_Paniola_Gym_EventScript_Leader::
	lock
	faceplayer
	goto_if_set FLAG_BADGE03_GET, Alola_Paniola_Gym_EventScript_Leader_Beaten
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 2, Regions_EventScript_NotYet
	msgbox Alola_Paniola_Gym_EventScript_Leader_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_ALOLA_LEADER_MALLOW
	trainerbattle_no_intro TRAINER_ALOLA_LEADER_MALLOW, Alola_Paniola_Gym_EventScript_Leader_Lose
	setflag FLAG_BADGE03_GET
	setflag FLAG_ALOLA_GATE_ROTA8
	message Alola_Paniola_Gym_EventScript_Leader_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_SCEPTILITE
Alola_Paniola_Gym_EventScript_Leader_Beaten::
	msgbox Alola_Paniola_Gym_EventScript_Leader_After, MSGBOX_DEFAULT
	release
	end

Alola_Paniola_Gym_EventScript_Leader_Intro::
	.string "MALLOW: Bem-vindo à cozinha da MALLOW!\n"
	.string "O ingrediente secreto é VOCÊ!\p"
	.string "Brincadeira! É cogumelo.$"

Alola_Paniola_Gym_EventScript_Leader_Lose::
	.string "MALLOW: Queimou a panela toda!$"

Alola_Paniola_Gym_EventScript_Leader_After::
	.string "MALLOW: O CARIMBO DA SELVA! E um pote\n"
	.string "de sopa. Não? Tudo bem, ninguém quer.$"

Alola_Paniola_Gym_EventScript_Leader_Badge::
	.string "{PLAYER} recebeu a INSÍGNIA SELVA de\n"
	.string "MALLOW!$"

