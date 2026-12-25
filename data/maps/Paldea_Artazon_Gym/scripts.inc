Paldea_Artazon_Gym_MapScripts::
	.byte 0

Paldea_Artazon_Gym_EventScript_T1::
	trainerbattle_single TRAINER_PALDEA_ARTAZON_GYM_T1, Paldea_Artazon_Gym_EventScript_T1_Intro, Paldea_Artazon_Gym_EventScript_T1_Lose
	msgbox Paldea_Artazon_Gym_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Paldea_Artazon_Gym_EventScript_T1_Intro::
	.string "Os meus tênis novos correm sozinhos!$"

Paldea_Artazon_Gym_EventScript_T1_Lose::
	.string "Só não correm da derrota...$"

Paldea_Artazon_Gym_EventScript_T1_After::
	.string "Tênis novos, bolhas novas.$"

Paldea_Artazon_Gym_EventScript_T2::
	trainerbattle_single TRAINER_PALDEA_ARTAZON_GYM_T2, Paldea_Artazon_Gym_EventScript_T2_Intro, Paldea_Artazon_Gym_EventScript_T2_Lose
	msgbox Paldea_Artazon_Gym_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Paldea_Artazon_Gym_EventScript_T2_Intro::
	.string "Rápido, antes que comece a chover!$"

Paldea_Artazon_Gym_EventScript_T2_Lose::
	.string "Choveu em cima de mim.$"

Paldea_Artazon_Gym_EventScript_T2_After::
	.string "Eu devia ter trazido um guarda-chuva.$"

Paldea_Artazon_Gym_EventScript_Leader::
	lock
	faceplayer
	goto_if_set FLAG_BADGE02_GET, Paldea_Artazon_Gym_EventScript_Leader_Beaten
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 1, Regions_EventScript_NotYet
	msgbox Paldea_Artazon_Gym_EventScript_Leader_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_PALDEA_LEADER_BRASSIUS
	trainerbattle_no_intro TRAINER_PALDEA_LEADER_BRASSIUS, Paldea_Artazon_Gym_EventScript_Leader_Lose
	setflag FLAG_BADGE02_GET
	setflag FLAG_PALDEA_GATE_LESTE1
	message Paldea_Artazon_Gym_EventScript_Leader_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_VENUSAURITE
Paldea_Artazon_Gym_EventScript_Leader_Beaten::
	msgbox Paldea_Artazon_Gym_EventScript_Leader_After, MSGBOX_DEFAULT
	release
	end

Paldea_Artazon_Gym_EventScript_Leader_Intro::
	.string "BRASSIUS: A minha musa floresceu\n"
	.string "quando você entrou!\p"
	.string "Vamos compor! Avante, VERDUGO DA ARTE!$"

Paldea_Artazon_Gym_EventScript_Leader_Lose::
	.string "BRASSIUS: Sublime! Vanguarda pura!$"

Paldea_Artazon_Gym_EventScript_Leader_After::
	.string "BRASSIUS: A INSÍGNIA PLANTA. Guarde-a\n"
	.string "em moldura. Em LEVINCIA, cuidado com as\l"
	.string "câmeras.$"

Paldea_Artazon_Gym_EventScript_Leader_Badge::
	.string "{PLAYER} recebeu a INSÍGNIA PLANTA de\n"
	.string "BRASSIUS!$"

