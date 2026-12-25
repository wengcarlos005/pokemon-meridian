Sinnoh_Rota214_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Sinnoh_Rota214_OnTransition
	.byte 0

Sinnoh_Rota214_OnTransition::
	call Sinnoh_Rota214_ShowLagoValor
	end

Sinnoh_Rota214_EventScript_Sign1::
	msgbox Sinnoh_Rota214_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Sinnoh_Rota214_EventScript_Sign1_Text::
	.string "ROTA 214\p"
	.string "Norte: VEILSTONE - Sul: PASTORIA$"

Sinnoh_Rota214_EventScript_T1::
	trainerbattle_single TRAINER_SINNOH_ROTA214_T1, Sinnoh_Rota214_EventScript_T1_Intro, Sinnoh_Rota214_EventScript_T1_Lose
	msgbox Sinnoh_Rota214_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Rota214_EventScript_T1_Intro::
	.string "Este lugar é meu ponto de treino!$"

Sinnoh_Rota214_EventScript_T1_Lose::
	.string "Tudo bem, a gente divide.$"

Sinnoh_Rota214_EventScript_T1_After::
	.string "A vista daqui compensa qualquer\n"
	.string "derrota.$"

Sinnoh_Rota214_EventScript_T2::
	trainerbattle_single TRAINER_SINNOH_ROTA214_T2, Sinnoh_Rota214_EventScript_T2_Intro, Sinnoh_Rota214_EventScript_T2_Lose
	msgbox Sinnoh_Rota214_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Rota214_EventScript_T2_Intro::
	.string "A minha tática é secreta. Observe!$"

Sinnoh_Rota214_EventScript_T2_Lose::
	.string "Você observou bem demais.$"

Sinnoh_Rota214_EventScript_T2_After::
	.string "Vou inventar outra ainda mais secreta.$"

Sinnoh_Rota214_EventScript_T3::
	trainerbattle_single TRAINER_SINNOH_ROTA214_T3, Sinnoh_Rota214_EventScript_T3_Intro, Sinnoh_Rota214_EventScript_T3_Lose
	msgbox Sinnoh_Rota214_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Rota214_EventScript_T3_Intro::
	.string "Ei! Olho no olho é desafio!$"

Sinnoh_Rota214_EventScript_T3_Lose::
	.string "Vou andar olhando para o chão.$"

Sinnoh_Rota214_EventScript_T3_After::
	.string "Achei uma moeda assim, uma vez.$"

Sinnoh_Rota214_EventScript_LegendAzelf::
	lock
	faceplayer
	goto_if_unset FLAG_SINNOH_TALE_COLUNALANCA, Sinnoh_Rota214_EventScript_LegendAzelf_Asleep
	setwildbattle SPECIES_AZELF, 59
	waitse
	playmoncry SPECIES_AZELF, CRY_MODE_ENCOUNTER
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
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, Sinnoh_Rota214_EventScript_LegendAzelf_Fainted
	setflag FLAG_SINNOH_HIDE_AZELF
	release
	end

Sinnoh_Rota214_EventScript_LegendAzelf_Fainted::
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	clearflag FLAG_SINNOH_HIDE_AZELF
	fadescreen FADE_FROM_BLACK
	msgbox Regions_Text_LegendFled, MSGBOX_DEFAULT
	release
	end

Sinnoh_Rota214_EventScript_LegendAzelf_Asleep::
	msgbox Sinnoh_Rota214_EventScript_LegendAzelf_Text, MSGBOX_DEFAULT
	release
	end

Sinnoh_Rota214_EventScript_LegendAzelf_Text::
	.string "Uma marca de três pontas brilha na\n"
	.string "pedra. A sua coragem formiga.$"

Sinnoh_Rota214_EventScript_Item1::
	finditem ITEM_ZOOM_LENS
	end

Sinnoh_Rota214_EventScript_Item2::
	finditem ITEM_STAR_PIECE
	end

Sinnoh_Rota214_ShowLagoValor::
	goto_if_set FLAG_SINNOH_TALE_LAGOVALOR, Sinnoh_Rota214_HideLagoValor
	goto_if_unset FLAG_SINNOH_TALE_EXPLOSAO, Sinnoh_Rota214_HideLagoValor
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 6, Sinnoh_Rota214_HideLagoValor
	clearflag FLAG_TEMP_14
	return

Sinnoh_Rota214_HideLagoValor::
	setflag FLAG_TEMP_14
	return

Sinnoh_Rota214_EventScript_TaleLagoValor::
	lock
	faceplayer
	msgbox Sinnoh_Rota214_EventScript_TaleLagoValor_Text, MSGBOX_DEFAULT
	goto_if_defeated TRAINER_SINNOH_TALE_LAGO_VALOR, Sinnoh_Rota214_EventScript_TaleLagoValor_F1
	trainerbattle_no_intro TRAINER_SINNOH_TALE_LAGO_VALOR, Sinnoh_Rota214_EventScript_TaleLagoValor_F1_Lose
Sinnoh_Rota214_EventScript_TaleLagoValor_F1::
	msgbox Sinnoh_Rota214_EventScript_TaleLagoValor_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_SINNOH_TALE_LAGOVALOR
	fadescreen FADE_FROM_BLACK
	release
	end

Sinnoh_Rota214_EventScript_TaleLagoValor_Text::
	.string "O lago secou. Há MAGIKARP por toda\n"
	.string "parte, batendo na lama.\p"
	.string "SATURN: Missão cumprida. O AZELF está a\n"
	.string "caminho do QG.\p"
	.string "SATURN: Você quer salvar um lago vazio?\n"
	.string "Que emoção inútil.$"

Sinnoh_Rota214_EventScript_TaleLagoValor_F1_Lose::
	.string "SATURN: Eu... ganhei tempo. É o que\n"
	.string "importa.$"

Sinnoh_Rota214_EventScript_TaleLagoValor_After::
	.string "SATURN: Hm. O chefe não vai gostar. Mas\n"
	.string "já é tarde para o LAGO VERDADE também.$"

