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
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, Unova_Rota11_EventScript_LegendTerrakion_Fainted
	setflag FLAG_UNOVA_HIDE_TERRAKION
	release
	end

Unova_Rota11_EventScript_LegendTerrakion_Fainted::
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	clearflag FLAG_UNOVA_HIDE_TERRAKION
	fadescreen FADE_FROM_BLACK
	msgbox Regions_Text_LegendFled, MSGBOX_DEFAULT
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

Unova_Rota11_EventScript_TaleSantuario::
	lock
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 8, Unova_Rota11_EventScript_TaleSantuario_Asleep
	goto_if_unset FLAG_UNOVA_RIFT_TORNADUS_INCARNATE, Unova_Rota11_EventScript_TaleSantuario_0
	goto_if_unset FLAG_UNOVA_RIFT_THUNDURUS_INCARNATE, Unova_Rota11_EventScript_TaleSantuario_1
	goto_if_unset FLAG_UNOVA_RIFT_LANDORUS_INCARNATE, Unova_Rota11_EventScript_TaleSantuario_2
	msgbox Unova_Rota11_EventScript_TaleSantuario_Empty, MSGBOX_DEFAULT
	release
	end

Unova_Rota11_EventScript_TaleSantuario_Asleep::
	msgbox Unova_Rota11_EventScript_TaleSantuario_Hint, MSGBOX_DEFAULT
	release
	end

Unova_Rota11_EventScript_TaleSantuario_0::
	bufferspeciesname STR_VAR_1, SPECIES_TORNADUS_INCARNATE
	msgbox Unova_Rota11_EventScript_TaleSantuario_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
	closemessage
	setwildbattle SPECIES_TORNADUS_INCARNATE, 53
	playmoncry SPECIES_TORNADUS_INCARNATE, CRY_MODE_ENCOUNTER
	waitmoncry
	playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
	special BattleSetup_StartLegendaryBattle
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Regions_EventScript_RiftCloses
	setflag FLAG_UNOVA_RIFT_TORNADUS_INCARNATE
	release
	end

Unova_Rota11_EventScript_TaleSantuario_1::
	bufferspeciesname STR_VAR_1, SPECIES_THUNDURUS_INCARNATE
	msgbox Unova_Rota11_EventScript_TaleSantuario_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
	closemessage
	setwildbattle SPECIES_THUNDURUS_INCARNATE, 53
	playmoncry SPECIES_THUNDURUS_INCARNATE, CRY_MODE_ENCOUNTER
	waitmoncry
	playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
	special BattleSetup_StartLegendaryBattle
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Regions_EventScript_RiftCloses
	setflag FLAG_UNOVA_RIFT_THUNDURUS_INCARNATE
	release
	end

Unova_Rota11_EventScript_TaleSantuario_2::
	bufferspeciesname STR_VAR_1, SPECIES_LANDORUS_INCARNATE
	msgbox Unova_Rota11_EventScript_TaleSantuario_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
	closemessage
	setwildbattle SPECIES_LANDORUS_INCARNATE, 53
	playmoncry SPECIES_LANDORUS_INCARNATE, CRY_MODE_ENCOUNTER
	waitmoncry
	playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
	special BattleSetup_StartLegendaryBattle
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Regions_EventScript_RiftCloses
	setflag FLAG_UNOVA_RIFT_LANDORUS_INCARNATE
	setflag FLAG_UNOVA_TALE_SANTUARIO
	release
	end

Unova_Rota11_EventScript_TaleSantuario_Text::
	.string "O santuário assobia. As nuvens rodam. É\n"
	.string "o {STR_VAR_1}! Quer enfrentar a\l"
	.string "tempestade?$"

Unova_Rota11_EventScript_TaleSantuario_Hint::
	.string "SANTUÁRIO DA FARTURA. Dois irmãos\n"
	.string "brigam com vento e raio, e um terceiro\l"
	.string "separa os dois.\p"
	.string "Eles só respeitam quem tem oito\n"
	.string "INSÍGNIAS.$"

Unova_Rota11_EventScript_TaleSantuario_Empty::
	.string "O tempo abriu. As lavouras agradecem.$"

