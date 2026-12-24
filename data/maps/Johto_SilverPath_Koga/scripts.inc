Johto_SilverPath_Koga_MapScripts::
	.byte 0

Johto_SilverPath_Koga_EventScript_KOGA::
	lock
	faceplayer
	msgbox Johto_SilverPath_Koga_EventScript_KOGA_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_JOHTO_KOGA
	trainerbattle_no_intro TRAINER_JOHTO_KOGA, Johto_SilverPath_Koga_EventScript_KOGA_Lose
	setflag FLAG_SAGA_JOHTO_BEAT_KOGA
	msgbox Johto_SilverPath_Koga_EventScript_KOGA_After, MSGBOX_DEFAULT
	closemessage
	warp MAP_JOHTO_SILVER_PATH_BRUNO, 6, 15
	waitstate
	release
	end

Johto_SilverPath_Koga_EventScript_KOGA_Intro::
	.string "Fwahahaha! We meet again, child of\n"
	.string "KANTO. FUCHSIA was a lesson.\p"
	.string "This is the exam!$"

Johto_SilverPath_Koga_EventScript_KOGA_Lose::
	.string "Ah! You have proven your worth!$"

Johto_SilverPath_Koga_EventScript_KOGA_After::
	.string "Go to the next room. Put your\n"
	.string "abilities to the test!$"

