Unova_Rota9_MapScripts::
	.byte 0

Unova_Rota9_EventScript_Sign1::
	msgbox Unova_Rota9_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Unova_Rota9_EventScript_Sign1_Text::
	.string "ROTA 9\p"
	.string "Atalho. Norte: OPELUCID - Sul: NIMBASA$"

Unova_Rota9_EventScript_T1::
	trainerbattle_single TRAINER_UNOVA_ROTA9_T1, Unova_Rota9_EventScript_T1_Intro, Unova_Rota9_EventScript_T1_Lose
	msgbox Unova_Rota9_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Unova_Rota9_EventScript_T1_Intro::
	.string "Ei! Olho no olho é desafio!$"

Unova_Rota9_EventScript_T1_Lose::
	.string "Vou andar olhando para o chão.$"

Unova_Rota9_EventScript_T1_After::
	.string "Achei uma moeda assim, uma vez.$"

Unova_Rota9_EventScript_T2::
	trainerbattle_single TRAINER_UNOVA_ROTA9_T2, Unova_Rota9_EventScript_T2_Intro, Unova_Rota9_EventScript_T2_Lose
	msgbox Unova_Rota9_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Unova_Rota9_EventScript_T2_Intro::
	.string "Quem me vencer ganha o meu respeito!$"

Unova_Rota9_EventScript_T2_Lose::
	.string "Todinho seu.$"

Unova_Rota9_EventScript_T2_After::
	.string "Guarde bem. Eu dou pouco.$"

Unova_Rota9_EventScript_T3::
	trainerbattle_single TRAINER_UNOVA_ROTA9_T3, Unova_Rota9_EventScript_T3_Intro, Unova_Rota9_EventScript_T3_Lose
	msgbox Unova_Rota9_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Unova_Rota9_EventScript_T3_Intro::
	.string "O meu parceiro veio de muito longe,\n"
	.string "sabia?$"

Unova_Rota9_EventScript_T3_Lose::
	.string "Ele estranhou o clima.$"

Unova_Rota9_EventScript_T3_After::
	.string "Um dia volto com ele para a terra dele.$"

Unova_Rota9_EventScript_Item1::
	finditem ITEM_BLACK_GLASSES
	end

Unova_Rota9_EventScript_Item2::
	finditem ITEM_PP_UP
	end

Unova_Rota9_EventScript_TaleMelodia::
	lock
	goto_if_unset FLAG_SYS_GAME_CLEAR, Unova_Rota9_EventScript_TaleMelodia_Asleep
	goto_if_unset FLAG_UNOVA_RIFT_MELOETTA_ARIA, Unova_Rota9_EventScript_TaleMelodia_0
	msgbox Unova_Rota9_EventScript_TaleMelodia_Empty, MSGBOX_DEFAULT
	release
	end

Unova_Rota9_EventScript_TaleMelodia_Asleep::
	msgbox Unova_Rota9_EventScript_TaleMelodia_Hint, MSGBOX_DEFAULT
	release
	end

Unova_Rota9_EventScript_TaleMelodia_0::
	bufferspeciesname STR_VAR_1, SPECIES_MELOETTA_ARIA
	msgbox Unova_Rota9_EventScript_TaleMelodia_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
	closemessage
	setwildbattle SPECIES_MELOETTA_ARIA, 62
	playmoncry SPECIES_MELOETTA_ARIA, CRY_MODE_ENCOUNTER
	waitmoncry
	playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
	special BattleSetup_StartLegendaryBattle
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Regions_EventScript_RiftCloses
	setflag FLAG_UNOVA_RIFT_MELOETTA_ARIA
	setflag FLAG_UNOVA_TALE_MELODIA
	release
	end

Unova_Rota9_EventScript_TaleMelodia_Text::
	.string "Alguém canta uma canção muito antiga. É\n"
	.string "a {STR_VAR_1}! Quer dançar com ela?$"

Unova_Rota9_EventScript_TaleMelodia_Hint::
	.string "O músico daqui esqueceu uma canção. Ele\n"
	.string "diz que só um CAMPEÃO pode trazer ela\l"
	.string "de volta.$"

Unova_Rota9_EventScript_TaleMelodia_Empty::
	.string "A canção ficou na sua cabeça o dia\n"
	.string "inteiro.$"

