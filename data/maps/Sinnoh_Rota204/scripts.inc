Sinnoh_Rota204_MapScripts::
	.byte 0

Sinnoh_Rota204_EventScript_Sign1::
	msgbox Sinnoh_Rota204_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Sinnoh_Rota204_EventScript_Sign1_Text::
	.string "ROTA 204\p"
	.string "BOSQUE DE ETERNA ao norte. Não ande só!$"

Sinnoh_Rota204_EventScript_T1::
	trainerbattle_single TRAINER_SINNOH_ROTA204_T1, Sinnoh_Rota204_EventScript_T1_Intro, Sinnoh_Rota204_EventScript_T1_Lose
	msgbox Sinnoh_Rota204_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Rota204_EventScript_T1_Intro::
	.string "Vamos ver se o seu laço é de verdade!$"

Sinnoh_Rota204_EventScript_T1_Lose::
	.string "É de verdade, sim.$"

Sinnoh_Rota204_EventScript_T1_After::
	.string "Cuide deles. Eles cuidam de você.$"

Sinnoh_Rota204_EventScript_T2::
	trainerbattle_single TRAINER_SINNOH_ROTA204_T2, Sinnoh_Rota204_EventScript_T2_Intro, Sinnoh_Rota204_EventScript_T2_Lose
	msgbox Sinnoh_Rota204_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Rota204_EventScript_T2_Intro::
	.string "Peguei o ônibus errado e vim parar aqui.$"

Sinnoh_Rota204_EventScript_T2_Lose::
	.string "Hoje nada dá certo.$"

Sinnoh_Rota204_EventScript_T2_After::
	.string "Pelo menos a paisagem é linda.$"

Sinnoh_Rota204_EventScript_T3::
	trainerbattle_single TRAINER_SINNOH_ROTA204_T3, Sinnoh_Rota204_EventScript_T3_Intro, Sinnoh_Rota204_EventScript_T3_Lose
	msgbox Sinnoh_Rota204_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Rota204_EventScript_T3_Intro::
	.string "Cuidado, eu fico bravo quando perco!$"

Sinnoh_Rota204_EventScript_T3_Lose::
	.string "Hum. Nem fiquei tão bravo.$"

Sinnoh_Rota204_EventScript_T3_After::
	.string "Acho que estou crescendo.$"

Sinnoh_Rota204_EventScript_T4::
	trainerbattle_single TRAINER_SINNOH_ROTA204_T4, Sinnoh_Rota204_EventScript_T4_Intro, Sinnoh_Rota204_EventScript_T4_Lose
	msgbox Sinnoh_Rota204_EventScript_T4_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Rota204_EventScript_T4_Intro::
	.string "Meus POKéMON estavam com saudade de\n"
	.string "batalha.$"

Sinnoh_Rota204_EventScript_T4_Lose::
	.string "Agora estão com saudade da cama.$"

Sinnoh_Rota204_EventScript_T4_After::
	.string "Eles gostaram de você. Eu também.$"

Sinnoh_Rota204_EventScript_LegendMesprit::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 5, Sinnoh_Rota204_EventScript_LegendMesprit_Asleep
	setwildbattle SPECIES_MESPRIT, 40
	waitse
	playmoncry SPECIES_MESPRIT, CRY_MODE_ENCOUNTER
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
	setflag FLAG_SINNOH_HIDE_MESPRIT
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, EventScript_RemoveStaticMon
	release
	end

Sinnoh_Rota204_EventScript_LegendMesprit_Asleep::
	msgbox Sinnoh_Rota204_EventScript_LegendMesprit_Text, MSGBOX_DEFAULT
	release
	end

Sinnoh_Rota204_EventScript_LegendMesprit_Text::
	.string "No meio do lago, uma luz rosa sobe e\n"
	.string "desce, como se respirasse.\p"
	.string "Talvez ele repare em você com 5\n"
	.string "INSÍGNIAS desta região.$"

Sinnoh_Rota204_EventScript_Item1::
	finditem ITEM_LEAF_STONE
	end

Sinnoh_Rota204_EventScript_Item2::
	finditem ITEM_HONEY
	end

