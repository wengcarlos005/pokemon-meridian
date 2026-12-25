Paldea_Porto_Base_MapScripts::
	.byte 0

Paldea_Porto_Base_EventScript_Grunt1::
	trainerbattle_single TRAINER_PALDEA_GRUNT_1, Paldea_Porto_Base_EventScript_Grunt1_Intro, Paldea_Porto_Base_EventScript_Grunt1_Lose
	msgbox Paldea_Porto_Base_EventScript_Grunt1_After, MSGBOX_AUTOCLOSE
	end

Paldea_Porto_Base_EventScript_Grunt1_Intro::
	.string "Hasta la vistar! Ninguém entra na nossa\n"
	.string "base!$"

Paldea_Porto_Base_EventScript_Grunt1_Lose::
	.string "Eu matei aula para isso?$"

Paldea_Porto_Base_EventScript_Grunt1_After::
	.string "Aqui ninguém ri de mim. Lá fora riam.$"

Paldea_Porto_Base_EventScript_Grunt2::
	trainerbattle_single TRAINER_PALDEA_GRUNT_2, Paldea_Porto_Base_EventScript_Grunt2_Intro, Paldea_Porto_Base_EventScript_Grunt2_Lose
	msgbox Paldea_Porto_Base_EventScript_Grunt2_After, MSGBOX_AUTOCLOSE
	end

Paldea_Porto_Base_EventScript_Grunt2_Intro::
	.string "Eu sou o DJ da EQUIPE STAR! Aumenta o\n"
	.string "grave!$"

Paldea_Porto_Base_EventScript_Grunt2_Lose::
	.string "O disco arranhou.$"

Paldea_Porto_Base_EventScript_Grunt2_After::
	.string "A CHEFONA montou a EQUIPE para a gente\n"
	.string "não ficar sozinho.$"

Paldea_Porto_Base_EventScript_Boss::
	lock
	faceplayer
	msgbox Paldea_Porto_Base_EventScript_Boss_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_PALDEA_BOSS, Paldea_Porto_Base_EventScript_Boss_Lose
	msgbox Paldea_Porto_Base_EventScript_Boss_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	setflag FLAG_PALDEA_VILLAIN_GONE
	removeobject 1
	removeobject 2
	removeobject 3
	fadescreen FADE_FROM_BLACK
	giveitem ITEM_MEDICHAMITE
	release
	end

Paldea_Porto_Base_EventScript_Boss_Intro::
	.string "PENNY: Você... chegou até a CHEFONA. Sou\n"
	.string "eu. A menina quieta da última carteira.\p"
	.string "Riam da gente. Então fizemos um lugar\n"
	.string "nosso. Se é para acabar, que seja com os\l"
	.string "meus EEVEE do lado!$"

Paldea_Porto_Base_EventScript_Boss_Lose::
	.string "PENNY: Então acabou... Acabou mesmo?$"

Paldea_Porto_Base_EventScript_Boss_After::
	.string "PENNY: O diretor pediu desculpas para a\n"
	.string "gente. PARA A GENTE.\p"
	.string "Vamos voltar para a escola. A estrada é\n"
	.string "sua. E... obrigada.$"

