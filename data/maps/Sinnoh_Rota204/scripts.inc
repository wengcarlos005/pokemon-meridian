Sinnoh_Rota204_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Sinnoh_Rota204_OnTransition
	.byte 0

Sinnoh_Rota204_OnTransition::
	call Sinnoh_Rota204_ShowEolica
	end

Sinnoh_Rota204_EventScript_Sign1::
	msgbox Sinnoh_Rota204_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Sinnoh_Rota204_EventScript_Sign1_Text::
	.string "ROTA 204\p"
	.string "BOSQUE DE ETERNA ao norte. Não ande só!$"

Sinnoh_Rota204_EventScript_T1::
	trainerbattle_single TRAINER_SINNOH_ROTA204_T1, Sinnoh_Rota204_EventScript_T1_Intro, Sinnoh_Rota204_EventScript_T1_Lose
	msgbox Sinnoh_Rota204_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Rota204_EventScript_T1_Intro::
	.string "Vamos ver se o seu laço é de verdade!$"

Sinnoh_Rota204_EventScript_T1_Lose::
	.string "É de verdade, sim.$"

Sinnoh_Rota204_EventScript_T1_After::
	.string "Cuide deles. Eles cuidam de você.$"

Sinnoh_Rota204_EventScript_T2::
	trainerbattle_single TRAINER_SINNOH_ROTA204_T2, Sinnoh_Rota204_EventScript_T2_Intro, Sinnoh_Rota204_EventScript_T2_Lose
	msgbox Sinnoh_Rota204_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Rota204_EventScript_T2_Intro::
	.string "Peguei o ônibus errado e vim parar aqui.$"

Sinnoh_Rota204_EventScript_T2_Lose::
	.string "Hoje nada dá certo.$"

Sinnoh_Rota204_EventScript_T2_After::
	.string "Pelo menos a paisagem é linda.$"

Sinnoh_Rota204_EventScript_T3::
	trainerbattle_single TRAINER_SINNOH_ROTA204_T3, Sinnoh_Rota204_EventScript_T3_Intro, Sinnoh_Rota204_EventScript_T3_Lose
	msgbox Sinnoh_Rota204_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Rota204_EventScript_T3_Intro::
	.string "Cuidado, eu fico bravo quando perco!$"

Sinnoh_Rota204_EventScript_T3_Lose::
	.string "Hum. Nem fiquei tão bravo.$"

Sinnoh_Rota204_EventScript_T3_After::
	.string "Acho que estou crescendo.$"

Sinnoh_Rota204_EventScript_T4::
	trainerbattle_single TRAINER_SINNOH_ROTA204_T4, Sinnoh_Rota204_EventScript_T4_Intro, Sinnoh_Rota204_EventScript_T4_Lose
	msgbox Sinnoh_Rota204_EventScript_T4_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Rota204_EventScript_T4_Intro::
	.string "Meus POKéMON estavam com saudade de\n"
	.string "batalha.$"

Sinnoh_Rota204_EventScript_T4_Lose::
	.string "Agora estão com saudade da cama.$"

Sinnoh_Rota204_EventScript_T4_After::
	.string "Eles gostaram de você. Eu também.$"

Sinnoh_Rota204_EventScript_LegendMesprit::
	lock
	faceplayer
	goto_if_unset FLAG_SINNOH_TALE_COLUNALANCA, Sinnoh_Rota204_EventScript_LegendMesprit_Asleep
	setwildbattle SPECIES_MESPRIT, 59
	waitse
	playmoncry SPECIES_MESPRIT, CRY_MODE_ENCOUNTER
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
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, Sinnoh_Rota204_EventScript_LegendMesprit_Fainted
	setflag FLAG_SINNOH_HIDE_MESPRIT
	release
	end

Sinnoh_Rota204_EventScript_LegendMesprit_Fainted::
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	clearflag FLAG_SINNOH_HIDE_MESPRIT
	fadescreen FADE_FROM_BLACK
	msgbox Regions_Text_LegendFled, MSGBOX_DEFAULT
	release
	end

Sinnoh_Rota204_EventScript_LegendMesprit_Asleep::
	msgbox Sinnoh_Rota204_EventScript_LegendMesprit_Text, MSGBOX_DEFAULT
	release
	end

Sinnoh_Rota204_EventScript_LegendMesprit_Text::
	.string "No meio do lago, uma luz rosa sobe e\n"
	.string "desce, como se respirasse.$"

Sinnoh_Rota204_EventScript_Item1::
	finditem ITEM_LEAF_STONE
	end

Sinnoh_Rota204_EventScript_Item2::
	finditem ITEM_HONEY
	end

Sinnoh_Rota204_ShowEolica::
	goto_if_set FLAG_SINNOH_TALE_EOLICA, Sinnoh_Rota204_HideEolica
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 1, Sinnoh_Rota204_HideEolica
	clearflag FLAG_TEMP_14
	return

Sinnoh_Rota204_HideEolica::
	setflag FLAG_TEMP_14
	return

Sinnoh_Rota204_EventScript_TaleEolica::
	lock
	faceplayer
	msgbox Sinnoh_Rota204_EventScript_TaleEolica_Text, MSGBOX_DEFAULT
	goto_if_defeated TRAINER_SINNOH_TALE_EOLICA, Sinnoh_Rota204_EventScript_TaleEolica_F1
	trainerbattle_no_intro TRAINER_SINNOH_TALE_EOLICA, Sinnoh_Rota204_EventScript_TaleEolica_F1_Lose
Sinnoh_Rota204_EventScript_TaleEolica_F1::
	giveitem ITEM_HONEY, 3
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox Sinnoh_Rota204_EventScript_TaleEolica_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_SINNOH_TALE_EOLICA
	fadescreen FADE_FROM_BLACK
	release
	end

Sinnoh_Rota204_EventScript_TaleEolica_Text::
	.string "MARS: A USINA EÓLICA do vale agora é da\n"
	.string "EQUIPE GALÁCTICA!\p"
	.string "Prendemos o engenheiro lá dentro. A\n"
	.string "menina dele não para de chorar. Que\l"
	.string "barulho!\p"
	.string "Vamos resolver numa luta. Se eu perder,\n"
	.string "eu saio.$"

Sinnoh_Rota204_EventScript_TaleEolica_F1_Lose::
	.string "MARS: O meu PURUGLY... perdeu para\n"
	.string "isso?!$"

Sinnoh_Rota204_EventScript_TaleEolica_After::
	.string "MARS: Tudo bem, já temos energia de\n"
	.string "sobra para o chefe.\p"
	.string "Lembre de mim: MARS, comandante\n"
	.string "GALÁCTICA!\p"
	.string "(Uma menina corre e abraça o pai. Ela\n"
	.string "deixa um presente na sua mão.)$"

