Paldea_Sul6_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Paldea_Sul6_OnTransition
	.byte 0

Paldea_Sul6_OnTransition::
	call Paldea_Sul6_ShowEri
	end

Paldea_Sul6_EventScript_Sign1::
	msgbox Paldea_Sul6_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Paldea_Sul6_EventScript_Sign1_Text::
	.string "SERRA DO SUL\p"
	.string "Caminho das nuvens. Sul: ALFORNADA$"

Paldea_Sul6_EventScript_T1::
	trainerbattle_single TRAINER_PALDEA_SUL6_T1, Paldea_Sul6_EventScript_T1_Intro, Paldea_Sul6_EventScript_T1_Lose
	msgbox Paldea_Sul6_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Paldea_Sul6_EventScript_T1_Intro::
	.string "O meu time comeu bem hoje. Azar o seu!$"

Paldea_Sul6_EventScript_T1_Lose::
	.string "Comeram demais, eu acho.$"

Paldea_Sul6_EventScript_T1_After::
	.string "Barriga cheia não ganha batalha,\n"
	.string "aprendi.$"

Paldea_Sul6_EventScript_T2::
	trainerbattle_single TRAINER_PALDEA_SUL6_T2, Paldea_Sul6_EventScript_T2_Intro, Paldea_Sul6_EventScript_T2_Lose
	msgbox Paldea_Sul6_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Paldea_Sul6_EventScript_T2_Intro::
	.string "Meus POKéMON estavam com saudade de\n"
	.string "batalha.$"

Paldea_Sul6_EventScript_T2_Lose::
	.string "Agora estão com saudade da cama.$"

Paldea_Sul6_EventScript_T2_After::
	.string "Eles gostaram de você. Eu também.$"

Paldea_Sul6_EventScript_T3::
	trainerbattle_single TRAINER_PALDEA_SUL6_T3, Paldea_Sul6_EventScript_T3_Intro, Paldea_Sul6_EventScript_T3_Lose
	msgbox Paldea_Sul6_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Paldea_Sul6_EventScript_T3_Intro::
	.string "Eu treino aqui desde que o sol nasceu.$"

Paldea_Sul6_EventScript_T3_Lose::
	.string "E ele ainda nem se pôs...$"

Paldea_Sul6_EventScript_T3_After::
	.string "Amanhã eu acordo mais cedo ainda.$"

Paldea_Sul6_EventScript_T4::
	trainerbattle_single TRAINER_PALDEA_SUL6_T4, Paldea_Sul6_EventScript_T4_Intro, Paldea_Sul6_EventScript_T4_Lose
	msgbox Paldea_Sul6_EventScript_T4_After, MSGBOX_AUTOCLOSE
	end

Paldea_Sul6_EventScript_T4_Intro::
	.string "Isso no seu cinto é uma POKé BALL ou\n"
	.string "está feliz em me ver?$"

Paldea_Sul6_EventScript_T4_Lose::
	.string "Era uma POKé BALL. Seis.$"

Paldea_Sul6_EventScript_T4_After::
	.string "Eu devia contar antes de falar.$"

Paldea_Sul6_EventScript_Item1::
	finditem ITEM_PP_UP
	end

Paldea_Sul6_EventScript_Item2::
	finditem ITEM_TWISTED_SPOON
	end

Paldea_Sul6_ShowEri::
	goto_if_set FLAG_PALDEA_TALE_ERI, Paldea_Sul6_HideEri
	goto_if_unset FLAG_PALDEA_VILLAIN_GONE, Paldea_Sul6_HideEri
	goto_if_unset FLAG_PALDEA_TALE_ORTEGA, Paldea_Sul6_HideEri
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 6, Paldea_Sul6_HideEri
	clearflag FLAG_TEMP_14
	return

Paldea_Sul6_HideEri::
	setflag FLAG_TEMP_14
	return

Paldea_Sul6_EventScript_TaleEri::
	lock
	faceplayer
	msgbox Paldea_Sul6_EventScript_TaleEri_Text, MSGBOX_DEFAULT
	goto_if_defeated TRAINER_PALDEA_TALE_ERI, Paldea_Sul6_EventScript_TaleEri_F1
	trainerbattle_no_intro TRAINER_PALDEA_TALE_ERI, Paldea_Sul6_EventScript_TaleEri_F1_Lose
Paldea_Sul6_EventScript_TaleEri_F1::
	giveitem ITEM_FIST_PLATE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox Paldea_Sul6_EventScript_TaleEri_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_PALDEA_TALE_ERI
	fadescreen FADE_FROM_BLACK
	release
	end

Paldea_Sul6_EventScript_TaleEri_Text::
	.string "ERI: CAPH, a turma da LUTA! Eu sou a ERI,\n"
	.string "a capitã. Protejo todos eles.\p"
	.string "Se você derrubou os outros quatro,\n"
	.string "então sobrou o meu punho. Vem!$"

Paldea_Sul6_EventScript_TaleEri_F1_Lose::
	.string "ERI: Fim de treino!$"

Paldea_Sul6_EventScript_TaleEri_After::
	.string "ERI: Você lutou limpo. Obrigada.\p"
	.string "Se encontrar a nossa CHEFONA, diga que\n"
	.string "a gente nunca ficou com raiva. Só com\l"
	.string "saudade.$"

Paldea_Sul6_EventScript_TaleKitakami::
	lock
	goto_if_unset FLAG_SYS_GAME_CLEAR, Paldea_Sul6_EventScript_TaleKitakami_Asleep
	goto_if_unset FLAG_PALDEA_RIFT_OKIDOGI, Paldea_Sul6_EventScript_TaleKitakami_0
	goto_if_unset FLAG_PALDEA_RIFT_MUNKIDORI, Paldea_Sul6_EventScript_TaleKitakami_1
	goto_if_unset FLAG_PALDEA_RIFT_FEZANDIPITI, Paldea_Sul6_EventScript_TaleKitakami_2
	goto_if_unset FLAG_PALDEA_RIFT_OGERPON_TEAL, Paldea_Sul6_EventScript_TaleKitakami_3
	goto_if_unset FLAG_PALDEA_RIFT_PECHARUNT, Paldea_Sul6_EventScript_TaleKitakami_4
	msgbox Paldea_Sul6_EventScript_TaleKitakami_Empty, MSGBOX_DEFAULT
	release
	end

Paldea_Sul6_EventScript_TaleKitakami_Asleep::
	msgbox Paldea_Sul6_EventScript_TaleKitakami_Hint, MSGBOX_DEFAULT
	release
	end

Paldea_Sul6_EventScript_TaleKitakami_0::
	bufferspeciesname STR_VAR_1, SPECIES_OKIDOGI
	msgbox Paldea_Sul6_EventScript_TaleKitakami_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
	closemessage
	setwildbattle SPECIES_OKIDOGI, 65
	playmoncry SPECIES_OKIDOGI, CRY_MODE_ENCOUNTER
	waitmoncry
	playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
	special BattleSetup_StartLegendaryBattle
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Regions_EventScript_RiftCloses
	setflag FLAG_PALDEA_RIFT_OKIDOGI
	release
	end

Paldea_Sul6_EventScript_TaleKitakami_1::
	bufferspeciesname STR_VAR_1, SPECIES_MUNKIDORI
	msgbox Paldea_Sul6_EventScript_TaleKitakami_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
	closemessage
	setwildbattle SPECIES_MUNKIDORI, 65
	playmoncry SPECIES_MUNKIDORI, CRY_MODE_ENCOUNTER
	waitmoncry
	playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
	special BattleSetup_StartLegendaryBattle
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Regions_EventScript_RiftCloses
	setflag FLAG_PALDEA_RIFT_MUNKIDORI
	release
	end

Paldea_Sul6_EventScript_TaleKitakami_2::
	bufferspeciesname STR_VAR_1, SPECIES_FEZANDIPITI
	msgbox Paldea_Sul6_EventScript_TaleKitakami_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
	closemessage
	setwildbattle SPECIES_FEZANDIPITI, 65
	playmoncry SPECIES_FEZANDIPITI, CRY_MODE_ENCOUNTER
	waitmoncry
	playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
	special BattleSetup_StartLegendaryBattle
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Regions_EventScript_RiftCloses
	setflag FLAG_PALDEA_RIFT_FEZANDIPITI
	release
	end

Paldea_Sul6_EventScript_TaleKitakami_3::
	bufferspeciesname STR_VAR_1, SPECIES_OGERPON_TEAL
	msgbox Paldea_Sul6_EventScript_TaleKitakami_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
	closemessage
	setwildbattle SPECIES_OGERPON_TEAL, 65
	playmoncry SPECIES_OGERPON_TEAL, CRY_MODE_ENCOUNTER
	waitmoncry
	playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
	special BattleSetup_StartLegendaryBattle
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Regions_EventScript_RiftCloses
	setflag FLAG_PALDEA_RIFT_OGERPON_TEAL
	release
	end

Paldea_Sul6_EventScript_TaleKitakami_4::
	bufferspeciesname STR_VAR_1, SPECIES_PECHARUNT
	msgbox Paldea_Sul6_EventScript_TaleKitakami_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
	closemessage
	setwildbattle SPECIES_PECHARUNT, 65
	playmoncry SPECIES_PECHARUNT, CRY_MODE_ENCOUNTER
	waitmoncry
	playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
	special BattleSetup_StartLegendaryBattle
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Regions_EventScript_RiftCloses
	setflag FLAG_PALDEA_RIFT_PECHARUNT
	setflag FLAG_PALDEA_TALE_KITAKAMI
	release
	end

Paldea_Sul6_EventScript_TaleKitakami_Text::
	.string "O cheiro de doce de feijão enche o ar. É\n"
	.string "o {STR_VAR_1}! Quer enfrentar?$"

Paldea_Sul6_EventScript_TaleKitakami_Hint::
	.string "Uma estátua com três heróis e nenhuma\n"
	.string "flor. Atrás dela, alguém deixou uma\l"
	.string "máscara de folhas.$"

Paldea_Sul6_EventScript_TaleKitakami_Empty::
	.string "Agora a estátua tem quatro figuras, e\n"
	.string "muitas flores.$"

