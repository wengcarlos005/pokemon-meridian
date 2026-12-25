Alola_Po_Base_MapScripts::
	.byte 0

Alola_Po_Base_EventScript_Grunt1::
	trainerbattle_single TRAINER_ALOLA_GRUNT_1, Alola_Po_Base_EventScript_Grunt1_Intro, Alola_Po_Base_EventScript_Grunt1_Lose
	msgbox Alola_Po_Base_EventScript_Grunt1_After, MSGBOX_AUTOCLOSE
	end

Alola_Po_Base_EventScript_Grunt1_Intro::
	.string "Yo! Pisou na poça, pagou a roça, yo!$"

Alola_Po_Base_EventScript_Grunt1_Lose::
	.string "Yo... perdi o flow, yo.$"

Alola_Po_Base_EventScript_Grunt1_After::
	.string "A rima era boa. A luta não.$"

Alola_Po_Base_EventScript_Grunt2::
	trainerbattle_single TRAINER_ALOLA_GRUNT_2, Alola_Po_Base_EventScript_Grunt2_Intro, Alola_Po_Base_EventScript_Grunt2_Lose
	msgbox Alola_Po_Base_EventScript_Grunt2_After, MSGBOX_AUTOCLOSE
	end

Alola_Po_Base_EventScript_Grunt2_Intro::
	.string "Mexeu com os meus irmãozinhos, mexeu\n"
	.string "comigo.$"

Alola_Po_Base_EventScript_Grunt2_Lose::
	.string "Tsc. Você cuida bem dos seus.$"

Alola_Po_Base_EventScript_Grunt2_After::
	.string "O GUZMA quebrou a própria sala hoje.\n"
	.string "Fala com ele direito.$"

Alola_Po_Base_EventScript_Boss::
	lock
	faceplayer
	msgbox Alola_Po_Base_EventScript_Boss_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_ALOLA_BOSS, Alola_Po_Base_EventScript_Boss_Lose
	msgbox Alola_Po_Base_EventScript_Boss_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	setflag FLAG_ALOLA_VILLAIN_GONE
	removeobject 1
	removeobject 2
	removeobject 3
	fadescreen FADE_FROM_BLACK
	giveitem ITEM_BEEDRILLITE
	release
	end

Alola_Po_Base_EventScript_Boss_Intro::
	.string "GUZMA: O grande GUZMA, que ninguém quis\n"
	.string "para CAPITÃO! O cara que quebra tudo e\l"
	.string "não sabe parar!\p"
	.string "Vai virar entulho também, é?$"

Alola_Po_Base_EventScript_Boss_Lose::
	.string "GUZMA: GUZMA! O QUE É QUE HÁ COM VOCÊ?!$"

Alola_Po_Base_EventScript_Boss_After::
	.string "GUZMA: ...Foi assim que o meu velho\n"
	.string "gritava. Tsc.\p"
	.string "Você não gritou. A estrada é sua. Eu\n"
	.string "vou... sei lá. Treinar.$"

