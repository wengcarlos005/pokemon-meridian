Paldea_Cratera_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Paldea_Cratera_OnTransition
	.byte 0

Paldea_Cratera_OnTransition::
	call Paldea_Cratera_ShowAreaZero
	end

Paldea_Cratera_EventScript_Sign1::
	msgbox Paldea_Cratera_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Paldea_Cratera_EventScript_Sign1_Text::
	.string "GRANDE CRATERA\p"
	.string "Entrada só com oito INSÍGNIAS. O tempo\n"
	.string "aqui se mistura.$"

Paldea_Cratera_EventScript_Rival::
	lock
	faceplayer
	msgbox Paldea_Cratera_EventScript_Rival_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_PALDEA_RIVAL_3, Paldea_Cratera_EventScript_Rival_Lose
	msgbox Paldea_Cratera_EventScript_Rival_After, MSGBOX_DEFAULT
	giveitem ITEM_MAX_REVIVE
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_PALDEA_RIVAL_3
	fadescreen FADE_FROM_BLACK
	release
	end

Paldea_Cratera_EventScript_Rival_Intro::
	.string "NEMONA: O fundo do mundo e você aqui.\n"
	.string "Perfeito!\p"
	.string "Sem segurar nada. NADA!$"

Paldea_Cratera_EventScript_Rival_Lose::
	.string "NEMONA: Esta foi a melhor. Da minha vida\n"
	.string "inteira.$"

Paldea_Cratera_EventScript_Rival_After::
	.string "NEMONA: Vai lá. E depois volta, que eu\n"
	.string "quero mais uma!$"

Paldea_Cratera_EventScript_T1::
	trainerbattle_single TRAINER_PALDEA_CRATERA_T1, Paldea_Cratera_EventScript_T1_Intro, Paldea_Cratera_EventScript_T1_Lose
	msgbox Paldea_Cratera_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Paldea_Cratera_EventScript_T1_Intro::
	.string "Perdi o meu chapéu e a minha paciência!$"

Paldea_Cratera_EventScript_T1_Lose::
	.string "E agora a batalha.$"

Paldea_Cratera_EventScript_T1_After::
	.string "Se achar um chapéu, é meu.$"

Paldea_Cratera_EventScript_T2::
	trainerbattle_single TRAINER_PALDEA_CRATERA_T2, Paldea_Cratera_EventScript_T2_Intro, Paldea_Cratera_EventScript_T2_Lose
	msgbox Paldea_Cratera_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Paldea_Cratera_EventScript_T2_Intro::
	.string "Um viajante! Traz notícias de outras\n"
	.string "terras?$"

Paldea_Cratera_EventScript_T2_Lose::
	.string "A notícia é que eu perdi.$"

Paldea_Cratera_EventScript_T2_After::
	.string "Dizem que os MERIDIANOS estão se\n"
	.string "mexendo.$"

Paldea_Cratera_EventScript_T3::
	trainerbattle_single TRAINER_PALDEA_CRATERA_T3, Paldea_Cratera_EventScript_T3_Intro, Paldea_Cratera_EventScript_T3_Lose
	msgbox Paldea_Cratera_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Paldea_Cratera_EventScript_T3_Intro::
	.string "Shhh! Tem um POKéMON raro por aqui.$"

Paldea_Cratera_EventScript_T3_Lose::
	.string "Assustei todo mundo com o meu grito.$"

Paldea_Cratera_EventScript_T3_After::
	.string "Se você ouvir um barulhinho, é ele!$"

Paldea_Cratera_EventScript_LegendTerapagos_Normal::
	lock
	faceplayer
	goto_if_unset FLAG_SYS_GAME_CLEAR, Paldea_Cratera_EventScript_LegendTerapagos_Normal_Asleep
	setwildbattle SPECIES_TERAPAGOS_NORMAL, 61
	waitse
	playmoncry SPECIES_TERAPAGOS_NORMAL, CRY_MODE_ENCOUNTER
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
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, Paldea_Cratera_EventScript_LegendTerapagos_Normal_Fainted
	setflag FLAG_PALDEA_HIDE_TERAPAGOS_NORMAL
	release
	end

Paldea_Cratera_EventScript_LegendTerapagos_Normal_Fainted::
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	clearflag FLAG_PALDEA_HIDE_TERAPAGOS_NORMAL
	fadescreen FADE_FROM_BLACK
	msgbox Regions_Text_LegendFled, MSGBOX_DEFAULT
	release
	end

Paldea_Cratera_EventScript_LegendTerapagos_Normal_Asleep::
	msgbox Paldea_Cratera_EventScript_LegendTerapagos_Normal_Text, MSGBOX_DEFAULT
	release
	end

Paldea_Cratera_EventScript_LegendTerapagos_Normal_Text::
	.string "Uma tartaruga pequenina, feita de\n"
	.string "todas as luzes, dorme na pedra.\p"
	.string "Talvez ele desperte para quem for\n"
	.string "CAMPEÃO daqui.$"

Paldea_Cratera_EventScript_Item1::
	finditem ITEM_MAX_REVIVE
	end

Paldea_Cratera_EventScript_Item2::
	finditem ITEM_PP_MAX
	end

Paldea_Cratera_EventScript_Item3::
	finditem ITEM_STAR_PIECE
	end

Paldea_Cratera_ShowAreaZero::
	goto_if_unset FLAG_PALDEA_TALE_TITAN5, Paldea_Cratera_HideAreaZero
	goto_if_unset FLAG_PALDEA_TALE_CASSIOPEIA, Paldea_Cratera_HideAreaZero
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 8, Paldea_Cratera_HideAreaZero
	clearflag FLAG_TEMP_14
	return

Paldea_Cratera_HideAreaZero::
	setflag FLAG_TEMP_14
	return

Paldea_Cratera_EventScript_TaleAreaZero::
	lock
	faceplayer
	goto_if_set FLAG_PALDEA_TALE_AREAZERO, Paldea_Cratera_EventScript_TaleAreaZero_Done
	msgbox Paldea_Cratera_EventScript_TaleAreaZero_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
	goto Paldea_Cratera_EventScript_TaleAreaZero_Go
Paldea_Cratera_EventScript_TaleAreaZero_Done::
	msgbox Paldea_Cratera_EventScript_TaleAreaZero_Again, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
Paldea_Cratera_EventScript_TaleAreaZero_Go::
	closemessage
	setdynamicwarp MAP_PALDEA_CRATERA, 13, 23
	warp MAP_PALDEA_CRATERA_AREA_ZERO, 5, 18
	waitstate
	release
	end

Paldea_Cratera_EventScript_TaleAreaZero_Text::
	.string "ARVEN: A NEMONA e a PENNY já desceram. É\n"
	.string "o caminho para casa da minha mãe.\p"
	.string "Lá embaixo os POKéMON são do passado...\n"
	.string "e do futuro. Nenhum livro explica.\p"
	.string "Eu quero saber a verdade, seja qual for.\n"
	.string "Você vem comigo?$"

Paldea_Cratera_EventScript_TaleAreaZero_Again::
	.string "ARVEN: Quer descer de novo à ÁREA ZERO?$"

Paldea_Cratera_EventScript_TaleParadoxo::
	lock
	goto_if_unset FLAG_SYS_GAME_CLEAR, Paldea_Cratera_EventScript_TaleParadoxo_Asleep
	goto_if_unset FLAG_PALDEA_RIFT_IRON_JUGULIS, Paldea_Cratera_EventScript_TaleParadoxo_0
	goto_if_unset FLAG_PALDEA_RIFT_IRON_MOTH, Paldea_Cratera_EventScript_TaleParadoxo_1
	goto_if_unset FLAG_PALDEA_RIFT_IRON_THORNS, Paldea_Cratera_EventScript_TaleParadoxo_2
	goto_if_unset FLAG_PALDEA_RIFT_IRON_VALIANT, Paldea_Cratera_EventScript_TaleParadoxo_3
	goto_if_unset FLAG_PALDEA_RIFT_WALKING_WAKE, Paldea_Cratera_EventScript_TaleParadoxo_4
	goto_if_unset FLAG_PALDEA_RIFT_IRON_LEAVES, Paldea_Cratera_EventScript_TaleParadoxo_5
	goto_if_unset FLAG_PALDEA_RIFT_GOUGING_FIRE, Paldea_Cratera_EventScript_TaleParadoxo_6
	goto_if_unset FLAG_PALDEA_RIFT_RAGING_BOLT, Paldea_Cratera_EventScript_TaleParadoxo_7
	goto_if_unset FLAG_PALDEA_RIFT_IRON_BOULDER, Paldea_Cratera_EventScript_TaleParadoxo_8
	goto_if_unset FLAG_PALDEA_RIFT_IRON_CROWN, Paldea_Cratera_EventScript_TaleParadoxo_9
	msgbox Paldea_Cratera_EventScript_TaleParadoxo_Empty, MSGBOX_DEFAULT
	release
	end

Paldea_Cratera_EventScript_TaleParadoxo_Asleep::
	msgbox Paldea_Cratera_EventScript_TaleParadoxo_Hint, MSGBOX_DEFAULT
	release
	end

Paldea_Cratera_EventScript_TaleParadoxo_0::
	bufferspeciesname STR_VAR_1, SPECIES_IRON_JUGULIS
	msgbox Paldea_Cratera_EventScript_TaleParadoxo_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
	closemessage
	setwildbattle SPECIES_IRON_JUGULIS, 65
	playmoncry SPECIES_IRON_JUGULIS, CRY_MODE_ENCOUNTER
	waitmoncry
	playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
	special BattleSetup_StartLegendaryBattle
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Regions_EventScript_RiftCloses
	setflag FLAG_PALDEA_RIFT_IRON_JUGULIS
	release
	end

Paldea_Cratera_EventScript_TaleParadoxo_1::
	bufferspeciesname STR_VAR_1, SPECIES_IRON_MOTH
	msgbox Paldea_Cratera_EventScript_TaleParadoxo_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
	closemessage
	setwildbattle SPECIES_IRON_MOTH, 65
	playmoncry SPECIES_IRON_MOTH, CRY_MODE_ENCOUNTER
	waitmoncry
	playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
	special BattleSetup_StartLegendaryBattle
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Regions_EventScript_RiftCloses
	setflag FLAG_PALDEA_RIFT_IRON_MOTH
	release
	end

Paldea_Cratera_EventScript_TaleParadoxo_2::
	bufferspeciesname STR_VAR_1, SPECIES_IRON_THORNS
	msgbox Paldea_Cratera_EventScript_TaleParadoxo_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
	closemessage
	setwildbattle SPECIES_IRON_THORNS, 65
	playmoncry SPECIES_IRON_THORNS, CRY_MODE_ENCOUNTER
	waitmoncry
	playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
	special BattleSetup_StartLegendaryBattle
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Regions_EventScript_RiftCloses
	setflag FLAG_PALDEA_RIFT_IRON_THORNS
	release
	end

Paldea_Cratera_EventScript_TaleParadoxo_3::
	bufferspeciesname STR_VAR_1, SPECIES_IRON_VALIANT
	msgbox Paldea_Cratera_EventScript_TaleParadoxo_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
	closemessage
	setwildbattle SPECIES_IRON_VALIANT, 65
	playmoncry SPECIES_IRON_VALIANT, CRY_MODE_ENCOUNTER
	waitmoncry
	playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
	special BattleSetup_StartLegendaryBattle
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Regions_EventScript_RiftCloses
	setflag FLAG_PALDEA_RIFT_IRON_VALIANT
	release
	end

Paldea_Cratera_EventScript_TaleParadoxo_4::
	bufferspeciesname STR_VAR_1, SPECIES_WALKING_WAKE
	msgbox Paldea_Cratera_EventScript_TaleParadoxo_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
	closemessage
	setwildbattle SPECIES_WALKING_WAKE, 65
	playmoncry SPECIES_WALKING_WAKE, CRY_MODE_ENCOUNTER
	waitmoncry
	playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
	special BattleSetup_StartLegendaryBattle
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Regions_EventScript_RiftCloses
	setflag FLAG_PALDEA_RIFT_WALKING_WAKE
	release
	end

Paldea_Cratera_EventScript_TaleParadoxo_5::
	bufferspeciesname STR_VAR_1, SPECIES_IRON_LEAVES
	msgbox Paldea_Cratera_EventScript_TaleParadoxo_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
	closemessage
	setwildbattle SPECIES_IRON_LEAVES, 65
	playmoncry SPECIES_IRON_LEAVES, CRY_MODE_ENCOUNTER
	waitmoncry
	playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
	special BattleSetup_StartLegendaryBattle
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Regions_EventScript_RiftCloses
	setflag FLAG_PALDEA_RIFT_IRON_LEAVES
	release
	end

Paldea_Cratera_EventScript_TaleParadoxo_6::
	bufferspeciesname STR_VAR_1, SPECIES_GOUGING_FIRE
	msgbox Paldea_Cratera_EventScript_TaleParadoxo_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
	closemessage
	setwildbattle SPECIES_GOUGING_FIRE, 65
	playmoncry SPECIES_GOUGING_FIRE, CRY_MODE_ENCOUNTER
	waitmoncry
	playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
	special BattleSetup_StartLegendaryBattle
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Regions_EventScript_RiftCloses
	setflag FLAG_PALDEA_RIFT_GOUGING_FIRE
	release
	end

Paldea_Cratera_EventScript_TaleParadoxo_7::
	bufferspeciesname STR_VAR_1, SPECIES_RAGING_BOLT
	msgbox Paldea_Cratera_EventScript_TaleParadoxo_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
	closemessage
	setwildbattle SPECIES_RAGING_BOLT, 65
	playmoncry SPECIES_RAGING_BOLT, CRY_MODE_ENCOUNTER
	waitmoncry
	playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
	special BattleSetup_StartLegendaryBattle
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Regions_EventScript_RiftCloses
	setflag FLAG_PALDEA_RIFT_RAGING_BOLT
	release
	end

Paldea_Cratera_EventScript_TaleParadoxo_8::
	bufferspeciesname STR_VAR_1, SPECIES_IRON_BOULDER
	msgbox Paldea_Cratera_EventScript_TaleParadoxo_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
	closemessage
	setwildbattle SPECIES_IRON_BOULDER, 65
	playmoncry SPECIES_IRON_BOULDER, CRY_MODE_ENCOUNTER
	waitmoncry
	playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
	special BattleSetup_StartLegendaryBattle
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Regions_EventScript_RiftCloses
	setflag FLAG_PALDEA_RIFT_IRON_BOULDER
	release
	end

Paldea_Cratera_EventScript_TaleParadoxo_9::
	bufferspeciesname STR_VAR_1, SPECIES_IRON_CROWN
	msgbox Paldea_Cratera_EventScript_TaleParadoxo_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
	closemessage
	setwildbattle SPECIES_IRON_CROWN, 65
	playmoncry SPECIES_IRON_CROWN, CRY_MODE_ENCOUNTER
	waitmoncry
	playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
	special BattleSetup_StartLegendaryBattle
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Regions_EventScript_RiftCloses
	setflag FLAG_PALDEA_RIFT_IRON_CROWN
	setflag FLAG_PALDEA_TALE_PARADOXO
	release
	end

Paldea_Cratera_EventScript_TaleParadoxo_Text::
	.string "Os cristais daqui repetem um rugido de\n"
	.string "outro tempo. É {STR_VAR_1}! Quer\l"
	.string "enfrentar?$"

Paldea_Cratera_EventScript_TaleParadoxo_Hint::
	.string "Cristais que zumbem. Dentro deles\n"
	.string "passam imagens de cães e espadachins\l"
	.string "que não existem. Ainda.$"

Paldea_Cratera_EventScript_TaleParadoxo_Empty::
	.string "Os cristais se calaram.$"

