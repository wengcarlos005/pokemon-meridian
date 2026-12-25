Unova_Rota10_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Unova_Rota10_OnTransition
	.byte 0

Unova_Rota10_OnTransition::
	call Unova_Rota10_ShowCherenFinal
	end

Unova_Rota10_EventScript_Sign1::
	msgbox Unova_Rota10_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Unova_Rota10_EventScript_Sign1_Text::
	.string "ROTA 10\p"
	.string "Oito portões, oito provas. Norte: LIGA$"

Unova_Rota10_EventScript_T1::
	trainerbattle_single TRAINER_UNOVA_ROTA10_T1, Unova_Rota10_EventScript_T1_Intro, Unova_Rota10_EventScript_T1_Lose
	msgbox Unova_Rota10_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Unova_Rota10_EventScript_T1_Intro::
	.string "Shhh! Tem um POKéMON raro por aqui.$"

Unova_Rota10_EventScript_T1_Lose::
	.string "Assustei todo mundo com o meu grito.$"

Unova_Rota10_EventScript_T1_After::
	.string "Se você ouvir um barulhinho, é ele!$"

Unova_Rota10_EventScript_T2::
	trainerbattle_single TRAINER_UNOVA_ROTA10_T2, Unova_Rota10_EventScript_T2_Intro, Unova_Rota10_EventScript_T2_Lose
	msgbox Unova_Rota10_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Unova_Rota10_EventScript_T2_Intro::
	.string "O chão daqui treme quando alguém forte\n"
	.string "chega.$"

Unova_Rota10_EventScript_T2_Lose::
	.string "Tremeu tudo!$"

Unova_Rota10_EventScript_T2_After::
	.string "Ou será que era a minha perna?$"

Unova_Rota10_EventScript_T3::
	trainerbattle_single TRAINER_UNOVA_ROTA10_T3, Unova_Rota10_EventScript_T3_Intro, Unova_Rota10_EventScript_T3_Lose
	msgbox Unova_Rota10_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Unova_Rota10_EventScript_T3_Intro::
	.string "Eu perdi uma aposta e tenho que\n"
	.string "batalhar com todos!$"

Unova_Rota10_EventScript_T3_Lose::
	.string "Mais uma para a conta...$"

Unova_Rota10_EventScript_T3_After::
	.string "Só faltam noventa e sete.$"

Unova_Rota10_EventScript_LegendKyurem::
	lock
	faceplayer
	goto_if_unset FLAG_SYS_GAME_CLEAR, Unova_Rota10_EventScript_LegendKyurem_Asleep
	setwildbattle SPECIES_KYUREM, 58
	waitse
	playmoncry SPECIES_KYUREM, CRY_MODE_ENCOUNTER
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
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, Unova_Rota10_EventScript_LegendKyurem_Fainted
	setflag FLAG_UNOVA_HIDE_KYUREM
	release
	end

Unova_Rota10_EventScript_LegendKyurem_Fainted::
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	clearflag FLAG_UNOVA_HIDE_KYUREM
	fadescreen FADE_FROM_BLACK
	msgbox Regions_Text_LegendFled, MSGBOX_DEFAULT
	release
	end

Unova_Rota10_EventScript_LegendKyurem_Asleep::
	msgbox Unova_Rota10_EventScript_LegendKyurem_Text, MSGBOX_DEFAULT
	release
	end

Unova_Rota10_EventScript_LegendKyurem_Text::
	.string "Uma cratera de gelo. No fundo, algo oco\n"
	.string "respira.\p"
	.string "Talvez ele desperte para quem for\n"
	.string "CAMPEÃO daqui.$"

Unova_Rota10_EventScript_Item1::
	finditem ITEM_CHOICE_BAND
	end

Unova_Rota10_EventScript_Item2::
	finditem ITEM_PP_MAX
	end

Unova_Rota10_ShowCherenFinal::
	goto_if_set FLAG_UNOVA_TALE_CHERENFINAL, Unova_Rota10_HideCherenFinal
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 8, Unova_Rota10_HideCherenFinal
	clearflag FLAG_TEMP_14
	return

Unova_Rota10_HideCherenFinal::
	setflag FLAG_TEMP_14
	return

Unova_Rota10_EventScript_TaleCherenFinal::
	lock
	faceplayer
	msgbox Unova_Rota10_EventScript_TaleCherenFinal_Text, MSGBOX_DEFAULT
	goto_if_defeated TRAINER_UNOVA_TALE_CHEREN_FINAL, Unova_Rota10_EventScript_TaleCherenFinal_F1
	trainerbattle_no_intro TRAINER_UNOVA_TALE_CHEREN_FINAL, Unova_Rota10_EventScript_TaleCherenFinal_F1_Lose
Unova_Rota10_EventScript_TaleCherenFinal_F1::
	giveitem ITEM_FULL_RESTORE, 3
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox Unova_Rota10_EventScript_TaleCherenFinal_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_UNOVA_TALE_CHERENFINAL
	fadescreen FADE_FROM_BLACK
	release
	end

Unova_Rota10_EventScript_TaleCherenFinal_Text::
	.string "CHEREN: Agora eu sei. Força serve para\n"
	.string "proteger.\p"
	.string "Esta é a última estrada. Se eu não\n"
	.string "conseguir parar você aqui, então você\l"
	.string "consegue parar o N.\p"
	.string "Com tudo, tá?$"

Unova_Rota10_EventScript_TaleCherenFinal_F1_Lose::
	.string "CHEREN: É. É você mesmo.$"

Unova_Rota10_EventScript_TaleCherenFinal_After::
	.string "CHEREN: Vá. A BIANCA e eu seguramos o\n"
	.string "que vier de trás.$"

