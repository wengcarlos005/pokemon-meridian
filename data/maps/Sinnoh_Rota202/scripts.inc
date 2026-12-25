Sinnoh_Rota202_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Sinnoh_Rota202_OnTransition
	.byte 0

Sinnoh_Rota202_OnTransition::
	call Sinnoh_Rota202_ShowLagoVerdade
	call Sinnoh_Rota202_ShowLagoVerdade2
	end

Sinnoh_Rota202_EventScript_Sign1::
	msgbox Sinnoh_Rota202_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Sinnoh_Rota202_EventScript_Sign1_Text::
	.string "ROTA 202\p"
	.string "Sul: SANDGEM - Norte: JUBILIFE$"

Sinnoh_Rota202_EventScript_T1::
	trainerbattle_single TRAINER_SINNOH_ROTA202_T1, Sinnoh_Rota202_EventScript_T1_Intro, Sinnoh_Rota202_EventScript_T1_Lose
	msgbox Sinnoh_Rota202_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Rota202_EventScript_T1_Intro::
	.string "Esse caminho leva longe. Você aguenta?$"

Sinnoh_Rota202_EventScript_T1_Lose::
	.string "Aguenta e sobra.$"

Sinnoh_Rota202_EventScript_T1_After::
	.string "Bebe água e não corre na descida.$"

Sinnoh_Rota202_EventScript_T2::
	trainerbattle_single TRAINER_SINNOH_ROTA202_T2, Sinnoh_Rota202_EventScript_T2_Intro, Sinnoh_Rota202_EventScript_T2_Lose
	msgbox Sinnoh_Rota202_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Rota202_EventScript_T2_Intro::
	.string "Quero um retrato da minha vitória!$"

Sinnoh_Rota202_EventScript_T2_Lose::
	.string "Pode apagar essa foto.$"

Sinnoh_Rota202_EventScript_T2_After::
	.string "Fica a foto da amizade, então.$"

Sinnoh_Rota202_EventScript_T3::
	trainerbattle_single TRAINER_SINNOH_ROTA202_T3, Sinnoh_Rota202_EventScript_T3_Intro, Sinnoh_Rota202_EventScript_T3_Lose
	msgbox Sinnoh_Rota202_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Rota202_EventScript_T3_Intro::
	.string "Vi você andando e pensei: é agora!$"

Sinnoh_Rota202_EventScript_T3_Lose::
	.string "Pensei errado.$"

Sinnoh_Rota202_EventScript_T3_After::
	.string "Eu penso rápido demais.$"

Sinnoh_Rota202_EventScript_Item1::
	finditem ITEM_POTION
	end

Sinnoh_Rota202_EventScript_Item2::
	finditem ITEM_QUICK_BALL
	end

Sinnoh_Rota202_ShowLagoVerdade::
	goto_if_set FLAG_SINNOH_TALE_LAGOVERDADE, Sinnoh_Rota202_HideLagoVerdade
	clearflag FLAG_TEMP_14
	return

Sinnoh_Rota202_HideLagoVerdade::
	setflag FLAG_TEMP_14
	return

Sinnoh_Rota202_EventScript_TaleLagoVerdade::
	lock
	faceplayer
	msgbox Sinnoh_Rota202_EventScript_TaleLagoVerdade_Text, MSGBOX_DEFAULT
	playmoncry SPECIES_MESPRIT, CRY_MODE_ENCOUNTER
	msgbox Sinnoh_Rota202_EventScript_TaleLagoVerdade_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_SINNOH_TALE_LAGOVERDADE
	fadescreen FADE_FROM_BLACK
	release
	end

Sinnoh_Rota202_EventScript_TaleLagoVerdade_Text::
	.string "Um homem de cabelo azul olha para o\n"
	.string "LAGO VERDADE, ali adiante.\p"
	.string "O tempo que corre... O espaço que se\n"
	.string "expande...\p"
	.string "Um dia, tudo isso será meu.\p"
	.string "Lembre-se do meu nome: CYRUS. Agora,\n"
	.string "saia da frente.$"

Sinnoh_Rota202_EventScript_TaleLagoVerdade_After::
	.string "...$"

Sinnoh_Rota202_ShowLagoVerdade2::
	goto_if_set FLAG_SINNOH_TALE_LAGOVERDADE2, Sinnoh_Rota202_HideLagoVerdade2
	goto_if_unset FLAG_SINNOH_TALE_LAGOVALOR, Sinnoh_Rota202_HideLagoVerdade2
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 6, Sinnoh_Rota202_HideLagoVerdade2
	clearflag FLAG_TEMP_15
	return

Sinnoh_Rota202_HideLagoVerdade2::
	setflag FLAG_TEMP_15
	return

Sinnoh_Rota202_EventScript_TaleLagoVerdade2::
	lock
	faceplayer
	msgbox Sinnoh_Rota202_EventScript_TaleLagoVerdade2_Text, MSGBOX_DEFAULT
	goto_if_defeated TRAINER_SINNOH_TALE_LAGO_VERDADE2, Sinnoh_Rota202_EventScript_TaleLagoVerdade2_F1
	trainerbattle_no_intro TRAINER_SINNOH_TALE_LAGO_VERDADE2, Sinnoh_Rota202_EventScript_TaleLagoVerdade2_F1_Lose
Sinnoh_Rota202_EventScript_TaleLagoVerdade2_F1::
	msgbox Sinnoh_Rota202_EventScript_TaleLagoVerdade2_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_SINNOH_TALE_LAGOVERDADE2
	fadescreen FADE_FROM_BLACK
	release
	end

Sinnoh_Rota202_EventScript_TaleLagoVerdade2_Text::
	.string "MARS: Você aqui! Eu esperava o\n"
	.string "professor velho.\p"
	.string "O MESPRIT chorou quando a rede fechou.\n"
	.string "Eu quase senti pena. QUASE!\p"
	.string "Desta vez eu não perco!$"

Sinnoh_Rota202_EventScript_TaleLagoVerdade2_F1_Lose::
	.string "MARS: De novo?! DE NOVO?!$"

Sinnoh_Rota202_EventScript_TaleLagoVerdade2_After::
	.string "MARS: Leva a vitória. O MESPRIT já foi.\p"
	.string "Se quer ver o fim do mundo, o QG fica em\n"
	.string "VEILSTONE!$"

