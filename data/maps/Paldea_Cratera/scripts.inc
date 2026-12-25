Paldea_Cratera_MapScripts::
	.byte 0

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
	setflag FLAG_PALDEA_HIDE_TERAPAGOS_NORMAL
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, EventScript_RemoveStaticMon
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

