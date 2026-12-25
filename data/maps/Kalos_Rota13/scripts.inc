Kalos_Rota13_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Kalos_Rota13_OnTransition
	.byte 0

Kalos_Rota13_OnTransition::
	call Kalos_Rota13_ShowUsina
	end

Kalos_Rota13_EventScript_Sign1::
	msgbox Kalos_Rota13_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Kalos_Rota13_EventScript_Sign1_Text::
	.string "DESERTO DE LUMIOSE\p"
	.string "A usina zumbe ao longe.$"

Kalos_Rota13_EventScript_T1::
	trainerbattle_single TRAINER_KALOS_ROTA13_T1, Kalos_Rota13_EventScript_T1_Intro, Kalos_Rota13_EventScript_T1_Lose
	msgbox Kalos_Rota13_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Kalos_Rota13_EventScript_T1_Intro::
	.string "Você tem INSÍGNIAS? Então serve!$"

Kalos_Rota13_EventScript_T1_Lose::
	.string "Agora eu sei como você as ganhou.$"

Kalos_Rota13_EventScript_T1_After::
	.string "Vou atrás das minhas também.$"

Kalos_Rota13_EventScript_T2::
	trainerbattle_single TRAINER_KALOS_ROTA13_T2, Kalos_Rota13_EventScript_T2_Intro, Kalos_Rota13_EventScript_T2_Lose
	msgbox Kalos_Rota13_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Kalos_Rota13_EventScript_T2_Intro::
	.string "O segredo é respirar fundo.$"

Kalos_Rota13_EventScript_T2_Lose::
	.string "Fiquei sem ar!$"

Kalos_Rota13_EventScript_T2_After::
	.string "Inspira... expira... perde... aprende.$"

Kalos_Rota13_EventScript_T3::
	trainerbattle_single TRAINER_KALOS_ROTA13_T3, Kalos_Rota13_EventScript_T3_Intro, Kalos_Rota13_EventScript_T3_Lose
	msgbox Kalos_Rota13_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Kalos_Rota13_EventScript_T3_Intro::
	.string "Eu treino aqui desde que o sol nasceu.$"

Kalos_Rota13_EventScript_T3_Lose::
	.string "E ele ainda nem se pôs...$"

Kalos_Rota13_EventScript_T3_After::
	.string "Amanhã eu acordo mais cedo ainda.$"

Kalos_Rota13_EventScript_Item1::
	finditem ITEM_ELECTIRIZER
	end

Kalos_Rota13_EventScript_Item2::
	finditem ITEM_ZAP_PLATE
	end

Kalos_Rota13_ShowUsina::
	goto_if_set FLAG_KALOS_TALE_USINA, Kalos_Rota13_HideUsina
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 4, Kalos_Rota13_HideUsina
	clearflag FLAG_TEMP_14
	return

Kalos_Rota13_HideUsina::
	setflag FLAG_TEMP_14
	return

Kalos_Rota13_EventScript_TaleUsina::
	lock
	faceplayer
	msgbox Kalos_Rota13_EventScript_TaleUsina_Text, MSGBOX_DEFAULT
	goto_if_defeated TRAINER_KALOS_TALE_USINA, Kalos_Rota13_EventScript_TaleUsina_F1
	trainerbattle_no_intro TRAINER_KALOS_TALE_USINA, Kalos_Rota13_EventScript_TaleUsina_F1_Lose
Kalos_Rota13_EventScript_TaleUsina_F1::
	giveitem ITEM_THUNDER_STONE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox Kalos_Rota13_EventScript_TaleUsina_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_KALOS_TALE_USINA
	fadescreen FADE_FROM_BLACK
	release
	end

Kalos_Rota13_EventScript_TaleUsina_Text::
	.string "ALIANA: A USINA de KALOS agora dá\n"
	.string "energia para um projeto muito maior.\p"
	.string "LUMIOSE está no escuro? Que pena. A\n"
	.string "beleza exige sacrifícios. Dos outros.$"

Kalos_Rota13_EventScript_TaleUsina_F1_Lose::
	.string "ALIANA: O meu cabelo... está em pé!$"

Kalos_Rota13_EventScript_TaleUsina_After::
	.string "ALIANA: Já roubamos o bastante. O\n"
	.string "chefe só precisava desta última carga.\p"
	.string "(As luzes de LUMIOSE voltaram! O\n"
	.string "CLEMONT deve estar no GINÁSIO.)$"

Kalos_Rota13_EventScript_TaleArgola::
	lock
	goto_if_unset FLAG_SYS_GAME_CLEAR, Kalos_Rota13_EventScript_TaleArgola_Asleep
	goto_if_unset FLAG_KALOS_RIFT_HOOPA_CONFINED, Kalos_Rota13_EventScript_TaleArgola_0
	msgbox Kalos_Rota13_EventScript_TaleArgola_Empty, MSGBOX_DEFAULT
	release
	end

Kalos_Rota13_EventScript_TaleArgola_Asleep::
	msgbox Kalos_Rota13_EventScript_TaleArgola_Hint, MSGBOX_DEFAULT
	release
	end

Kalos_Rota13_EventScript_TaleArgola_0::
	bufferspeciesname STR_VAR_1, SPECIES_HOOPA_CONFINED
	msgbox Kalos_Rota13_EventScript_TaleArgola_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
	closemessage
	setwildbattle SPECIES_HOOPA_CONFINED, 71
	playmoncry SPECIES_HOOPA_CONFINED, CRY_MODE_ENCOUNTER
	waitmoncry
	playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
	special BattleSetup_StartLegendaryBattle
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Regions_EventScript_RiftCloses
	setflag FLAG_KALOS_RIFT_HOOPA_CONFINED
	setflag FLAG_KALOS_TALE_ARGOLA
	release
	end

Kalos_Rota13_EventScript_TaleArgola_Text::
	.string "Uma argola de ouro flutua sobre a areia,\n"
	.string "e uma mão sai de dentro! É o\l"
	.string "{STR_VAR_1}! Quer brincar?$"

Kalos_Rota13_EventScript_TaleArgola_Hint::
	.string "Uma argola de ouro no meio da areia. Do\n"
	.string "outro lado dela, a paisagem é outra.$"

Kalos_Rota13_EventScript_TaleArgola_Empty::
	.string "Só areia. A argola foi pregar peças em\n"
	.string "outro lugar.$"

