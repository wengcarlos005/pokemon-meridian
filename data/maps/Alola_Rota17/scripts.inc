Alola_Rota17_MapScripts::
	.byte 0

Alola_Rota17_EventScript_Sign1::
	msgbox Alola_Rota17_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Alola_Rota17_EventScript_Sign1_Text::
	.string "ROTA 17\p"
	.string "Chuva eterna. A EQUIPE SKULL picha as\n"
	.string "placas.$"

Alola_Rota17_EventScript_T1::
	trainerbattle_single TRAINER_ALOLA_ROTA17_T1, Alola_Rota17_EventScript_T1_Intro, Alola_Rota17_EventScript_T1_Lose
	msgbox Alola_Rota17_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Alola_Rota17_EventScript_T1_Intro::
	.string "Quem ganhar fica com o caminho livre!$"

Alola_Rota17_EventScript_T1_Lose::
	.string "O caminho é todo seu.$"

Alola_Rota17_EventScript_T1_After::
	.string "Boa viagem. De verdade.$"

Alola_Rota17_EventScript_T2::
	trainerbattle_single TRAINER_ALOLA_ROTA17_T2, Alola_Rota17_EventScript_T2_Intro, Alola_Rota17_EventScript_T2_Lose
	msgbox Alola_Rota17_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Alola_Rota17_EventScript_T2_Intro::
	.string "O meu time comeu bem hoje. Azar o seu!$"

Alola_Rota17_EventScript_T2_Lose::
	.string "Comeram demais, eu acho.$"

Alola_Rota17_EventScript_T2_After::
	.string "Barriga cheia não ganha batalha,\n"
	.string "aprendi.$"

Alola_Rota17_EventScript_T3::
	trainerbattle_single TRAINER_ALOLA_ROTA17_T3, Alola_Rota17_EventScript_T3_Intro, Alola_Rota17_EventScript_T3_Lose
	msgbox Alola_Rota17_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Alola_Rota17_EventScript_T3_Intro::
	.string "Quem me vencer ganha o meu respeito!$"

Alola_Rota17_EventScript_T3_Lose::
	.string "Todinho seu.$"

Alola_Rota17_EventScript_T3_After::
	.string "Guarde bem. Eu dou pouco.$"

Alola_Rota17_EventScript_Item1::
	finditem ITEM_POISON_BARB
	end

Alola_Rota17_EventScript_Item2::
	finditem ITEM_MAX_REVIVE
	end

Alola_Rota17_EventScript_TaleFenda::
	lock
	goto_if_unset FLAG_SYS_GAME_CLEAR, Alola_Rota17_EventScript_TaleFenda_Asleep
	goto_if_unset FLAG_ALOLA_RIFT_NIHILEGO, Alola_Rota17_EventScript_TaleFenda_0
	goto_if_unset FLAG_ALOLA_RIFT_BUZZWOLE, Alola_Rota17_EventScript_TaleFenda_1
	goto_if_unset FLAG_ALOLA_RIFT_PHEROMOSA, Alola_Rota17_EventScript_TaleFenda_2
	goto_if_unset FLAG_ALOLA_RIFT_XURKITREE, Alola_Rota17_EventScript_TaleFenda_3
	goto_if_unset FLAG_ALOLA_RIFT_CELESTEELA, Alola_Rota17_EventScript_TaleFenda_4
	goto_if_unset FLAG_ALOLA_RIFT_KARTANA, Alola_Rota17_EventScript_TaleFenda_5
	goto_if_unset FLAG_ALOLA_RIFT_GUZZLORD, Alola_Rota17_EventScript_TaleFenda_6
	goto_if_unset FLAG_ALOLA_RIFT_STAKATAKA, Alola_Rota17_EventScript_TaleFenda_7
	goto_if_unset FLAG_ALOLA_RIFT_BLACEPHALON, Alola_Rota17_EventScript_TaleFenda_8
	goto_if_unset FLAG_ALOLA_RIFT_POIPOLE, Alola_Rota17_EventScript_TaleFenda_9
	msgbox Alola_Rota17_EventScript_TaleFenda_Empty, MSGBOX_DEFAULT
	release
	end

Alola_Rota17_EventScript_TaleFenda_Asleep::
	msgbox Alola_Rota17_EventScript_TaleFenda_Hint, MSGBOX_DEFAULT
	release
	end

Alola_Rota17_EventScript_TaleFenda_0::
	bufferspeciesname STR_VAR_1, SPECIES_NIHILEGO
	msgbox Alola_Rota17_EventScript_TaleFenda_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
	closemessage
	setwildbattle SPECIES_NIHILEGO, 63
	playmoncry SPECIES_NIHILEGO, CRY_MODE_ENCOUNTER
	waitmoncry
	playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
	special BattleSetup_StartLegendaryBattle
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Regions_EventScript_RiftCloses
	setflag FLAG_ALOLA_RIFT_NIHILEGO
	release
	end

Alola_Rota17_EventScript_TaleFenda_1::
	bufferspeciesname STR_VAR_1, SPECIES_BUZZWOLE
	msgbox Alola_Rota17_EventScript_TaleFenda_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
	closemessage
	setwildbattle SPECIES_BUZZWOLE, 63
	playmoncry SPECIES_BUZZWOLE, CRY_MODE_ENCOUNTER
	waitmoncry
	playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
	special BattleSetup_StartLegendaryBattle
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Regions_EventScript_RiftCloses
	setflag FLAG_ALOLA_RIFT_BUZZWOLE
	release
	end

Alola_Rota17_EventScript_TaleFenda_2::
	bufferspeciesname STR_VAR_1, SPECIES_PHEROMOSA
	msgbox Alola_Rota17_EventScript_TaleFenda_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
	closemessage
	setwildbattle SPECIES_PHEROMOSA, 63
	playmoncry SPECIES_PHEROMOSA, CRY_MODE_ENCOUNTER
	waitmoncry
	playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
	special BattleSetup_StartLegendaryBattle
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Regions_EventScript_RiftCloses
	setflag FLAG_ALOLA_RIFT_PHEROMOSA
	release
	end

Alola_Rota17_EventScript_TaleFenda_3::
	bufferspeciesname STR_VAR_1, SPECIES_XURKITREE
	msgbox Alola_Rota17_EventScript_TaleFenda_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
	closemessage
	setwildbattle SPECIES_XURKITREE, 63
	playmoncry SPECIES_XURKITREE, CRY_MODE_ENCOUNTER
	waitmoncry
	playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
	special BattleSetup_StartLegendaryBattle
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Regions_EventScript_RiftCloses
	setflag FLAG_ALOLA_RIFT_XURKITREE
	release
	end

Alola_Rota17_EventScript_TaleFenda_4::
	bufferspeciesname STR_VAR_1, SPECIES_CELESTEELA
	msgbox Alola_Rota17_EventScript_TaleFenda_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
	closemessage
	setwildbattle SPECIES_CELESTEELA, 63
	playmoncry SPECIES_CELESTEELA, CRY_MODE_ENCOUNTER
	waitmoncry
	playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
	special BattleSetup_StartLegendaryBattle
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Regions_EventScript_RiftCloses
	setflag FLAG_ALOLA_RIFT_CELESTEELA
	release
	end

Alola_Rota17_EventScript_TaleFenda_5::
	bufferspeciesname STR_VAR_1, SPECIES_KARTANA
	msgbox Alola_Rota17_EventScript_TaleFenda_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
	closemessage
	setwildbattle SPECIES_KARTANA, 63
	playmoncry SPECIES_KARTANA, CRY_MODE_ENCOUNTER
	waitmoncry
	playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
	special BattleSetup_StartLegendaryBattle
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Regions_EventScript_RiftCloses
	setflag FLAG_ALOLA_RIFT_KARTANA
	release
	end

Alola_Rota17_EventScript_TaleFenda_6::
	bufferspeciesname STR_VAR_1, SPECIES_GUZZLORD
	msgbox Alola_Rota17_EventScript_TaleFenda_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
	closemessage
	setwildbattle SPECIES_GUZZLORD, 63
	playmoncry SPECIES_GUZZLORD, CRY_MODE_ENCOUNTER
	waitmoncry
	playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
	special BattleSetup_StartLegendaryBattle
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Regions_EventScript_RiftCloses
	setflag FLAG_ALOLA_RIFT_GUZZLORD
	release
	end

Alola_Rota17_EventScript_TaleFenda_7::
	bufferspeciesname STR_VAR_1, SPECIES_STAKATAKA
	msgbox Alola_Rota17_EventScript_TaleFenda_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
	closemessage
	setwildbattle SPECIES_STAKATAKA, 63
	playmoncry SPECIES_STAKATAKA, CRY_MODE_ENCOUNTER
	waitmoncry
	playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
	special BattleSetup_StartLegendaryBattle
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Regions_EventScript_RiftCloses
	setflag FLAG_ALOLA_RIFT_STAKATAKA
	release
	end

Alola_Rota17_EventScript_TaleFenda_8::
	bufferspeciesname STR_VAR_1, SPECIES_BLACEPHALON
	msgbox Alola_Rota17_EventScript_TaleFenda_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
	closemessage
	setwildbattle SPECIES_BLACEPHALON, 63
	playmoncry SPECIES_BLACEPHALON, CRY_MODE_ENCOUNTER
	waitmoncry
	playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
	special BattleSetup_StartLegendaryBattle
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Regions_EventScript_RiftCloses
	setflag FLAG_ALOLA_RIFT_BLACEPHALON
	release
	end

Alola_Rota17_EventScript_TaleFenda_9::
	bufferspeciesname STR_VAR_1, SPECIES_POIPOLE
	msgbox Alola_Rota17_EventScript_TaleFenda_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
	closemessage
	setwildbattle SPECIES_POIPOLE, 63
	playmoncry SPECIES_POIPOLE, CRY_MODE_ENCOUNTER
	waitmoncry
	playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
	special BattleSetup_StartLegendaryBattle
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Regions_EventScript_RiftCloses
	setflag FLAG_ALOLA_RIFT_POIPOLE
	setflag FLAG_ALOLA_TALE_FENDA
	release
	end

Alola_Rota17_EventScript_TaleFenda_Text::
	.string "O ar está rasgado aqui. Alguma coisa\n"
	.string "olha do outro lado... É {STR_VAR_1}! Quer\l"
	.string "enfrentar?$"

Alola_Rota17_EventScript_TaleFenda_Hint::
	.string "O ar tremeluz aqui, como no asfalto\n"
	.string "quente. Mas está frio.$"

Alola_Rota17_EventScript_TaleFenda_Empty::
	.string "A fenda se fechou. Todas elas têm uma\n"
	.string "casa agora.$"

