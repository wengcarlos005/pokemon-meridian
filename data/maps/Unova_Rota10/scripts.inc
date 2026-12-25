Unova_Rota10_MapScripts::
	.byte 0

Unova_Rota10_EventScript_Sign1::
	msgbox Unova_Rota10_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Unova_Rota10_EventScript_Sign1_Text::
	.string "ROTA 10\p"
	.string "Oito portões, oito provas. Norte: LIGA$"

Unova_Rota10_EventScript_Rival::
	lock
	faceplayer
	msgbox Unova_Rota10_EventScript_Rival_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_UNOVA_RIVAL_3, Unova_Rota10_EventScript_Rival_Lose
	msgbox Unova_Rota10_EventScript_Rival_After, MSGBOX_DEFAULT
	giveitem ITEM_BANETTITE
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_UNOVA_RIVAL_3
	fadescreen FADE_FROM_BLACK
	release
	end

Unova_Rota10_EventScript_Rival_Intro::
	.string "N: GHETSIS me usou. Eu sei disso agora.\p"
	.string "Eu não luto mais por ele. Luto para\n"
	.string "agradecer. Vem!$"

Unova_Rota10_EventScript_Rival_Lose::
	.string "N: Verdade. É a sua. É a nossa.$"

Unova_Rota10_EventScript_Rival_After::
	.string "N: Sonhos são para virar verdade. Vá. Eu\n"
	.string "vou viajar e ouvir mais vozes.$"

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
	setflag FLAG_UNOVA_HIDE_KYUREM
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, EventScript_RemoveStaticMon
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

