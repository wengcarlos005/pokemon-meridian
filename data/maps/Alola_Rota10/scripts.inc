Alola_Rota10_MapScripts::
	.byte 0

Alola_Rota10_EventScript_Sign1::
	msgbox Alola_Rota10_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Alola_Rota10_EventScript_Sign1_Text::
	.string "ROTA 10\p"
	.string "Travessia de ULA ULA. Leste: MALIE$"

Alola_Rota10_EventScript_Rival::
	lock
	faceplayer
	msgbox Alola_Rota10_EventScript_Rival_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_ALOLA_RIVAL_2, Alola_Rota10_EventScript_Rival_Lose
	msgbox Alola_Rota10_EventScript_Rival_After, MSGBOX_DEFAULT
	giveitem ITEM_AMPHAROSITE
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_ALOLA_RIVAL_2
	fadescreen FADE_FROM_BLACK
	release
	end

Alola_Rota10_EventScript_Rival_Intro::
	.string "HAU: Todo mundo diz que eu luto só por\n"
	.string "diversão. É verdade!\p"
	.string "Mas hoje eu quero GANHAR. É estranho?$"

Alola_Rota10_EventScript_Rival_Lose::
	.string "HAU: Ah... doeu dessa vez.$"

Alola_Rota10_EventScript_Rival_After::
	.string "HAU: Querer vencer não estraga a graça.\n"
	.string "Boa, isso é novo! Fica com isto.$"

Alola_Rota10_EventScript_T1::
	trainerbattle_single TRAINER_ALOLA_ROTA10_T1, Alola_Rota10_EventScript_T1_Intro, Alola_Rota10_EventScript_T1_Lose
	msgbox Alola_Rota10_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Alola_Rota10_EventScript_T1_Intro::
	.string "Você tem cara de quem veio de longe!$"

Alola_Rota10_EventScript_T1_Lose::
	.string "De longe e muito forte!$"

Alola_Rota10_EventScript_T1_After::
	.string "Conta como é a comida de lá?$"

Alola_Rota10_EventScript_T2::
	trainerbattle_single TRAINER_ALOLA_ROTA10_T2, Alola_Rota10_EventScript_T2_Intro, Alola_Rota10_EventScript_T2_Lose
	msgbox Alola_Rota10_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Alola_Rota10_EventScript_T2_Intro::
	.string "Eu estava esperando alguém melhor que\n"
	.string "o eco.$"

Alola_Rota10_EventScript_T2_Lose::
	.string "O eco nunca me venceu.$"

Alola_Rota10_EventScript_T2_After::
	.string "Olá-á-á! Viu? Ele é educado.$"

Alola_Rota10_EventScript_T3::
	trainerbattle_single TRAINER_ALOLA_ROTA10_T3, Alola_Rota10_EventScript_T3_Intro, Alola_Rota10_EventScript_T3_Lose
	msgbox Alola_Rota10_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Alola_Rota10_EventScript_T3_Intro::
	.string "Se eu ganhar, você me conta o seu\n"
	.string "segredo!$"

Alola_Rota10_EventScript_T3_Lose::
	.string "Então conta mesmo assim?$"

Alola_Rota10_EventScript_T3_After::
	.string "Amizade? Só isso? Uau.$"

Alola_Rota10_EventScript_T4::
	trainerbattle_single TRAINER_ALOLA_ROTA10_T4, Alola_Rota10_EventScript_T4_Intro, Alola_Rota10_EventScript_T4_Lose
	msgbox Alola_Rota10_EventScript_T4_After, MSGBOX_AUTOCLOSE
	end

Alola_Rota10_EventScript_T4_Intro::
	.string "O vento virou. Sinal de batalha!$"

Alola_Rota10_EventScript_T4_Lose::
	.string "Virou para o seu lado.$"

Alola_Rota10_EventScript_T4_After::
	.string "Quando ele vira de novo, me avisa.$"

Alola_Rota10_EventScript_Item1::
	finditem ITEM_BIG_MUSHROOM
	end

Alola_Rota10_EventScript_Item2::
	finditem ITEM_BIG_ROOT
	end

