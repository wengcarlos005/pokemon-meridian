Unova_Castelia_Base_MapScripts::
	.byte 0

Unova_Castelia_Base_EventScript_Grunt1::
	trainerbattle_single TRAINER_UNOVA_GRUNT_1, Unova_Castelia_Base_EventScript_Grunt1_Intro, Unova_Castelia_Base_EventScript_Grunt1_Lose
	msgbox Unova_Castelia_Base_EventScript_Grunt1_After, MSGBOX_AUTOCLOSE
	end

Unova_Castelia_Base_EventScript_Grunt1_Intro::
	.string "Em nome da EQUIPE PLASMA, solte os seus\n"
	.string "POKéMON!$"

Unova_Castelia_Base_EventScript_Grunt1_Lose::
	.string "Eles não quiseram ir com a gente...$"

Unova_Castelia_Base_EventScript_Grunt1_After::
	.string "O meu PATRAT dorme no meu travesseiro.\n"
	.string "Isso não conta!$"

Unova_Castelia_Base_EventScript_Grunt2::
	trainerbattle_single TRAINER_UNOVA_GRUNT_2, Unova_Castelia_Base_EventScript_Grunt2_Intro, Unova_Castelia_Base_EventScript_Grunt2_Lose
	msgbox Unova_Castelia_Base_EventScript_Grunt2_After, MSGBOX_AUTOCLOSE
	end

Unova_Castelia_Base_EventScript_Grunt2_Intro::
	.string "Silêncio. O senhor GHETSIS está falando\n"
	.string "com o futuro.$"

Unova_Castelia_Base_EventScript_Grunt2_Lose::
	.string "Que frio nos ossos.$"

Unova_Castelia_Base_EventScript_Grunt2_After::
	.string "Ele não vai perdoar esta interrupção.$"

Unova_Castelia_Base_EventScript_Boss::
	lock
	faceplayer
	msgbox Unova_Castelia_Base_EventScript_Boss_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_UNOVA_BOSS, Unova_Castelia_Base_EventScript_Boss_Lose
	msgbox Unova_Castelia_Base_EventScript_Boss_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	setflag FLAG_UNOVA_VILLAIN_GONE
	removeobject 1
	removeobject 2
	removeobject 3
	fadescreen FADE_FROM_BLACK
	giveitem ITEM_SABLENITE
	release
	end

Unova_Castelia_Base_EventScript_Boss_Intro::
	.string "GHETSIS: Libertar os POKéMON? Que belo\n"
	.string "discurso, não? Fui eu que escrevi.\p"
	.string "Quando ninguém mais tiver POKéMON, só\n"
	.string "eu terei. É simples. Ajoelhe-se!$"

Unova_Castelia_Base_EventScript_Boss_Lose::
	.string "GHETSIS: Impossível! Eu sou perfeito!\n"
	.string "PERFEITO!$"

Unova_Castelia_Base_EventScript_Boss_After::
	.string "GHETSIS: N... aquele menino sem coração\n"
	.string "humano. Vocês dois arruinaram tudo!\p"
	.string "Guardem as palavras. Eu volto.$"

