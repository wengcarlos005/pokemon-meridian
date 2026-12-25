Alola_Canion_Altar_MapScripts::
	.byte 0

Alola_Canion_Altar_EventScript_G1::
	trainerbattle_single TRAINER_ALOLA_ALTAR_G1, Alola_Canion_Altar_EventScript_G1_Intro, Alola_Canion_Altar_EventScript_G1_Lose
	msgbox Alola_Canion_Altar_EventScript_G1_After, MSGBOX_AUTOCLOSE
	end

Alola_Canion_Altar_EventScript_G1_Intro::
	.string "GUZMA: Não vai lá! Eu tentei pegar uma\n"
	.string "daquelas coisas e ela mexeu na minha\l"
	.string "cabeça!\p"
	.string "Se você não aguenta o GUZMA, não\n"
	.string "aguenta aquilo!$"

Alola_Canion_Altar_EventScript_G1_Lose::
	.string "GUZMA: ...Então vai. Traz ela de volta.\n"
	.string "Por favor.$"

Alola_Canion_Altar_EventScript_G1_After::
	.string "GUZMA: Ela me chamou de filho uma vez.\n"
	.string "Uma vez.$"

Alola_Canion_Altar_EventScript_Boss::
	lock
	faceplayer
	msgbox Alola_Canion_Altar_EventScript_Boss_Text, MSGBOX_DEFAULT
	goto_if_defeated TRAINER_ALOLA_TALE_ALTAR, Alola_Canion_Altar_EventScript_Boss_F1
	trainerbattle_no_intro TRAINER_ALOLA_TALE_ALTAR, Alola_Canion_Altar_EventScript_Boss_F1_Lose
Alola_Canion_Altar_EventScript_Boss_F1::
	msgbox Alola_Canion_Altar_EventScript_Boss_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	removeobject 1
	setflag FLAG_ALOLA_TALE_ALTAR
	fadescreen FADE_FROM_BLACK
	release
	end

Alola_Canion_Altar_EventScript_Boss_Text::
	.string "LILLIE toca a flauta. O casulo se parte:\n"
	.string "o sol e a lua se abrem no céu de\l"
	.string "ULTRAESPAÇO!\p"
	.string "LUSAMINE está dentro da criatura de\n"
	.string "vidro. Os olhos dela não são mais os\l"
	.string "dela.\p"
	.string "LUSAMINE: NINGUÉM VAI TIRAR ISTO DE\n"
	.string "MIM!\p"
	.string "LILLIE: Mãe! Filhos não são enfeite! Eu\n"
	.string "sou uma pessoa!$"

Alola_Canion_Altar_EventScript_Boss_F1_Lose::
	.string "LUSAMINE: Eu só queria... ser amada...$"

Alola_Canion_Altar_EventScript_Boss_After::
	.string "A luz separa as duas. A criatura foge\n"
	.string "para o escuro.\p"
	.string "LUSAMINE: LILLIE... você ficou... tão\n"
	.string "bonita...\p"
	.string "LILLIE: Obrigada. Por tudo. Vou levar a\n"
	.string "mamãe para KANTO, para ela sarar.\p"
	.string "O sol e a lua olham para você. Eles\n"
	.string "esperam.$"

Alola_Canion_Altar_EventScript_LegendSolgaleo::
	lock
	faceplayer
	goto_if_unset FLAG_ALOLA_TALE_ALTAR, Alola_Canion_Altar_EventScript_LegendSolgaleo_Asleep
	setwildbattle SPECIES_SOLGALEO, 53
	waitse
	playmoncry SPECIES_SOLGALEO, CRY_MODE_ENCOUNTER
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
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, Alola_Canion_Altar_EventScript_LegendSolgaleo_Fainted
	setflag FLAG_ALOLA_HIDE_SOLGALEO
	release
	end

Alola_Canion_Altar_EventScript_LegendSolgaleo_Fainted::
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	clearflag FLAG_ALOLA_HIDE_SOLGALEO
	fadescreen FADE_FROM_BLACK
	msgbox Regions_Text_LegendFled, MSGBOX_DEFAULT
	release
	end

Alola_Canion_Altar_EventScript_LegendSolgaleo_Asleep::
	msgbox Alola_Canion_Altar_EventScript_LegendSolgaleo_Text, MSGBOX_DEFAULT
	release
	end

Alola_Canion_Altar_EventScript_LegendSolgaleo_Text::
	.string "Um leão de luz, deitado no degrau do sol.$"

Alola_Canion_Altar_EventScript_LegendLunala::
	lock
	faceplayer
	goto_if_unset FLAG_ALOLA_TALE_ALTAR, Alola_Canion_Altar_EventScript_LegendLunala_Asleep
	setwildbattle SPECIES_LUNALA, 53
	waitse
	playmoncry SPECIES_LUNALA, CRY_MODE_ENCOUNTER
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
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, Alola_Canion_Altar_EventScript_LegendLunala_Fainted
	setflag FLAG_ALOLA_HIDE_LUNALA
	release
	end

Alola_Canion_Altar_EventScript_LegendLunala_Fainted::
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	clearflag FLAG_ALOLA_HIDE_LUNALA
	fadescreen FADE_FROM_BLACK
	msgbox Regions_Text_LegendFled, MSGBOX_DEFAULT
	release
	end

Alola_Canion_Altar_EventScript_LegendLunala_Asleep::
	msgbox Alola_Canion_Altar_EventScript_LegendLunala_Text, MSGBOX_DEFAULT
	release
	end

Alola_Canion_Altar_EventScript_LegendLunala_Text::
	.string "Um morcego de noite pura, no degrau da\n"
	.string "lua.$"

