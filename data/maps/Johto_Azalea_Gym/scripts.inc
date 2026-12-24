Johto_Azalea_Gym_MapScripts::
	.byte 0

Johto_Azalea_Gym_EventScript_Azalea_Gym_1::
	trainerbattle_single TRAINER_JOHTO_AZALEA_GYM_1, Johto_Azalea_Gym_EventScript_Azalea_Gym_1_Intro, Johto_Azalea_Gym_EventScript_Azalea_Gym_1_Lose
	msgbox Johto_Azalea_Gym_EventScript_Azalea_Gym_1_After, MSGBOX_AUTOCLOSE
	end

Johto_Azalea_Gym_EventScript_Azalea_Gym_1_Intro::
	.string "The LEADER is just ahead. First, me!$"

Johto_Azalea_Gym_EventScript_Azalea_Gym_1_Lose::
	.string "You're the real thing!$"

Johto_Azalea_Gym_EventScript_Azalea_Gym_1_After::
	.string "The road ahead is yours.$"

Johto_Azalea_Gym_EventScript_Azalea_Gym_2::
	trainerbattle_single TRAINER_JOHTO_AZALEA_GYM_2, Johto_Azalea_Gym_EventScript_Azalea_Gym_2_Intro, Johto_Azalea_Gym_EventScript_Azalea_Gym_2_Lose
	msgbox Johto_Azalea_Gym_EventScript_Azalea_Gym_2_After, MSGBOX_AUTOCLOSE
	end

Johto_Azalea_Gym_EventScript_Azalea_Gym_2_Intro::
	.string "The LEADER is just ahead. First, me!$"

Johto_Azalea_Gym_EventScript_Azalea_Gym_2_Lose::
	.string "You're the real thing!$"

Johto_Azalea_Gym_EventScript_Azalea_Gym_2_After::
	.string "The road ahead is yours.$"

Johto_Azalea_Gym_EventScript_BUGSY::
	lock
	faceplayer
	goto_if_set FLAG_BADGE02_GET, Johto_Azalea_Gym_EventScript_BUGSY_Beaten
	callnative Saga_CountJohtoBadges
	goto_if_lt VAR_RESULT, 1, Johto_EventScript_NotYet
	msgbox Johto_Azalea_Gym_EventScript_BUGSY_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_JOHTO_BUGSY
	trainerbattle_no_intro TRAINER_JOHTO_BUGSY, Johto_Azalea_Gym_EventScript_BUGSY_Lose
	setflag FLAG_BADGE02_GET
	setflag FLAG_SAGA_JOHTO_GATE_AZALEA_W
	message Johto_Azalea_Gym_EventScript_BUGSY_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_SCIZORITE
Johto_Azalea_Gym_EventScript_BUGSY_Beaten::
	msgbox Johto_Azalea_Gym_EventScript_BUGSY_After, MSGBOX_DEFAULT
	release
	end

Johto_Azalea_Gym_EventScript_BUGSY_Intro::
	.string "I'm BUGSY! Nobody knows bug POKéMON\n"
	.string "like I do.\p"
	.string "My research will make me the\n"
	.string "authority. Come, be my data!$"

Johto_Azalea_Gym_EventScript_BUGSY_Lose::
	.string "Whoa, amazing! You know your\n"
	.string "POKéMON!$"

Johto_Azalea_Gym_EventScript_BUGSY_After::
	.string "The bugs in ILEX FOREST all face the\n"
	.string "same way. West. Toward the tower.$"

Johto_Azalea_Gym_EventScript_BUGSY_Badge::
	.string "{PLAYER} received the HIVEBADGE\n"
	.string "from BUGSY!$"

