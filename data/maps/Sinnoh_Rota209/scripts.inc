Sinnoh_Rota209_MapScripts::
	.byte 0

Sinnoh_Rota209_EventScript_Sign1::
	msgbox Sinnoh_Rota209_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Sinnoh_Rota209_EventScript_Sign1_Text::
	.string "ROTA 209\p"
	.string "A TORRE PERDIDA guarda quem se foi.\n"
	.string "Leste: VEILSTONE$"

Sinnoh_Rota209_EventScript_T1::
	trainerbattle_single TRAINER_SINNOH_ROTA209_T1, Sinnoh_Rota209_EventScript_T1_Intro, Sinnoh_Rota209_EventScript_T1_Lose
	msgbox Sinnoh_Rota209_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Rota209_EventScript_T1_Intro::
	.string "Aqui não passa ninguém sem treinar!$"

Sinnoh_Rota209_EventScript_T1_Lose::
	.string "Você passou por cima.$"

Sinnoh_Rota209_EventScript_T1_After::
	.string "Treino é todo dia, chuva ou sol.$"

Sinnoh_Rota209_EventScript_T2::
	trainerbattle_single TRAINER_SINNOH_ROTA209_T2, Sinnoh_Rota209_EventScript_T2_Intro, Sinnoh_Rota209_EventScript_T2_Lose
	msgbox Sinnoh_Rota209_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Rota209_EventScript_T2_Intro::
	.string "Rápido, antes que comece a chover!$"

Sinnoh_Rota209_EventScript_T2_Lose::
	.string "Choveu em cima de mim.$"

Sinnoh_Rota209_EventScript_T2_After::
	.string "Eu devia ter trazido um guarda-chuva.$"

Sinnoh_Rota209_EventScript_T3::
	trainerbattle_single TRAINER_SINNOH_ROTA209_T3, Sinnoh_Rota209_EventScript_T3_Intro, Sinnoh_Rota209_EventScript_T3_Lose
	msgbox Sinnoh_Rota209_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Rota209_EventScript_T3_Intro::
	.string "Troquei figurinhas o dia todo. Hora da\n"
	.string "ação!$"

Sinnoh_Rota209_EventScript_T3_Lose::
	.string "Troco esta derrota por uma figurinha?$"

Sinnoh_Rota209_EventScript_T3_After::
	.string "Tenho três repetidas, quer?$"

Sinnoh_Rota209_EventScript_Item1::
	finditem ITEM_SPOOKY_PLATE
	end

Sinnoh_Rota209_EventScript_Item2::
	finditem ITEM_RARE_CANDY
	end

Sinnoh_Rota209_EventScript_TaleSpiritomb::
	lock
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 3, Sinnoh_Rota209_EventScript_TaleSpiritomb_Asleep
	goto_if_unset FLAG_SINNOH_RIFT_SPIRITOMB, Sinnoh_Rota209_EventScript_TaleSpiritomb_0
	msgbox Sinnoh_Rota209_EventScript_TaleSpiritomb_Empty, MSGBOX_DEFAULT
	release
	end

Sinnoh_Rota209_EventScript_TaleSpiritomb_Asleep::
	msgbox Sinnoh_Rota209_EventScript_TaleSpiritomb_Hint, MSGBOX_DEFAULT
	release
	end

Sinnoh_Rota209_EventScript_TaleSpiritomb_0::
	bufferspeciesname STR_VAR_1, SPECIES_SPIRITOMB
	msgbox Sinnoh_Rota209_EventScript_TaleSpiritomb_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
	closemessage
	setwildbattle SPECIES_SPIRITOMB, 28
	playmoncry SPECIES_SPIRITOMB, CRY_MODE_ENCOUNTER
	waitmoncry
	playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
	special BattleSetup_StartLegendaryBattle
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Regions_EventScript_RiftCloses
	setflag FLAG_SINNOH_RIFT_SPIRITOMB
	setflag FLAG_SINNOH_TALE_SPIRITOMB
	release
	end

Sinnoh_Rota209_EventScript_TaleSpiritomb_Text::
	.string "Uma torre baixa de pedras, rachada. De\n"
	.string "dentro saem cento e oito vozes.\p"
	.string "É o {STR_VAR_1}! Quer chegar mais\n"
	.string "perto?$"

Sinnoh_Rota209_EventScript_TaleSpiritomb_Hint::
	.string "Uma torre baixa de pedras. Alguém\n"
	.string "deixou uma flor.$"

Sinnoh_Rota209_EventScript_TaleSpiritomb_Empty::
	.string "A torre está em silêncio.$"

