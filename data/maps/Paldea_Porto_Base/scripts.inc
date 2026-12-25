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
	.string "NAVI, a turma do VENENO, protege o\n"
	.string "chefe ATTICUS!$"

Paldea_Porto_Base_EventScript_Grunt2_Lose::
	.string "A nossa armadura...$"

Paldea_Porto_Base_EventScript_Grunt2_After::
	.string "O ATTICUS costurou o meu uniforme à\n"
	.string "mão. Ninguém tinha feito nada para mim.$"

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
	.string "ATTICUS: Sou ATTICUS, o ninja, chefe da\n"
	.string "turma NAVI da EQUIPE STAR.\p"
	.string "Um valentão riu da nossa arte. A\n"
	.string "CHEFONA disse: basta! Juramos esperar\l"
	.string "por ela. Em guarda!$"

Paldea_Porto_Base_EventScript_Boss_Lose::
	.string "ATTICUS: O juramento... se desfaz como\n"
	.string "fumaça.$"

Paldea_Porto_Base_EventScript_Boss_After::
	.string "ATTICUS: Perdi com honra. A estrada\n"
	.string "está livre.\p"
	.string "Se encontrares a CASSIOPEIA... diz que\n"
	.string "o uniforme dela ainda está passado e\l"
	.string "dobrado.$"

