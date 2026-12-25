Kalos_Rota12_MapScripts::
	.byte 0

Kalos_Rota12_EventScript_Sign1::
	msgbox Kalos_Rota12_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Kalos_Rota12_EventScript_Sign1_Text::
	.string "ROTA 12\p"
	.string "Fazenda à beira-mar. Leste: COUMARINE$"

Kalos_Rota12_EventScript_T1::
	trainerbattle_single TRAINER_KALOS_ROTA12_T1, Kalos_Rota12_EventScript_T1_Intro, Kalos_Rota12_EventScript_T1_Lose
	msgbox Kalos_Rota12_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Kalos_Rota12_EventScript_T1_Intro::
	.string "O meu parceiro veio de muito longe,\n"
	.string "sabia?$"

Kalos_Rota12_EventScript_T1_Lose::
	.string "Ele estranhou o clima.$"

Kalos_Rota12_EventScript_T1_After::
	.string "Um dia volto com ele para a terra dele.$"

Kalos_Rota12_EventScript_T2::
	trainerbattle_single TRAINER_KALOS_ROTA12_T2, Kalos_Rota12_EventScript_T2_Intro, Kalos_Rota12_EventScript_T2_Lose
	msgbox Kalos_Rota12_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Kalos_Rota12_EventScript_T2_Intro::
	.string "Eu perdi uma aposta e tenho que\n"
	.string "batalhar com todos!$"

Kalos_Rota12_EventScript_T2_Lose::
	.string "Mais uma para a conta...$"

Kalos_Rota12_EventScript_T2_After::
	.string "Só faltam noventa e sete.$"

Kalos_Rota12_EventScript_T3::
	trainerbattle_single TRAINER_KALOS_ROTA12_T3, Kalos_Rota12_EventScript_T3_Intro, Kalos_Rota12_EventScript_T3_Lose
	msgbox Kalos_Rota12_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Kalos_Rota12_EventScript_T3_Intro::
	.string "A minha tática é secreta. Observe!$"

Kalos_Rota12_EventScript_T3_Lose::
	.string "Você observou bem demais.$"

Kalos_Rota12_EventScript_T3_After::
	.string "Vou inventar outra ainda mais secreta.$"

Kalos_Rota12_EventScript_T4::
	trainerbattle_single TRAINER_KALOS_ROTA12_T4, Kalos_Rota12_EventScript_T4_Intro, Kalos_Rota12_EventScript_T4_Lose
	msgbox Kalos_Rota12_EventScript_T4_After, MSGBOX_AUTOCLOSE
	end

Kalos_Rota12_EventScript_T4_Intro::
	.string "Todo mundo aqui me conhece. Agora você\n"
	.string "também!$"

Kalos_Rota12_EventScript_T4_Lose::
	.string "E agora eu conheço você.$"

Kalos_Rota12_EventScript_T4_After::
	.string "Fala para eles que eu lutei bem!$"

Kalos_Rota12_EventScript_Item1::
	finditem ITEM_WATER_STONE
	end

Kalos_Rota12_EventScript_Item2::
	finditem ITEM_BIG_PEARL
	end

Kalos_Rota12_EventScript_TaleDiamante::
	lock
	goto_if_unset FLAG_SYS_GAME_CLEAR, Kalos_Rota12_EventScript_TaleDiamante_Asleep
	goto_if_unset FLAG_KALOS_RIFT_DIANCIE, Kalos_Rota12_EventScript_TaleDiamante_0
	msgbox Kalos_Rota12_EventScript_TaleDiamante_Empty, MSGBOX_DEFAULT
	release
	end

Kalos_Rota12_EventScript_TaleDiamante_Asleep::
	msgbox Kalos_Rota12_EventScript_TaleDiamante_Hint, MSGBOX_DEFAULT
	release
	end

Kalos_Rota12_EventScript_TaleDiamante_0::
	bufferspeciesname STR_VAR_1, SPECIES_DIANCIE
	msgbox Kalos_Rota12_EventScript_TaleDiamante_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
	closemessage
	setwildbattle SPECIES_DIANCIE, 71
	playmoncry SPECIES_DIANCIE, CRY_MODE_ENCOUNTER
	waitmoncry
	playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
	special BattleSetup_StartLegendaryBattle
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Regions_EventScript_RiftCloses
	setflag FLAG_KALOS_RIFT_DIANCIE
	setflag FLAG_KALOS_TALE_DIAMANTE
	release
	end

Kalos_Rota12_EventScript_TaleDiamante_Text::
	.string "A gruta inteira ficou cor-de-rosa. É a\n"
	.string "{STR_VAR_1}, a princesa dos CARBINK!\l"
	.string "Ela aceita um duelo. E você?$"

Kalos_Rota12_EventScript_TaleDiamante_Hint::
	.string "Um diamante cor-de-rosa preso na\n"
	.string "rocha. Vale um reino. Só se abre para um\l"
	.string "CAMPEÃO.$"

Kalos_Rota12_EventScript_TaleDiamante_Empty::
	.string "Os CARBINK fizeram uma festa. Tudo\n"
	.string "brilha.$"

