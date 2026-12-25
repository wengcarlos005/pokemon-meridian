Kalos_Rota18_MapScripts::
	.byte 0

Kalos_Rota18_EventScript_Sign1::
	msgbox Kalos_Rota18_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Kalos_Rota18_EventScript_Sign1_Text::
	.string "ROTA 18\p"
	.string "Trilho velho da mina. Sul: COURIWAY$"

Kalos_Rota18_EventScript_T1::
	trainerbattle_single TRAINER_KALOS_ROTA18_T1, Kalos_Rota18_EventScript_T1_Intro, Kalos_Rota18_EventScript_T1_Lose
	msgbox Kalos_Rota18_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Kalos_Rota18_EventScript_T1_Intro::
	.string "Você anda como quem já venceu muita\n"
	.string "gente.$"

Kalos_Rota18_EventScript_T1_Lose::
	.string "Mais uma para a sua lista.$"

Kalos_Rota18_EventScript_T1_After::
	.string "Continue. Eu torço por você.$"

Kalos_Rota18_EventScript_T2::
	trainerbattle_single TRAINER_KALOS_ROTA18_T2, Kalos_Rota18_EventScript_T2_Intro, Kalos_Rota18_EventScript_T2_Lose
	msgbox Kalos_Rota18_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Kalos_Rota18_EventScript_T2_Intro::
	.string "O silêncio daqui é bom para pensar... e\n"
	.string "lutar!$"

Kalos_Rota18_EventScript_T2_Lose::
	.string "Pensei pouco, lutei menos.$"

Kalos_Rota18_EventScript_T2_After::
	.string "Escute. Nem uma folha.$"

Kalos_Rota18_EventScript_T3::
	trainerbattle_single TRAINER_KALOS_ROTA18_T3, Kalos_Rota18_EventScript_T3_Intro, Kalos_Rota18_EventScript_T3_Lose
	msgbox Kalos_Rota18_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Kalos_Rota18_EventScript_T3_Intro::
	.string "Diga as suas últimas palavras... de\n"
	.string "incentivo!$"

Kalos_Rota18_EventScript_T3_Lose::
	.string "Que palavras duras!$"

Kalos_Rota18_EventScript_T3_After::
	.string "Obrigado pela força. Literalmente.$"

Kalos_Rota18_EventScript_LegendYveltal::
	lock
	faceplayer
	goto_if_unset FLAG_SYS_GAME_CLEAR, Kalos_Rota18_EventScript_LegendYveltal_Asleep
	setwildbattle SPECIES_YVELTAL, 67
	waitse
	playmoncry SPECIES_YVELTAL, CRY_MODE_ENCOUNTER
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
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, Kalos_Rota18_EventScript_LegendYveltal_Fainted
	setflag FLAG_KALOS_HIDE_YVELTAL
	release
	end

Kalos_Rota18_EventScript_LegendYveltal_Fainted::
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	clearflag FLAG_KALOS_HIDE_YVELTAL
	fadescreen FADE_FROM_BLACK
	msgbox Regions_Text_LegendFled, MSGBOX_DEFAULT
	release
	end

Kalos_Rota18_EventScript_LegendYveltal_Asleep::
	msgbox Kalos_Rota18_EventScript_LegendYveltal_Text, MSGBOX_DEFAULT
	release
	end

Kalos_Rota18_EventScript_LegendYveltal_Text::
	.string "Um casulo vermelho pulsa entre as\n"
	.string "pedras. A grama em volta não cresce.\p"
	.string "Talvez ele desperte para quem for\n"
	.string "CAMPEÃO daqui.$"

Kalos_Rota18_EventScript_Item1::
	finditem ITEM_HARD_STONE
	end

Kalos_Rota18_EventScript_Item2::
	finditem ITEM_METAL_POWDER
	end

