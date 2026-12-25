Paldea_Sul2_MapScripts::
	.byte 0

Paldea_Sul2_EventScript_Sign1::
	msgbox Paldea_Sul2_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Paldea_Sul2_EventScript_Sign1_Text::
	.string "CAMPO DE OLIVAS\p"
	.string "Oeste: CORTONDO$"

Paldea_Sul2_EventScript_Rival::
	lock
	faceplayer
	msgbox Paldea_Sul2_EventScript_Rival_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_PALDEA_RIVAL_1, Paldea_Sul2_EventScript_Rival_Lose
	msgbox Paldea_Sul2_EventScript_Rival_After, MSGBOX_DEFAULT
	giveitem ITEM_LOPUNNITE
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_PALDEA_RIVAL_1
	fadescreen FADE_FROM_BLACK
	release
	end

Paldea_Sul2_EventScript_Rival_Intro::
	.string "NEMONA: Oi! Oi! OI! Eu sou a NEMONA! Você\n"
	.string "é o CAMPEÃO de OITO regiões?!\p"
	.string "Luta comigo! Agora! Eu até respiro\n"
	.string "depois!$"

Paldea_Sul2_EventScript_Rival_Lose::
	.string "NEMONA: AAAH! QUE INCRÍVEL!$"

Paldea_Sul2_EventScript_Rival_After::
	.string "NEMONA: Vou treinar um time novo só\n"
	.string "para lutar com você MAIS! Toma,\l"
	.string "presente!$"

Paldea_Sul2_EventScript_T1::
	trainerbattle_single TRAINER_PALDEA_SUL2_T1, Paldea_Sul2_EventScript_T1_Intro, Paldea_Sul2_EventScript_T1_Lose
	msgbox Paldea_Sul2_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Paldea_Sul2_EventScript_T1_Intro::
	.string "Faz dias que eu não vejo ninguém.$"

Paldea_Sul2_EventScript_T1_Lose::
	.string "Que bom ver alguém. Mesmo assim.$"

Paldea_Sul2_EventScript_T1_After::
	.string "Fica mais um pouquinho?$"

Paldea_Sul2_EventScript_T2::
	trainerbattle_single TRAINER_PALDEA_SUL2_T2, Paldea_Sul2_EventScript_T2_Intro, Paldea_Sul2_EventScript_T2_Lose
	msgbox Paldea_Sul2_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Paldea_Sul2_EventScript_T2_Intro::
	.string "Os meus pais não sabem que eu estou\n"
	.string "aqui.$"

Paldea_Sul2_EventScript_T2_Lose::
	.string "Eles vão saber agora...$"

Paldea_Sul2_EventScript_T2_After::
	.string "Não conta para eles, por favor!$"

Paldea_Sul2_EventScript_T3::
	trainerbattle_single TRAINER_PALDEA_SUL2_T3, Paldea_Sul2_EventScript_T3_Intro, Paldea_Sul2_EventScript_T3_Lose
	msgbox Paldea_Sul2_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Paldea_Sul2_EventScript_T3_Intro::
	.string "Quem me vencer ganha o meu respeito!$"

Paldea_Sul2_EventScript_T3_Lose::
	.string "Todinho seu.$"

Paldea_Sul2_EventScript_T3_After::
	.string "Guarde bem. Eu dou pouco.$"

Paldea_Sul2_EventScript_Item1::
	finditem ITEM_MIRACLE_SEED
	end

Paldea_Sul2_EventScript_Item2::
	finditem ITEM_GREAT_BALL
	end

