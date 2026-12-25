Sinnoh_Rota214_MapScripts::
	.byte 0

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
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 6, Sinnoh_Rota214_EventScript_LegendAzelf_Asleep
	setwildbattle SPECIES_AZELF, 47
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
	setflag FLAG_SINNOH_HIDE_AZELF
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, EventScript_RemoveStaticMon
	release
	end

Sinnoh_Rota214_EventScript_LegendAzelf_Asleep::
	msgbox Sinnoh_Rota214_EventScript_LegendAzelf_Text, MSGBOX_DEFAULT
	release
	end

Sinnoh_Rota214_EventScript_LegendAzelf_Text::
	.string "Uma marca de três pontas brilha na\n"
	.string "pedra. A sua coragem formiga.\p"
	.string "Talvez ele repare em você com 6\n"
	.string "INSÍGNIAS desta região.$"

Sinnoh_Rota214_EventScript_Item1::
	finditem ITEM_ZOOM_LENS
	end

Sinnoh_Rota214_EventScript_Item2::
	finditem ITEM_STAR_PIECE
	end

