Johto_Cianwood_MapScripts::
	.byte 0

Johto_Cianwood_EventScript_Sign1::
	msgbox Johto_Cianwood_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Johto_Cianwood_EventScript_Sign1_Text::
	.string "CIANWOOD CITY GYM\n"
	.string "LEADER: CHUCK\p"
	.string "His roaring fists do the talking!$"

Johto_Cianwood_EventScript_Sign2::
	msgbox Johto_Cianwood_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Johto_Cianwood_EventScript_Sign2_Text::
	.string "CIANWOOD CITY\n"
	.string "A port surrounded by rough seas.$"

Johto_Cianwood_EventScript_Lugia::
	lock
	faceplayer
	callnative Saga_CountJohtoBadges
	goto_if_lt VAR_RESULT, 8, Johto_Cianwood_EventScript_Lugia_Asleep
	setwildbattle SPECIES_LUGIA, 50
	waitse
	playmoncry SPECIES_LUGIA, CRY_MODE_ENCOUNTER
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
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, Johto_Cianwood_EventScript_Lugia_Stays
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, Johto_Cianwood_EventScript_Lugia_Stays
	setflag FLAG_SAGA_JOHTO_HIDE_LUGIA
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, EventScript_RemoveStaticMon
	release
	end

Johto_Cianwood_EventScript_Lugia_Stays::
	release
	end

Johto_Cianwood_EventScript_Lugia_Asleep::
	msgbox Johto_Cianwood_EventScript_Lugia_Text, MSGBOX_DEFAULT
	release
	end

Johto_Cianwood_EventScript_Lugia_Text::
	.string "It looks through you, listening to\n"
	.string "something far away.\p"
	.string "Perhaps with 8 JOHTO BADGES it\n"
	.string "would notice you.$"

