Hisui_Templo_MapScripts::
	.byte 0

Hisui_Templo_EventScript_Sign1::
	msgbox Hisui_Templo_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Hisui_Templo_EventScript_Sign1_Text::
	.string "TEMPLO DE SINNOH\p"
	.string "Diante do deus de todos os começos.$"

Hisui_Templo_EventScript_Npc1::
	msgbox Hisui_Templo_EventScript_Npc1_Text, MSGBOX_NPC
	end

Hisui_Templo_EventScript_Npc1_Text::
	.string "Dois clãs, uma montanha, um deus.\n"
	.string "Levamos séculos para ver que era o\l"
	.string "mesmo.$"

Hisui_Templo_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_ARCANINE_HISUI, CRY_MODE_NORMAL
	msgbox Hisui_Templo_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Hisui_Templo_EventScript_Pet1_Text::
	.string "Grrr-au. (Guarda a escadaria.)$"

Hisui_Templo_EventScript_LegendArceus::
	lock
	faceplayer
	goto_if_unset FLAG_SYS_GAME_CLEAR, Hisui_Templo_EventScript_LegendArceus_Asleep
	setwildbattle SPECIES_ARCEUS, 61
	waitse
	playmoncry SPECIES_ARCEUS, CRY_MODE_ENCOUNTER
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
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, Regions_EventScript_Release
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, Regions_EventScript_Release
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, Hisui_Templo_EventScript_LegendArceus_Fainted
	setflag FLAG_HISUI_HIDE_ARCEUS
	release
	end

Hisui_Templo_EventScript_LegendArceus_Fainted::
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	clearflag FLAG_HISUI_HIDE_ARCEUS
	fadescreen FADE_FROM_BLACK
	msgbox Regions_Text_LegendFled, MSGBOX_DEFAULT
	release
	end

Hisui_Templo_EventScript_LegendArceus_Asleep::
	msgbox Hisui_Templo_EventScript_LegendArceus_Text, MSGBOX_DEFAULT
	release
	end

Hisui_Templo_EventScript_LegendArceus_Text::
	.string "Uma flauta toca sozinha. Degraus de luz\n"
	.string "sobem para onde não há mais montanha.\p"
	.string "Talvez ele desperte para quem for\n"
	.string "CAMPEÃO daqui.$"

