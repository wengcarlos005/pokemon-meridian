Kalos_Rota16_MapScripts::
	.byte 0

Kalos_Rota16_EventScript_Sign1::
	msgbox Kalos_Rota16_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Kalos_Rota16_EventScript_Sign1_Text::
	.string "ROTA 16\p"
	.string "Uma pousada velha e muito outono.\n"
	.string "Leste: ANISTAR$"

Kalos_Rota16_EventScript_T1::
	trainerbattle_single TRAINER_KALOS_ROTA16_T1, Kalos_Rota16_EventScript_T1_Intro, Kalos_Rota16_EventScript_T1_Lose
	msgbox Kalos_Rota16_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Kalos_Rota16_EventScript_T1_Intro::
	.string "O chão daqui treme quando alguém forte\n"
	.string "chega.$"

Kalos_Rota16_EventScript_T1_Lose::
	.string "Tremeu tudo!$"

Kalos_Rota16_EventScript_T1_After::
	.string "Ou será que era a minha perna?$"

Kalos_Rota16_EventScript_T2::
	trainerbattle_single TRAINER_KALOS_ROTA16_T2, Kalos_Rota16_EventScript_T2_Intro, Kalos_Rota16_EventScript_T2_Lose
	msgbox Kalos_Rota16_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Kalos_Rota16_EventScript_T2_Intro::
	.string "Shhh! Tem um POKéMON raro por aqui.$"

Kalos_Rota16_EventScript_T2_Lose::
	.string "Assustei todo mundo com o meu grito.$"

Kalos_Rota16_EventScript_T2_After::
	.string "Se você ouvir um barulhinho, é ele!$"

Kalos_Rota16_EventScript_T3::
	trainerbattle_single TRAINER_KALOS_ROTA16_T3, Kalos_Rota16_EventScript_T3_Intro, Kalos_Rota16_EventScript_T3_Lose
	msgbox Kalos_Rota16_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Kalos_Rota16_EventScript_T3_Intro::
	.string "Vou te mostrar como se faz nesta\n"
	.string "região!$"

Kalos_Rota16_EventScript_T3_Lose::
	.string "Aqui a gente também perde, às vezes.$"

Kalos_Rota16_EventScript_T3_After::
	.string "Volte sempre. Mas avise antes.$"

Kalos_Rota16_EventScript_T4::
	trainerbattle_single TRAINER_KALOS_ROTA16_T4, Kalos_Rota16_EventScript_T4_Intro, Kalos_Rota16_EventScript_T4_Lose
	msgbox Kalos_Rota16_EventScript_T4_After, MSGBOX_AUTOCLOSE
	end

Kalos_Rota16_EventScript_T4_Intro::
	.string "Eu estava esperando alguém melhor que\n"
	.string "o eco.$"

Kalos_Rota16_EventScript_T4_Lose::
	.string "O eco nunca me venceu.$"

Kalos_Rota16_EventScript_T4_After::
	.string "Olá-á-á! Viu? Ele é educado.$"

Kalos_Rota16_EventScript_LegendXerneas::
	lock
	faceplayer
	goto_if_unset FLAG_SYS_GAME_CLEAR, Kalos_Rota16_EventScript_LegendXerneas_Asleep
	setwildbattle SPECIES_XERNEAS, 67
	waitse
	playmoncry SPECIES_XERNEAS, CRY_MODE_ENCOUNTER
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
	setflag FLAG_KALOS_HIDE_XERNEAS
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, EventScript_RemoveStaticMon
	release
	end

Kalos_Rota16_EventScript_LegendXerneas_Asleep::
	msgbox Kalos_Rota16_EventScript_LegendXerneas_Text, MSGBOX_DEFAULT
	release
	end

Kalos_Rota16_EventScript_LegendXerneas_Text::
	.string "Uma árvore branca, sem folhas, e um\n"
	.string "calor de vida nova.\p"
	.string "Talvez ele desperte para quem for\n"
	.string "CAMPEÃO daqui.$"

Kalos_Rota16_EventScript_Item1::
	finditem ITEM_LEAF_STONE
	end

Kalos_Rota16_EventScript_Item2::
	finditem ITEM_RARE_CANDY
	end

