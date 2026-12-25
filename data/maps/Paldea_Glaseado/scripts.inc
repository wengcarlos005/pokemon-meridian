Paldea_Glaseado_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Paldea_Glaseado_OnTransition
	.byte 0

Paldea_Glaseado_OnTransition::
	call Paldea_Glaseado_ShowOrtega
	end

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
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, Paldea_Glaseado_EventScript_LegendWo_Chien_Fainted
	setflag FLAG_PALDEA_HIDE_WO_CHIEN
	release
	end

Paldea_Glaseado_EventScript_LegendWo_Chien_Fainted::
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	clearflag FLAG_PALDEA_HIDE_WO_CHIEN
	fadescreen FADE_FROM_BLACK
	msgbox Regions_Text_LegendFled, MSGBOX_DEFAULT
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

Paldea_Glaseado_ShowOrtega::
	goto_if_set FLAG_PALDEA_TALE_ORTEGA, Paldea_Glaseado_HideOrtega
	goto_if_unset FLAG_PALDEA_TALE_MELA, Paldea_Glaseado_HideOrtega
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 5, Paldea_Glaseado_HideOrtega
	clearflag FLAG_TEMP_14
	return

Paldea_Glaseado_HideOrtega::
	setflag FLAG_TEMP_14
	return

Paldea_Glaseado_EventScript_TaleOrtega::
	lock
	faceplayer
	msgbox Paldea_Glaseado_EventScript_TaleOrtega_Text, MSGBOX_DEFAULT
	goto_if_defeated TRAINER_PALDEA_TALE_ORTEGA, Paldea_Glaseado_EventScript_TaleOrtega_F1
	trainerbattle_no_intro TRAINER_PALDEA_TALE_ORTEGA, Paldea_Glaseado_EventScript_TaleOrtega_F1_Lose
Paldea_Glaseado_EventScript_TaleOrtega_F1::
	giveitem ITEM_PIXIE_PLATE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox Paldea_Glaseado_EventScript_TaleOrtega_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_PALDEA_TALE_ORTEGA
	fadescreen FADE_FROM_BLACK
	release
	end

Paldea_Glaseado_EventScript_TaleOrtega_Text::
	.string "ORTEGA: RUCHBAH, a turma das FADAS! O\n"
	.string "estilista das roupas da STAR sou EU!\p"
	.string "O seu casaco é uma ofensa. Vou\n"
	.string "remodelar você!$"

Paldea_Glaseado_EventScript_TaleOrtega_F1_Lose::
	.string "ORTEGA: A costura abriu!$"

Paldea_Glaseado_EventScript_TaleOrtega_After::
	.string "ORTEGA: ...O corte do seu time é\n"
	.string "impecável. Odeio admitir.\p"
	.string "A gente nunca devolveu um soco, sabia?\n"
	.string "No dia do GRANDE BASTA, os valentões\l"
	.string "saíram da escola. E a culpa ficou com a\l"
	.string "gente.$"

