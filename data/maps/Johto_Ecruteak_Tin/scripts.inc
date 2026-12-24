Johto_Ecruteak_Tin_MapScripts::
	.byte 0

Johto_Ecruteak_Tin_EventScript_Ho_Oh::
	lock
	faceplayer
	callnative Saga_CountJohtoBadges
	goto_if_lt VAR_RESULT, 8, Johto_Ecruteak_Tin_EventScript_Ho_Oh_Asleep
	setwildbattle SPECIES_HO_OH, 50
	waitse
	playmoncry SPECIES_HO_OH, CRY_MODE_ENCOUNTER
	message Text_Gyaoo
	waitmessage
	waitmoncry
	delay 10
	playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
	waitbuttonpress
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, Johto_Ecruteak_Tin_EventScript_Ho_Oh_Stays
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, Johto_Ecruteak_Tin_EventScript_Ho_Oh_Stays
	setflag FLAG_SAGA_JOHTO_HIDE_HO_OH
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, EventScript_RemoveStaticMon
	release
	end

Johto_Ecruteak_Tin_EventScript_Ho_Oh_Stays::
	release
	end

Johto_Ecruteak_Tin_EventScript_Ho_Oh_Asleep::
	msgbox Johto_Ecruteak_Tin_EventScript_Ho_Oh_Text, MSGBOX_DEFAULT
	release
	end

Johto_Ecruteak_Tin_EventScript_Ho_Oh_Text::
	.string "It looks through you, listening to\n"
	.string "something far away.\p"
	.string "Perhaps with 8 JOHTO BADGES it\n"
	.string "would notice you.$"

