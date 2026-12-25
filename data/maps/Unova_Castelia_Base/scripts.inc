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
	.string "Silêncio. Os SETE SÁBIOS estão em\n"
	.string "reunião.$"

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
	.string "GORM: Eu sou GORM, um dos SETE SÁBIOS\n"
	.string "da EQUIPE PLASMA. Roubamos o MUNNA\l"
	.string "daquela mocinha para libertá-lo.\p"
	.string "Bem ao lado do GINÁSIO. Ninguém olha\n"
	.string "onde é óbvio demais!$"

Unova_Castelia_Base_EventScript_Boss_Lose::
	.string "GORM: Ora! E o esconderijo era tão bom.$"

Unova_Castelia_Base_EventScript_Boss_After::
	.string "GORM: GHETSIS: Paciência, GORM. Meu\n"
	.string "jovem, sabe a lenda do herói e do dragão\l"
	.string "que fundaram UNOVA?\p"
	.string "Nós vamos trazê-la de volta. Devolvam o\n"
	.string "MUNNA. Vamos embora.$"

