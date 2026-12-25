Unova_Rota11_MapScripts::
	.byte 0

Unova_Rota11_EventScript_Sign1::
	msgbox Unova_Rota11_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Unova_Rota11_EventScript_Sign1_Text::
	.string "ROTA 11\p"
	.string "Leste: baía de UNDELLA$"

Unova_Rota11_EventScript_T1::
	trainerbattle_single TRAINER_UNOVA_ROTA11_T1, Unova_Rota11_EventScript_T1_Intro, Unova_Rota11_EventScript_T1_Lose
	msgbox Unova_Rota11_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Unova_Rota11_EventScript_T1_Intro::
	.string "Cuidado, eu fico bravo quando perco!$"

Unova_Rota11_EventScript_T1_Lose::
	.string "Hum. Nem fiquei tão bravo.$"

Unova_Rota11_EventScript_T1_After::
	.string "Acho que estou crescendo.$"

Unova_Rota11_EventScript_T2::
	trainerbattle_single TRAINER_UNOVA_ROTA11_T2, Unova_Rota11_EventScript_T2_Intro, Unova_Rota11_EventScript_T2_Lose
	msgbox Unova_Rota11_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Unova_Rota11_EventScript_T2_Intro::
	.string "Rápido, antes que comece a chover!$"

Unova_Rota11_EventScript_T2_Lose::
	.string "Choveu em cima de mim.$"

Unova_Rota11_EventScript_T2_After::
	.string "Eu devia ter trazido um guarda-chuva.$"

Unova_Rota11_EventScript_T3::
	trainerbattle_single TRAINER_UNOVA_ROTA11_T3, Unova_Rota11_EventScript_T3_Intro, Unova_Rota11_EventScript_T3_Lose
	msgbox Unova_Rota11_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Unova_Rota11_EventScript_T3_Intro::
	.string "O meu time é pequeno, mas é família.$"

Unova_Rota11_EventScript_T3_Lose::
	.string "A família precisa de descanso.$"

Unova_Rota11_EventScript_T3_After::
	.string "Ninguém fica para trás. Nunca.$"

Unova_Rota11_EventScript_LegendTerrakion::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 7, Unova_Rota11_EventScript_LegendTerrakion_Asleep
	setwildbattle SPECIES_TERRAKION, 47
	waitse
	playmoncry SPECIES_TERRAKION, CRY_MODE_ENCOUNTER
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
	setflag FLAG_UNOVA_HIDE_TERRAKION
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, EventScript_RemoveStaticMon
	release
	end

Unova_Rota11_EventScript_LegendTerrakion_Asleep::
	msgbox Unova_Rota11_EventScript_LegendTerrakion_Text, MSGBOX_DEFAULT
	release
	end

Unova_Rota11_EventScript_LegendTerrakion_Text::
	.string "A rocha treme. Alguém derrubaria um\n"
	.string "castelo por um amigo.\p"
	.string "Talvez ele repare em você com 7\n"
	.string "INSÍGNIAS desta região.$"

Unova_Rota11_EventScript_Item1::
	finditem ITEM_DUSK_STONE
	end

Unova_Rota11_EventScript_Item2::
	finditem ITEM_DRAGON_SCALE
	end

