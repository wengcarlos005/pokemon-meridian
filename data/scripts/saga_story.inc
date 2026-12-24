@ Main story of the saga. VAR_SAGA_CHAPTER:
@ 0 start, 1 met Linden (Route 3), 2 beat Vesper at Mt. Moon, 3 beat Vesper in Vermilion

Saga_EventScript_MeetLinden::
	lockall
	playse SE_PIN
	applymovement LOCALID_ROUTE3_LINDEN, Common_Movement_ExclamationMark
	waitmovement 0
	delay 30
	msgbox Saga_Text_Linden1, MSGBOX_DEFAULT
	giveitem ITEM_ANCHOR_COMPASS
	goto_if_eq VAR_RESULT, FALSE, Saga_EventScript_Close
	msgbox Saga_Text_Linden2, MSGBOX_DEFAULT
	giveitem ITEM_EXP_SHARE
	msgbox Saga_Text_Linden3, MSGBOX_DEFAULT
	setflag FLAG_SAGA_MET_LINDEN
	setvar VAR_SAGA_CHAPTER, 1
	goto Saga_EventScript_Close

Saga_EventScript_LindenRoute3::
	msgbox Saga_Text_Linden3, MSGBOX_NPC
	end

Saga_EventScript_VesperMtMoon::
	lockall
	playbgm MUS_ENCOUNTER_COOL, FALSE
	applymovement LOCALID_ROUTE4_VESPER, Common_Movement_ExclamationMark
	waitmovement 0
	delay 30
	msgbox Saga_Text_VesperMoon1, MSGBOX_DEFAULT
	setvar VAR_LAST_TALKED, LOCALID_ROUTE4_VESPER
	trainerbattle_no_intro TRAINER_VESPER_MT_MOON, Saga_Text_VesperMoonLose
	msgbox Saga_Text_VesperMoon2, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_SAGA_VESPER_MT_MOON
	setvar VAR_SAGA_CHAPTER, 2
	fadescreenswapbuffers FADE_TO_BLACK
	setflag FLAG_SAGA_HIDE_VESPER_MT_MOON
	setflag FLAG_SAGA_HIDE_LINDEN_PEWTER
	removeobject LOCALID_ROUTE4_VESPER
	fadescreenswapbuffers FADE_FROM_BLACK
	fadedefaultbgm
	releaseall
	end

@ Called on transition: characters of chapter 3 wait until the S.S. Anne has left.
Saga_EventScript_VermilionTransition::
	setflag FLAG_SAGA_HIDE_VESPER_VERMILION
	setflag FLAG_SAGA_HIDE_LINDEN_VERMILION
	setflag FLAG_SAGA_HIDE_MERIDIAN_SAILOR
	call_if_set FLAG_SAGA_SHIP_UNLOCKED, Saga_EventScript_ShowMeridianSailor
	goto_if_ne VAR_SAGA_CHAPTER, 2, Saga_EventScript_Return
	goto_if_lt VAR_MAP_SCENE_VERMILION_CITY, 2, Saga_EventScript_Return
	clearflag FLAG_SAGA_HIDE_VESPER_VERMILION
	clearflag FLAG_SAGA_HIDE_LINDEN_VERMILION
Saga_EventScript_Return::
	return

Saga_EventScript_ShowMeridianSailor::
	clearflag FLAG_SAGA_HIDE_MERIDIAN_SAILOR
	return

Saga_EventScript_VesperVermilionTrigger::
	goto_if_lt VAR_MAP_SCENE_VERMILION_CITY, 2, Saga_EventScript_End
Saga_EventScript_VesperVermilion::
	lockall
	playbgm MUS_ENCOUNTER_COOL, FALSE
	msgbox Saga_Text_VesperHarbor1, MSGBOX_DEFAULT
	setvar VAR_LAST_TALKED, LOCALID_VERMILION_VESPER
	trainerbattle_no_intro TRAINER_VESPER_VERMILION, Saga_Text_VesperHarborLose
	msgbox Saga_Text_VesperHarbor2, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_SAGA_VESPER_VERMILION
	setflag FLAG_SAGA_SHIP_UNLOCKED
	setvar VAR_SAGA_CHAPTER, 3
	fadescreenswapbuffers FADE_TO_BLACK
	setflag FLAG_SAGA_HIDE_VESPER_VERMILION
	removeobject LOCALID_VERMILION_VESPER
	clearflag FLAG_SAGA_HIDE_MERIDIAN_SAILOR
	fadescreenswapbuffers FADE_FROM_BLACK
	fadedefaultbgm
	msgbox Saga_Text_LindenHarbor, MSGBOX_DEFAULT
	closemessage
	warp MAP_SS_MERIDIAN_DECK, 10, 9
	waitstate
	releaseall
Saga_EventScript_End::
	end

Saga_EventScript_LindenVermilion::
	msgbox Saga_Text_LindenWarns, MSGBOX_NPC
	end

Saga_EventScript_BoardMeridian::
	lock
	faceplayer
	msgbox Saga_Text_Board, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, Saga_EventScript_Close
	closemessage
	warp MAP_SS_MERIDIAN_DECK, 14, 10
	waitstate
	release
	end

@ First arrival in Hoenn. Runs on the transition into Littleroot, so FLAG_SYS_* already
@ resolve to the Hoenn bank. The moving truck intro is skipped: the player came by ship.
Saga_EventScript_StartHoenn::
	call EventScript_ResetAllMapFlags
	setflag FLAG_SAGA_HOENN_STARTED
	setrespawn HEAL_LOCATION_OLDALE_TOWN
	setflag FLAG_SYS_POKEMON_GET
	setflag FLAG_SYS_POKEDEX_GET
	setflag FLAG_SYS_NATIONAL_DEX
	setflag FLAG_SYS_B_DASH
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_TRUCK
	setflag FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_TRUCK
	setflag FLAG_HIDE_LITTLEROOT_TOWN_MOM_OUTSIDE
	setvar VAR_LITTLEROOT_INTRO_STATE, 7
	setvar VAR_LITTLEROOT_HOUSES_STATE_BRENDAN, 2
	setvar VAR_LITTLEROOT_HOUSES_STATE_MAY, 2
	setvar VAR_LITTLEROOT_RIVAL_STATE, 3
	setvar VAR_LITTLEROOT_TOWN_STATE, 1
	return

@ First minutes of a later episode, with the save of the previous one already converted.
@ The region itself sets its own flags when the player lands (see Saga_EventScript_StartHoenn).
Saga_EventScript_StartEpisode::
	setflag FLAG_SYS_POKEMON_GET
	setflag FLAG_SYS_POKEDEX_GET
	setflag FLAG_SYS_NATIONAL_DEX
	setflag FLAG_SYS_B_DASH
	end

Saga_Text_Linden1:
	.string "WOMAN: Wait! Don't step on the line!\p"
	.string "…Oh. You can't see it. Nobody can.\n"
	.string "But it moved when you walked in!\p"
	.string "I'm PROF. LINDEN. I study MERIDIANS:\n"
	.string "the threads that tie the regions.\p"
	.string "Each one hangs from a legendary\n"
	.string "POKéMON. And they're coming loose.\p"
	.string "This needle has never pointed at a\n"
	.string "person before. Please, take it.$"
Saga_Text_Linden2:
	.string "LINDEN: Befriend a legend and the\n"
	.string "COMPASS will tell you what changes.\p"
	.string "Oh, and this. Your team will need to\n"
	.string "grow together.$"
Saga_Text_Linden3:
	.string "LINDEN: People in gray coats went\n"
	.string "into MT. MOON, carrying a map.\p"
	.string "They call themselves CARTOGRAPHERS.\n"
	.string "Be careful on the other side.$"
Saga_Text_VesperMoon1:
	.string "???: That needle… So LINDEN finally\n"
	.string "found somebody to carry it.\p"
	.string "I'm VESPER. I draw maps of places\n"
	.string "that are going to disappear.\p"
	.string "I won't take it from you. I just want\n"
	.string "to see if you deserve it.$"
Saga_Text_VesperMoonLose:
	.string "VESPER: Hm. It wasn't pointing at you\n"
	.string "by mistake.$"
Saga_Text_VesperMoon2:
	.string "VESPER: Legends hold the world up,\n"
	.string "she told you. Did she tell you what\l"
	.string "happens when one lets go?\p"
	.string "Ask her about the town of HOLLOW.\n"
	.string "It isn't on any map. I checked.$"
Saga_Text_VesperHarbor1:
	.string "LINDEN: VESPER, stop! That is only\n"
	.string "a kid with a compass!$"
Saga_Text_VesperHarborLose:
	.string "VESPER: …You fight like someone who\n"
	.string "still expects to win.$"
Saga_Text_VesperHarbor2:
	.string "VESPER: We will cut the lines before\n"
	.string "they snap, one region at a time.\p"
	.string "Nobody else will fall with them. If\n"
	.string "you have a better idea, hurry up.$"
Saga_Text_LindenHarbor:
	.string "LINDEN: She was my best student.\n"
	.string "HOLLOW was her home.\p"
	.string "I built a ship to follow the lines.\n"
	.string "Come aboard the S.S. MERIDIAN!$"
Saga_Text_LindenWarns:
	.string "LINDEN: That's VESPER over there…\n"
	.string "Please, talk to her.$"
Saga_Text_Board:
	.string "The S.S. MERIDIAN is at anchor.\n"
	.string "Want to come aboard?$"

	.align 2
