Galar_Rota10_MapScripts::
	.byte 0

Galar_Rota10_EventScript_Sign1::
	msgbox Galar_Rota10_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Galar_Rota10_EventScript_Sign1_Text::
	.string "ROTA 10\p"
	.string "A última subida. Norte: WYNDON$"

Galar_Rota10_EventScript_Rival::
	lock
	faceplayer
	msgbox Galar_Rota10_EventScript_Rival_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_GALAR_RIVAL_3, Galar_Rota10_EventScript_Rival_Lose
	msgbox Galar_Rota10_EventScript_Rival_After, MSGBOX_DEFAULT
	giveitem ITEM_MAX_REVIVE
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_GALAR_RIVAL_3
	fadescreen FADE_FROM_BLACK
	release
	end

Galar_Rota10_EventScript_Rival_Intro::
	.string "HOP: Você viu a loba e o lobo na neblina?\n"
	.string "Eles escolheram nós dois!\p"
	.string "Vamos lutar como as lendas!$"

Galar_Rota10_EventScript_Rival_Lose::
	.string "HOP: Espada e escudo, os dois tremendo!$"

Galar_Rota10_EventScript_Rival_After::
	.string "HOP: Te vejo no estádio. Do outro lado\n"
	.string "do campo!$"

Galar_Rota10_EventScript_T1::
	trainerbattle_single TRAINER_GALAR_ROTA10_T1, Galar_Rota10_EventScript_T1_Intro, Galar_Rota10_EventScript_T1_Lose
	msgbox Galar_Rota10_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Galar_Rota10_EventScript_T1_Intro::
	.string "O silêncio daqui é bom para pensar... e\n"
	.string "lutar!$"

Galar_Rota10_EventScript_T1_Lose::
	.string "Pensei pouco, lutei menos.$"

Galar_Rota10_EventScript_T1_After::
	.string "Escute. Nem uma folha.$"

Galar_Rota10_EventScript_T2::
	trainerbattle_single TRAINER_GALAR_ROTA10_T2, Galar_Rota10_EventScript_T2_Intro, Galar_Rota10_EventScript_T2_Lose
	msgbox Galar_Rota10_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Galar_Rota10_EventScript_T2_Intro::
	.string "Estou a três vitórias do meu recorde!$"

Galar_Rota10_EventScript_T2_Lose::
	.string "Continuo a três vitórias...$"

Galar_Rota10_EventScript_T2_After::
	.string "O meu recorde é três. Não ria.$"

Galar_Rota10_EventScript_T3::
	trainerbattle_single TRAINER_GALAR_ROTA10_T3, Galar_Rota10_EventScript_T3_Intro, Galar_Rota10_EventScript_T3_Lose
	msgbox Galar_Rota10_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Galar_Rota10_EventScript_T3_Intro::
	.string "Troquei figurinhas o dia todo. Hora da\n"
	.string "ação!$"

Galar_Rota10_EventScript_T3_Lose::
	.string "Troco esta derrota por uma figurinha?$"

Galar_Rota10_EventScript_T3_After::
	.string "Tenho três repetidas, quer?$"

Galar_Rota10_EventScript_Item1::
	finditem ITEM_DRACO_PLATE
	end

Galar_Rota10_EventScript_Item2::
	finditem ITEM_MAX_ETHER
	end

Galar_Rota10_EventScript_Item3::
	finditem ITEM_PP_MAX
	end

