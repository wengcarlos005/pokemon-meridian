Kalos_Lumiose_Base_MapScripts::
	.byte 0

Kalos_Lumiose_Base_EventScript_Grunt1::
	trainerbattle_single TRAINER_KALOS_GRUNT_1, Kalos_Lumiose_Base_EventScript_Grunt1_Intro, Kalos_Lumiose_Base_EventScript_Grunt1_Lose
	msgbox Kalos_Lumiose_Base_EventScript_Grunt1_After, MSGBOX_AUTOCLOSE
	end

Kalos_Lumiose_Base_EventScript_Grunt1_Intro::
	.string "Sabe quanto custou este terno\n"
	.string "vermelho? Não me suje!$"

Kalos_Lumiose_Base_EventScript_Grunt1_Lose::
	.string "Manchou! MANCHOU!$"

Kalos_Lumiose_Base_EventScript_Grunt1_After::
	.string "Paguei cinco milhões para entrar. Não\n"
	.string "aceitam devolução.$"

Kalos_Lumiose_Base_EventScript_Grunt2::
	trainerbattle_single TRAINER_KALOS_GRUNT_2, Kalos_Lumiose_Base_EventScript_Grunt2_Intro, Kalos_Lumiose_Base_EventScript_Grunt2_Lose
	msgbox Kalos_Lumiose_Base_EventScript_Grunt2_After, MSGBOX_AUTOCLOSE
	end

Kalos_Lumiose_Base_EventScript_Grunt2_Intro::
	.string "Que cobaia interessante! O senhor\n"
	.string "LYSANDRE vai querer uma amostra.$"

Kalos_Lumiose_Base_EventScript_Grunt2_Lose::
	.string "Resultado inconclusivo!$"

Kalos_Lumiose_Base_EventScript_Grunt2_After::
	.string "Anotado: laços aumentam a força. Que\n"
	.string "incômodo.$"

Kalos_Lumiose_Base_EventScript_Boss::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 6, Regions_EventScript_NotYet
	msgbox Kalos_Lumiose_Base_EventScript_Boss_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_KALOS_BOSS, Kalos_Lumiose_Base_EventScript_Boss_Lose
	msgbox Kalos_Lumiose_Base_EventScript_Boss_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	setflag FLAG_KALOS_VILLAIN_GONE
	removeobject 1
	removeobject 2
	removeobject 3
	fadescreen FADE_FROM_BLACK
	giveitem ITEM_CHARIZARDITE_X
	release
	end

Kalos_Lumiose_Base_EventScript_Boss_Intro::
	.string "LYSANDRE: Eu dei tudo a quem pedia.\n"
	.string "Pediam mais. O mundo só cabe em poucos.\p"
	.string "A ARMA SUPREMA vai apagar o resto. Eu\n"
	.string "choro por eles. Mas aperto o botão.$"

Kalos_Lumiose_Base_EventScript_Boss_Lose::
	.string "LYSANDRE: Este futuro... não era o meu.$"

Kalos_Lumiose_Base_EventScript_Boss_After::
	.string "LYSANDRE: Você escolheu todos, até os\n"
	.string "que não merecem.\p"
	.string "Espero que eles escolham você também.\n"
	.string "Adeus.$"

