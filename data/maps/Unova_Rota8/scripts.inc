Unova_Rota8_MapScripts::
	.byte 0

Unova_Rota8_EventScript_Sign1::
	msgbox Unova_Rota8_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Unova_Rota8_EventScript_Sign1_Text::
	.string "ROTA 8\p"
	.string "PÂNTANO DE ICIRRUS. Leste: OPELUCID$"

Unova_Rota8_EventScript_T1::
	trainerbattle_single TRAINER_UNOVA_ROTA8_T1, Unova_Rota8_EventScript_T1_Intro, Unova_Rota8_EventScript_T1_Lose
	msgbox Unova_Rota8_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Unova_Rota8_EventScript_T1_Intro::
	.string "Este lugar é meu ponto de treino!$"

Unova_Rota8_EventScript_T1_Lose::
	.string "Tudo bem, a gente divide.$"

Unova_Rota8_EventScript_T1_After::
	.string "A vista daqui compensa qualquer\n"
	.string "derrota.$"

Unova_Rota8_EventScript_T2::
	trainerbattle_single TRAINER_UNOVA_ROTA8_T2, Unova_Rota8_EventScript_T2_Intro, Unova_Rota8_EventScript_T2_Lose
	msgbox Unova_Rota8_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Unova_Rota8_EventScript_T2_Intro::
	.string "O segredo é respirar fundo.$"

Unova_Rota8_EventScript_T2_Lose::
	.string "Fiquei sem ar!$"

Unova_Rota8_EventScript_T2_After::
	.string "Inspira... expira... perde... aprende.$"

Unova_Rota8_EventScript_T3::
	trainerbattle_single TRAINER_UNOVA_ROTA8_T3, Unova_Rota8_EventScript_T3_Intro, Unova_Rota8_EventScript_T3_Lose
	msgbox Unova_Rota8_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Unova_Rota8_EventScript_T3_Intro::
	.string "Estou a três vitórias do meu recorde!$"

Unova_Rota8_EventScript_T3_Lose::
	.string "Continuo a três vitórias...$"

Unova_Rota8_EventScript_T3_After::
	.string "O meu recorde é três. Não ria.$"

Unova_Rota8_EventScript_Item1::
	finditem ITEM_DAMP_ROCK
	end

Unova_Rota8_EventScript_Item2::
	finditem ITEM_BIG_PEARL
	end

Unova_Rota8_EventScript_TaleMusgo::
	lock
	goto_if_unset FLAG_SYS_GAME_CLEAR, Unova_Rota8_EventScript_TaleMusgo_Asleep
	goto_if_unset FLAG_UNOVA_RIFT_KELDEO_ORDINARY, Unova_Rota8_EventScript_TaleMusgo_0
	msgbox Unova_Rota8_EventScript_TaleMusgo_Empty, MSGBOX_DEFAULT
	release
	end

Unova_Rota8_EventScript_TaleMusgo_Asleep::
	msgbox Unova_Rota8_EventScript_TaleMusgo_Hint, MSGBOX_DEFAULT
	release
	end

Unova_Rota8_EventScript_TaleMusgo_0::
	bufferspeciesname STR_VAR_1, SPECIES_KELDEO_ORDINARY
	msgbox Unova_Rota8_EventScript_TaleMusgo_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
	closemessage
	setwildbattle SPECIES_KELDEO_ORDINARY, 62
	playmoncry SPECIES_KELDEO_ORDINARY, CRY_MODE_ENCOUNTER
	waitmoncry
	playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
	special BattleSetup_StartLegendaryBattle
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Regions_EventScript_RiftCloses
	setflag FLAG_UNOVA_RIFT_KELDEO_ORDINARY
	setflag FLAG_UNOVA_TALE_MUSGO
	release
	end

Unova_Rota8_EventScript_TaleMusgo_Text::
	.string "Pegadas de casco sobre a água, sem\n"
	.string "molhar nada. É o {STR_VAR_1}! Ele quer\l"
	.string "treinar. Aceita?$"

Unova_Rota8_EventScript_TaleMusgo_Hint::
	.string "Três mestres ensinaram um potrinho a\n"
	.string "lutar neste brejo. Ele volta para\l"
	.string "desafiar CAMPEÕES.$"

Unova_Rota8_EventScript_TaleMusgo_Empty::
	.string "O potro cresceu. Os mestres sorriem, em\n"
	.string "algum lugar.$"

