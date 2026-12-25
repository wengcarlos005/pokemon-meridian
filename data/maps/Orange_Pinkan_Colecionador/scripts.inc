Orange_Pinkan_Colecionador_MapScripts::
	.byte 0

Orange_Pinkan_Colecionador_EventScript_Boss::
	lock
	faceplayer
	msgbox Orange_Pinkan_Colecionador_EventScript_Boss_Text, MSGBOX_DEFAULT
	goto_if_defeated TRAINER_ORANGE_TALE_COLECIONADOR, Orange_Pinkan_Colecionador_EventScript_Boss_F1
	trainerbattle_no_intro TRAINER_ORANGE_TALE_COLECIONADOR, Orange_Pinkan_Colecionador_EventScript_Boss_F1_Lose
Orange_Pinkan_Colecionador_EventScript_Boss_F1::
	msgbox Orange_Pinkan_Colecionador_EventScript_Boss_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_ORANGE_TALE_COLECIONADOR
	fadescreen FADE_FROM_BLACK
	release
	end

Orange_Pinkan_Colecionador_EventScript_Boss_Text::
	.string "LAWRENCE: Bem-vindo ao meu museu\n"
	.string "voador. Não toque em nada.\p"
	.string "FOGO, GELO e RAIO já estão na vitrine.\n"
	.string "Falta a peça central: a FERA DO MAR, que\l"
	.string "vem quando as três brigam.\p"
	.string "Você não é raro. Saia da minha\n"
	.string "exposição.$"

Orange_Pinkan_Colecionador_EventScript_Boss_F1_Lose::
	.string "LAWRENCE: A minha coleção... começou\n"
	.string "com uma figurinha de MEW.$"

Orange_Pinkan_Colecionador_EventScript_Boss_After::
	.string "As jaulas se abrem, e o navio cai\n"
	.string "devagar no mar!\p"
	.string "Uma canção sobe das ondas. O oceano\n"
	.string "para para ouvir.\p"
	.string "A FERA DO MAR olha para você. A profecia\n"
	.string "estava certa.$"

Orange_Pinkan_Colecionador_EventScript_LegendLugia::
	lock
	faceplayer
	goto_if_unset FLAG_ORANGE_TALE_COLECIONADOR, Orange_Pinkan_Colecionador_EventScript_LegendLugia_Asleep
	setwildbattle SPECIES_LUGIA, 52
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
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, Regions_EventScript_Release
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, Regions_EventScript_Release
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, Orange_Pinkan_Colecionador_EventScript_LegendLugia_Fainted
	setflag FLAG_ORANGE_HIDE_LUGIA
	release
	end

Orange_Pinkan_Colecionador_EventScript_LegendLugia_Fainted::
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	clearflag FLAG_ORANGE_HIDE_LUGIA
	fadescreen FADE_FROM_BLACK
	msgbox Regions_Text_LegendFled, MSGBOX_DEFAULT
	release
	end

Orange_Pinkan_Colecionador_EventScript_LegendLugia_Asleep::
	msgbox Orange_Pinkan_Colecionador_EventScript_LegendLugia_Text, MSGBOX_DEFAULT
	release
	end

Orange_Pinkan_Colecionador_EventScript_LegendLugia_Text::
	.string "Uma sombra prateada nada sob o casco,\n"
	.string "cantando.$"

