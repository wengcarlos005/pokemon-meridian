Johto_Ecruteak_Gym_MapScripts::
	.byte 0

Johto_Ecruteak_Gym_EventScript_Ecruteak_Gym_1::
	trainerbattle_single TRAINER_JOHTO_ECRUTEAK_GYM_1, Johto_Ecruteak_Gym_EventScript_Ecruteak_Gym_1_Intro, Johto_Ecruteak_Gym_EventScript_Ecruteak_Gym_1_Lose
	msgbox Johto_Ecruteak_Gym_EventScript_Ecruteak_Gym_1_After, MSGBOX_AUTOCLOSE
	end

Johto_Ecruteak_Gym_EventScript_Ecruteak_Gym_1_Intro::
	.string "The LEADER is just ahead. First, me!$"

Johto_Ecruteak_Gym_EventScript_Ecruteak_Gym_1_Lose::
	.string "You're the real thing!$"

Johto_Ecruteak_Gym_EventScript_Ecruteak_Gym_1_After::
	.string "The road ahead is yours.$"

Johto_Ecruteak_Gym_EventScript_Ecruteak_Gym_2::
	trainerbattle_single TRAINER_JOHTO_ECRUTEAK_GYM_2, Johto_Ecruteak_Gym_EventScript_Ecruteak_Gym_2_Intro, Johto_Ecruteak_Gym_EventScript_Ecruteak_Gym_2_Lose
	msgbox Johto_Ecruteak_Gym_EventScript_Ecruteak_Gym_2_After, MSGBOX_AUTOCLOSE
	end

Johto_Ecruteak_Gym_EventScript_Ecruteak_Gym_2_Intro::
	.string "The LEADER is just ahead. First, me!$"

Johto_Ecruteak_Gym_EventScript_Ecruteak_Gym_2_Lose::
	.string "You're the real thing!$"

Johto_Ecruteak_Gym_EventScript_Ecruteak_Gym_2_After::
	.string "The road ahead is yours.$"

Johto_Ecruteak_Gym_EventScript_MORTY::
	lock
	faceplayer
	goto_if_set FLAG_BADGE04_GET, Johto_Ecruteak_Gym_EventScript_MORTY_Beaten
	callnative Saga_CountJohtoBadges
	goto_if_lt VAR_RESULT, 3, Johto_EventScript_NotYet
	msgbox Johto_Ecruteak_Gym_EventScript_MORTY_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_JOHTO_MORTY
	trainerbattle_no_intro TRAINER_JOHTO_MORTY, Johto_Ecruteak_Gym_EventScript_MORTY_Lose
	setflag FLAG_BADGE04_GET
	setflag FLAG_SAGA_JOHTO_GATE_ECRUTEAK_W
	message Johto_Ecruteak_Gym_EventScript_MORTY_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_GENGARITE
Johto_Ecruteak_Gym_EventScript_MORTY_Beaten::
	msgbox Johto_Ecruteak_Gym_EventScript_MORTY_After, MSGBOX_DEFAULT
	release
	end

Johto_Ecruteak_Gym_EventScript_MORTY_Intro::
	.string "Good of you to come.\p"
	.string "Here we revere a rainbow bird that\n"
	.string "waits for one true TRAINER.\p"
	.string "I want to see if it waits for you.$"

Johto_Ecruteak_Gym_EventScript_MORTY_Lose::
	.string "I'm not good enough yet…$"

Johto_Ecruteak_Gym_EventScript_MORTY_After::
	.string "I saw it: you, on the roof of the\n"
	.string "TIN TOWER. Finish your badges.\p"
	.string "Take the west road, then the sea.$"

Johto_Ecruteak_Gym_EventScript_MORTY_Badge::
	.string "{PLAYER} received the FOGBADGE\n"
	.string "from MORTY!$"

