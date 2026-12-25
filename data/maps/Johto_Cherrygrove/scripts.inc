Johto_Cherrygrove_MapScripts::
	.byte 0

Johto_Cherrygrove_EventScript_Sign1::
	msgbox Johto_Cherrygrove_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Johto_Cherrygrove_EventScript_Sign1_Text::
	.string "CHERRYGROVE CITY A cidade das flores\n"
	.string "lindas e perfumadas.$"

Johto_Cherrygrove_EventScript_Npc1::
	msgbox Johto_Cherrygrove_EventScript_Npc1_Text, MSGBOX_NPC
	end

Johto_Cherrygrove_EventScript_Npc1_Text::
	.string "Eu guio os recém-chegados! Ao norte\n"
	.string "fica VIOLET, onde FALKNER cuida do\l"
	.string "primeiro GINÁSIO.$"

Johto_Cherrygrove_EventScript_Npc2::
	msgbox Johto_Cherrygrove_EventScript_Npc2_Text, MSGBOX_NPC
	end

Johto_Cherrygrove_EventScript_Npc2_Text::
	.string "Um garoto ruivo passou correndo por\n"
	.string "mim. Nem pediu desculpas.$"

Johto_Cherrygrove_EventScript_Silver::
	lock
	faceplayer
	msgbox Johto_Cherrygrove_EventScript_Silver_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_JOHTO_SILVER_1, Johto_Cherrygrove_EventScript_Silver_Lose
	msgbox Johto_Cherrygrove_EventScript_Silver_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_SAGA_JOHTO_SILVER_1
	fadescreen FADE_FROM_BLACK
	release
	end

Johto_Cherrygrove_EventScript_Silver_Intro::
	.string "…O que está olhando?\p"
	.string "A EQUIPE ROCKET caiu porque gente\n"
	.string "fraca se escondia no bando. Eu ando só.\p"
	.string "Saia da frente.$"

Johto_Cherrygrove_EventScript_Silver_Lose::
	.string "…Hunf. POKéMON inúteis.$"

Johto_Cherrygrove_EventScript_Silver_After::
	.string "SILVER: Eu vou ser o mais forte. Você é\n"
	.string "só uma pedra no caminho.$"

