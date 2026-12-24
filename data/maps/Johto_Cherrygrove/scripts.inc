Johto_Cherrygrove_MapScripts::
	.byte 0

Johto_Cherrygrove_EventScript_Sign1::
	msgbox Johto_Cherrygrove_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Johto_Cherrygrove_EventScript_Sign1_Text::
	.string "CHERRYGROVE CITY\n"
	.string "The city of cute, fragrant flowers.$"

Johto_Cherrygrove_EventScript_Npc1::
	msgbox Johto_Cherrygrove_EventScript_Npc1_Text, MSGBOX_NPC
	end

Johto_Cherrygrove_EventScript_Npc1_Text::
	.string "I guide newcomers! North is VIOLET,\n"
	.string "where FALKNER keeps the first GYM.$"

Johto_Cherrygrove_EventScript_Npc2::
	msgbox Johto_Cherrygrove_EventScript_Npc2_Text, MSGBOX_NPC
	end

Johto_Cherrygrove_EventScript_Npc2_Text::
	.string "A boy with red hair ran past me.\n"
	.string "He never said sorry.$"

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
	.string "…What are you staring at?\p"
	.string "TEAM ROCKET fell because weak people\n"
	.string "hid in a crowd. I walk alone.\p"
	.string "Move.$"

Johto_Cherrygrove_EventScript_Silver_Lose::
	.string "…Humph. Useless POKéMON.$"

Johto_Cherrygrove_EventScript_Silver_After::
	.string "SILVER: I'll be the strongest. You\n"
	.string "are a stone on that road.$"

