Johto_Cianwood_MapScripts::
	.byte 0

Johto_Cianwood_EventScript_Locked::
	msgbox Regions_Text_Locked, MSGBOX_SIGN
	end

Johto_Cianwood_EventScript_Sign1::
	msgbox Johto_Cianwood_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Johto_Cianwood_EventScript_Sign1_Text::
	.string "GINÁSIO DE CIANWOOD CITY LÍDER: CHUCK\p"
	.string "Os punhos dele falam por si!$"

Johto_Cianwood_EventScript_Sign2::
	msgbox Johto_Cianwood_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Johto_Cianwood_EventScript_Sign2_Text::
	.string "CIANWOOD CITY Um porto cercado por\n"
	.string "mares bravios.$"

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
	.string "Ele olha através de você, ouvindo algo\n"
	.string "muito distante.\p"
	.string "Talvez com 8 INSÍGNIAS DE JOHTO ele\n"
	.string "note você.$"

