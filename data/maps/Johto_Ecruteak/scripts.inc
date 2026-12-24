Johto_Ecruteak_MapScripts::
	.byte 0

Johto_Ecruteak_EventScript_Sign1::
	msgbox Johto_Ecruteak_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Johto_Ecruteak_EventScript_Sign1_Text::
	.string "TIN TOWER\n"
	.string "A bird of seven colours once landed\n"
	.string "on its roof.$"

Johto_Ecruteak_EventScript_Sign2::
	msgbox Johto_Ecruteak_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Johto_Ecruteak_EventScript_Sign2_Text::
	.string "ECRUTEAK CITY GYM\n"
	.string "LEADER: MORTY\p"
	.string "The mystic seer of the future!$"

Johto_Ecruteak_EventScript_Sign3::
	msgbox Johto_Ecruteak_EventScript_Sign3_Text, MSGBOX_SIGN
	end

Johto_Ecruteak_EventScript_Sign3_Text::
	.string "ECRUTEAK CITY\n"
	.string "Where the past meets the present.$"

Johto_Ecruteak_EventScript_GateW::
	msgbox Johto_Ecruteak_EventScript_GateW_Text, MSGBOX_NPC
	end

Johto_Ecruteak_EventScript_GateW_Text::
	.string "Sorry! The road ahead shook apart last\n"
	.string "night. The crew only lets strong\p"
	.string "TRAINERS through: 4 JOHTO BADGES.$"

Johto_Ecruteak_EventScript_GateE::
	msgbox Johto_Ecruteak_EventScript_GateE_Text, MSGBOX_NPC
	end

Johto_Ecruteak_EventScript_GateE_Text::
	.string "Sorry! The road ahead shook apart last\n"
	.string "night. The crew only lets strong\p"
	.string "TRAINERS through: 6 JOHTO BADGES.$"

Johto_Ecruteak_EventScript_Npc1::
	msgbox Johto_Ecruteak_EventScript_Npc1_Text, MSGBOX_NPC
	end

Johto_Ecruteak_EventScript_Npc1_Text::
	.string "Two towers, two birds. One burned.\n"
	.string "The three who died there run still.$"

Johto_Ecruteak_EventScript_Silver::
	lock
	faceplayer
	msgbox Johto_Ecruteak_EventScript_Silver_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_JOHTO_SILVER_2, Johto_Ecruteak_EventScript_Silver_Lose
	msgbox Johto_Ecruteak_EventScript_Silver_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_SAGA_JOHTO_SILVER_2
	fadescreen FADE_FROM_BLACK
	release
	end

Johto_Ecruteak_EventScript_Silver_Intro::
	.string "You again. That song in the tower…\n"
	.string "my father used to hum it.\p"
	.string "Forget I said that. Battle!$"

Johto_Ecruteak_EventScript_Silver_Lose::
	.string "Why? I drove them so hard…$"

Johto_Ecruteak_EventScript_Silver_After::
	.string "SILVER: A man in a cape told me I\n"
	.string "have no love for my POKéMON.\p"
	.string "What would he know.$"

