Paldea_Oeste2_MapScripts::
	.byte 0

Paldea_Oeste2_EventScript_Sign1::
	msgbox Paldea_Oeste2_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Paldea_Oeste2_EventScript_Sign1_Text::
	.string "PROVÍNCIA OESTE\p"
	.string "Oeste: PORTO MARINADA$"

Paldea_Oeste2_EventScript_Rival::
	lock
	faceplayer
	msgbox Paldea_Oeste2_EventScript_Rival_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_PALDEA_RIVAL_2, Paldea_Oeste2_EventScript_Rival_Lose
	msgbox Paldea_Oeste2_EventScript_Rival_After, MSGBOX_DEFAULT
	giveitem ITEM_BEEDRILLITE
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_PALDEA_RIVAL_2
	fadescreen FADE_FROM_BLACK
	release
	end

Paldea_Oeste2_EventScript_Rival_Intro::
	.string "NEMONA: Te achei! Eu corri três\n"
	.string "províncias!\p"
	.string "Ninguém nunca quis lutar comigo duas\n"
	.string "vezes. Você quer, né? NÉ?$"

Paldea_Oeste2_EventScript_Rival_Lose::
	.string "NEMONA: De novo! Quer dizer... amanhã!$"

Paldea_Oeste2_EventScript_Rival_After::
	.string "NEMONA: Obrigada por não ir embora.\n"
	.string "Sério. Fica com isto!$"

Paldea_Oeste2_EventScript_T1::
	trainerbattle_single TRAINER_PALDEA_OESTE2_T1, Paldea_Oeste2_EventScript_T1_Intro, Paldea_Oeste2_EventScript_T1_Lose
	msgbox Paldea_Oeste2_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Paldea_Oeste2_EventScript_T1_Intro::
	.string "Quem ganhar fica com o caminho livre!$"

Paldea_Oeste2_EventScript_T1_Lose::
	.string "O caminho é todo seu.$"

Paldea_Oeste2_EventScript_T1_After::
	.string "Boa viagem. De verdade.$"

Paldea_Oeste2_EventScript_T2::
	trainerbattle_single TRAINER_PALDEA_OESTE2_T2, Paldea_Oeste2_EventScript_T2_Intro, Paldea_Oeste2_EventScript_T2_Lose
	msgbox Paldea_Oeste2_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Paldea_Oeste2_EventScript_T2_Intro::
	.string "Escute o chão. Ele conta quem vem\n"
	.string "vindo.$"

Paldea_Oeste2_EventScript_T2_Lose::
	.string "Ele não contou que era você.$"

Paldea_Oeste2_EventScript_T2_After::
	.string "Agora ele diz que está na hora do\n"
	.string "lanche.$"

Paldea_Oeste2_EventScript_T3::
	trainerbattle_single TRAINER_PALDEA_OESTE2_T3, Paldea_Oeste2_EventScript_T3_Intro, Paldea_Oeste2_EventScript_T3_Lose
	msgbox Paldea_Oeste2_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Paldea_Oeste2_EventScript_T3_Intro::
	.string "Já viu um POKéMON tão bem penteado?$"

Paldea_Oeste2_EventScript_T3_Lose::
	.string "Desmanchou tudo!$"

Paldea_Oeste2_EventScript_T3_After::
	.string "Duas horas de escova, no mínimo.$"

Paldea_Oeste2_EventScript_Item1::
	finditem ITEM_IRON_PLATE
	end

Paldea_Oeste2_EventScript_Item2::
	finditem ITEM_RARE_CANDY
	end

