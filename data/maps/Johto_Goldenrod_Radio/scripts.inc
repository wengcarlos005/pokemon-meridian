Johto_Goldenrod_Radio_MapScripts::
	.byte 0

Johto_Goldenrod_Radio_EventScript_Goldenrod_Radio_1::
	trainerbattle_single TRAINER_JOHTO_GOLDENROD_RADIO_1, Johto_Goldenrod_Radio_EventScript_Goldenrod_Radio_1_Intro, Johto_Goldenrod_Radio_EventScript_Goldenrod_Radio_1_Lose
	msgbox Johto_Goldenrod_Radio_EventScript_Goldenrod_Radio_1_After, MSGBOX_AUTOCLOSE
	end

Johto_Goldenrod_Radio_EventScript_Goldenrod_Radio_1_Intro::
	.string "Stay out! We're on the air!$"

Johto_Goldenrod_Radio_EventScript_Goldenrod_Radio_1_Lose::
	.string "You're the real thing!$"

Johto_Goldenrod_Radio_EventScript_Goldenrod_Radio_1_After::
	.string "The road ahead is yours.$"

Johto_Goldenrod_Radio_EventScript_Goldenrod_Radio_2::
	trainerbattle_single TRAINER_JOHTO_GOLDENROD_RADIO_2, Johto_Goldenrod_Radio_EventScript_Goldenrod_Radio_2_Intro, Johto_Goldenrod_Radio_EventScript_Goldenrod_Radio_2_Lose
	msgbox Johto_Goldenrod_Radio_EventScript_Goldenrod_Radio_2_After, MSGBOX_AUTOCLOSE
	end

Johto_Goldenrod_Radio_EventScript_Goldenrod_Radio_2_Intro::
	.string "The song calls the sleeping ones!$"

Johto_Goldenrod_Radio_EventScript_Goldenrod_Radio_2_Lose::
	.string "You're the real thing!$"

Johto_Goldenrod_Radio_EventScript_Goldenrod_Radio_2_After::
	.string "The road ahead is yours.$"

Johto_Goldenrod_Radio_EventScript_Archer::
	lock
	faceplayer
	msgbox Johto_Goldenrod_Radio_EventScript_Archer_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_JOHTO_ARCHER, Johto_Goldenrod_Radio_EventScript_Archer_Lose
	msgbox Johto_Goldenrod_Radio_EventScript_Archer_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	setflag FLAG_SAGA_JOHTO_RADIO_FREED
	removeobject 1
	removeobject 2
	removeobject 3
	fadescreen FADE_FROM_BLACK
	giveitem ITEM_MASTER_BALL
	release
	end

Johto_Goldenrod_Radio_EventScript_Archer_Intro::
	.string "GIOVANNI left us. So we built a\n"
	.string "voice he cannot ignore.\p"
	.string "Three years ago KANTO shook. We\n"
	.string "recorded it. Now JOHTO sings along!$"

Johto_Goldenrod_Radio_EventScript_Archer_Lose::
	.string "The transmitter… it's calling them\n"
	.string "all, not just him…$"

Johto_Goldenrod_Radio_EventScript_Archer_After::
	.string "ARCHER: You felt it too, didn't you?\n"
	.string "They heard. They are awake now.$"

