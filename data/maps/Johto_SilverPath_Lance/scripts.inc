Johto_SilverPath_Lance_MapScripts::
	.byte 0

Johto_SilverPath_Lance_EventScript_LANCE_JOHTO::
	lock
	faceplayer
	msgbox Johto_SilverPath_Lance_EventScript_LANCE_JOHTO_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_JOHTO_LANCE_JOHTO
	trainerbattle_no_intro TRAINER_JOHTO_LANCE_JOHTO, Johto_SilverPath_Lance_EventScript_LANCE_JOHTO_Lose
	setflag FLAG_SAGA_JOHTO_BEAT_LANCE
	msgbox Johto_SilverPath_Lance_EventScript_LANCE_JOHTO_After, MSGBOX_DEFAULT
	closemessage
	goto Johto_EventScript_HallOfFame

Johto_SilverPath_Lance_EventScript_LANCE_JOHTO_Intro::
	.string "I've been waiting for you.\p"
	.string "KANTO knows your name. HOENN knows\n"
	.string "your name. I wanted to be sure.\p"
	.string "As CHAMPION of JOHTO, I accept your\n"
	.string "challenge!$"

Johto_SilverPath_Lance_EventScript_LANCE_JOHTO_Lose::
	.string "…It's over. But it's an odd feeling.\n"
	.string "I'm not angry that I lost.$"

Johto_SilverPath_Lance_EventScript_LANCE_JOHTO_After::
	.string "Three regions, and the MERIDIANS\n"
	.string "still lead farther.$"

