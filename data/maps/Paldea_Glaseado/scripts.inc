Paldea_Glaseado_MapScripts::
	.byte 0

Paldea_Glaseado_EventScript_Sign1::
	msgbox Paldea_Glaseado_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Paldea_Glaseado_EventScript_Sign1_Text::
	.string "MONTE GLASEADO\p"
	.string "Neve em cima do sol. Norte: MONTENEVERA$"

Paldea_Glaseado_EventScript_T1::
	trainerbattle_single TRAINER_PALDEA_GLASEADO_T1, Paldea_Glaseado_EventScript_T1_Intro, Paldea_Glaseado_EventScript_T1_Lose
	msgbox Paldea_Glaseado_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Paldea_Glaseado_EventScript_T1_Intro::
	.string "Eu estava esperando alguém melhor que\n"
	.string "o eco.$"

Paldea_Glaseado_EventScript_T1_Lose::
	.string "O eco nunca me venceu.$"

Paldea_Glaseado_EventScript_T1_After::
	.string "Olá-á-á! Viu? Ele é educado.$"

Paldea_Glaseado_EventScript_T2::
	trainerbattle_single TRAINER_PALDEA_GLASEADO_T2, Paldea_Glaseado_EventScript_T2_Intro, Paldea_Glaseado_EventScript_T2_Lose
	msgbox Paldea_Glaseado_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Paldea_Glaseado_EventScript_T2_Intro::
	.string "Estou a três vitórias do meu recorde!$"

Paldea_Glaseado_EventScript_T2_Lose::
	.string "Continuo a três vitórias...$"

Paldea_Glaseado_EventScript_T2_After::
	.string "O meu recorde é três. Não ria.$"

Paldea_Glaseado_EventScript_T3::
	trainerbattle_single TRAINER_PALDEA_GLASEADO_T3, Paldea_Glaseado_EventScript_T3_Intro, Paldea_Glaseado_EventScript_T3_Lose
	msgbox Paldea_Glaseado_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Paldea_Glaseado_EventScript_T3_Intro::
	.string "O vento virou. Sinal de batalha!$"

Paldea_Glaseado_EventScript_T3_Lose::
	.string "Virou para o seu lado.$"

Paldea_Glaseado_EventScript_T3_After::
	.string "Quando ele vira de novo, me avisa.$"

Paldea_Glaseado_EventScript_LegendWo_Chien::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 8, Paldea_Glaseado_EventScript_LegendWo_Chien_Asleep
	setwildbattle SPECIES_WO_CHIEN, 55
	waitse
	playmoncry SPECIES_WO_CHIEN, CRY_MODE_ENCOUNTER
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
	setflag FLAG_PALDEA_HIDE_WO_CHIEN
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, EventScript_RemoveStaticMon
	release
	end

Paldea_Glaseado_EventScript_LegendWo_Chien_Asleep::
	msgbox Paldea_Glaseado_EventScript_LegendWo_Chien_Text, MSGBOX_DEFAULT
	release
	end

Paldea_Glaseado_EventScript_LegendWo_Chien_Text::
	.string "Folhas secas escrevem palavras na\n"
	.string "neve. Você prefere não ler.\p"
	.string "Talvez ele repare em você com 8\n"
	.string "INSÍGNIAS desta região.$"

Paldea_Glaseado_EventScript_Item1::
	finditem ITEM_ICE_STONE
	end

Paldea_Glaseado_EventScript_Item2::
	finditem ITEM_NEVERMELTICE
	end

Paldea_Glaseado_EventScript_Item3::
	finditem ITEM_ABILITY_CAPSULE
	end

