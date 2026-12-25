Unova_Icirrus_Gym_MapScripts::
	.byte 0

Unova_Icirrus_Gym_EventScript_T1::
	trainerbattle_single TRAINER_UNOVA_ICIRRUS_GYM_T1, Unova_Icirrus_Gym_EventScript_T1_Intro, Unova_Icirrus_Gym_EventScript_T1_Lose
	msgbox Unova_Icirrus_Gym_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Unova_Icirrus_Gym_EventScript_T1_Intro::
	.string "Meu amigo disse que eu não teria\n"
	.string "coragem!$"

Unova_Icirrus_Gym_EventScript_T1_Lose::
	.string "Coragem eu tive.$"

Unova_Icirrus_Gym_EventScript_T1_After::
	.string "Vou contar para ele que foi por pouco.$"

Unova_Icirrus_Gym_EventScript_T2::
	trainerbattle_single TRAINER_UNOVA_ICIRRUS_GYM_T2, Unova_Icirrus_Gym_EventScript_T2_Intro, Unova_Icirrus_Gym_EventScript_T2_Lose
	msgbox Unova_Icirrus_Gym_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Unova_Icirrus_Gym_EventScript_T2_Intro::
	.string "Vamos ver se o seu laço é de verdade!$"

Unova_Icirrus_Gym_EventScript_T2_Lose::
	.string "É de verdade, sim.$"

Unova_Icirrus_Gym_EventScript_T2_After::
	.string "Cuide deles. Eles cuidam de você.$"

Unova_Icirrus_Gym_EventScript_Leader::
	lock
	faceplayer
	goto_if_set FLAG_BADGE07_GET, Unova_Icirrus_Gym_EventScript_Leader_Beaten
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 6, Regions_EventScript_NotYet
	msgbox Unova_Icirrus_Gym_EventScript_Leader_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_UNOVA_LEADER_BRYCEN
	trainerbattle_no_intro TRAINER_UNOVA_LEADER_BRYCEN, Unova_Icirrus_Gym_EventScript_Leader_Lose
	setflag FLAG_BADGE07_GET
	setflag FLAG_UNOVA_GATE_ROTA9
	setflag FLAG_UNOVA_GATE_ROTA8
	message Unova_Icirrus_Gym_EventScript_Leader_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_GLALITITE
Unova_Icirrus_Gym_EventScript_Leader_Beaten::
	msgbox Unova_Icirrus_Gym_EventScript_Leader_After, MSGBOX_DEFAULT
	release
	end

Unova_Icirrus_Gym_EventScript_Leader_Intro::
	.string "BRYCEN: O frio não machuca quem fica\n"
	.string "imóvel por dentro.\p"
	.string "Silêncio... Ação!$"

Unova_Icirrus_Gym_EventScript_Leader_Lose::
	.string "BRYCEN: Corta. Você roubou a cena.$"

Unova_Icirrus_Gym_EventScript_Leader_After::
	.string "BRYCEN: A INSÍGNIA PINGENTE é sua.\n"
	.string "Entre aliados fortes, até o inverno\l"
	.string "aquece.$"

Unova_Icirrus_Gym_EventScript_Leader_Badge::
	.string "{PLAYER} recebeu a INSÍGNIA PINGENTE\n"
	.string "de BRYCEN!$"

