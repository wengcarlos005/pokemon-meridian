Johto_Blackthorn_Gym_MapScripts::
	.byte 0

Johto_Blackthorn_Gym_EventScript_Blackthorn_Gym_1::
	trainerbattle_single TRAINER_JOHTO_BLACKTHORN_GYM_1, Johto_Blackthorn_Gym_EventScript_Blackthorn_Gym_1_Intro, Johto_Blackthorn_Gym_EventScript_Blackthorn_Gym_1_Lose
	msgbox Johto_Blackthorn_Gym_EventScript_Blackthorn_Gym_1_After, MSGBOX_AUTOCLOSE
	end

Johto_Blackthorn_Gym_EventScript_Blackthorn_Gym_1_Intro::
	.string "The LEADER is just ahead. First, me!$"

Johto_Blackthorn_Gym_EventScript_Blackthorn_Gym_1_Lose::
	.string "You're the real thing!$"

Johto_Blackthorn_Gym_EventScript_Blackthorn_Gym_1_After::
	.string "The road ahead is yours.$"

Johto_Blackthorn_Gym_EventScript_Blackthorn_Gym_2::
	trainerbattle_single TRAINER_JOHTO_BLACKTHORN_GYM_2, Johto_Blackthorn_Gym_EventScript_Blackthorn_Gym_2_Intro, Johto_Blackthorn_Gym_EventScript_Blackthorn_Gym_2_Lose
	msgbox Johto_Blackthorn_Gym_EventScript_Blackthorn_Gym_2_After, MSGBOX_AUTOCLOSE
	end

Johto_Blackthorn_Gym_EventScript_Blackthorn_Gym_2_Intro::
	.string "The LEADER is just ahead. First, me!$"

Johto_Blackthorn_Gym_EventScript_Blackthorn_Gym_2_Lose::
	.string "You're the real thing!$"

Johto_Blackthorn_Gym_EventScript_Blackthorn_Gym_2_After::
	.string "The road ahead is yours.$"

Johto_Blackthorn_Gym_EventScript_CLAIR::
	lock
	faceplayer
	goto_if_set FLAG_BADGE08_GET, Johto_Blackthorn_Gym_EventScript_CLAIR_Beaten
	callnative Saga_CountJohtoBadges
	goto_if_lt VAR_RESULT, 7, Johto_EventScript_NotYet
	msgbox Johto_Blackthorn_Gym_EventScript_CLAIR_Intro, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_JOHTO_CLAIR
	trainerbattle_no_intro TRAINER_JOHTO_CLAIR, Johto_Blackthorn_Gym_EventScript_CLAIR_Lose
	setflag FLAG_BADGE08_GET
	setflag FLAG_SAGA_JOHTO_GATE_NEWBARK_E
	message Johto_Blackthorn_Gym_EventScript_CLAIR_Badge
	waitmessage
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	giveitem ITEM_DRAGONINITE
Johto_Blackthorn_Gym_EventScript_CLAIR_Beaten::
	msgbox Johto_Blackthorn_Gym_EventScript_CLAIR_After, MSGBOX_DEFAULT
	release
	end

Johto_Blackthorn_Gym_EventScript_CLAIR_Intro::
	.string "I am CLAIR, the world's best dragon\n"
	.string "master.\p"
	.string "Do you still want to take me on?\n"
	.string "Fine. No holding back!$"

Johto_Blackthorn_Gym_EventScript_CLAIR_Lose::
	.string "I lost? I don't believe it. There\n"
	.string "must be some mistake…$"

Johto_Blackthorn_Gym_EventScript_CLAIR_After::
	.string "…All right. You earned it. My cousin\n"
	.string "LANCE waits at the end of SILVER\p"
	.string "PATH, east of NEW BARK.$"

Johto_Blackthorn_Gym_EventScript_CLAIR_Badge::
	.string "{PLAYER} received the RISINGBADGE\n"
	.string "from CLAIR!$"

