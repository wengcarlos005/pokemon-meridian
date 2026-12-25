Orange_Pinkan_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Orange_Pinkan_OnTransition
	.byte 0

Orange_Pinkan_OnTransition::
	call Orange_Pinkan_ShowColecionador
	end

Orange_Pinkan_EventScript_Sign1::
	msgbox Orange_Pinkan_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Orange_Pinkan_EventScript_Sign1_Text::
	.string "ILHA PINKAN\p"
	.string "Reserva natural. As frutinhas daqui\n"
	.string "pintam tudo de rosa.$"

Orange_Pinkan_EventScript_Rival::
	lock
	faceplayer
	msgbox Orange_Pinkan_EventScript_Rival_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_ORANGE_RIVAL_2, Orange_Pinkan_EventScript_Rival_Lose
	msgbox Orange_Pinkan_EventScript_Rival_After, MSGBOX_DEFAULT
	giveitem ITEM_KANGASKHANITE
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_ORANGE_RIVAL_2
	fadescreen FADE_FROM_BLACK
	release
	end

Orange_Pinkan_EventScript_Rival_Intro::
	.string "TRACEY: Vim ver os POKéMON cor-de-rosa\n"
	.string "e achei você!\p"
	.string "O meu caderno está quase cheio. Falta a\n"
	.string "última página.$"

Orange_Pinkan_EventScript_Rival_Lose::
	.string "TRACEY: Que página! É a mais bonita de\n"
	.string "todas.$"

Orange_Pinkan_EventScript_Rival_After::
	.string "TRACEY: Vou mandar o desenho para o\n"
	.string "professor CARVALHO. Ganhe do DRAKE,\l"
	.string "tá?$"

Orange_Pinkan_EventScript_T1::
	trainerbattle_single TRAINER_ORANGE_PINKAN_T1, Orange_Pinkan_EventScript_T1_Intro, Orange_Pinkan_EventScript_T1_Lose
	msgbox Orange_Pinkan_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Orange_Pinkan_EventScript_T1_Intro::
	.string "Um dia ainda vou para a LIGA!$"

Orange_Pinkan_EventScript_T1_Lose::
	.string "Um dia. Hoje não.$"

Orange_Pinkan_EventScript_T1_After::
	.string "Deixa um lugar para mim lá.$"

Orange_Pinkan_EventScript_T2::
	trainerbattle_single TRAINER_ORANGE_PINKAN_T2, Orange_Pinkan_EventScript_T2_Intro, Orange_Pinkan_EventScript_T2_Lose
	msgbox Orange_Pinkan_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Orange_Pinkan_EventScript_T2_Intro::
	.string "Eu treino aqui desde que o sol nasceu.$"

Orange_Pinkan_EventScript_T2_Lose::
	.string "E ele ainda nem se pôs...$"

Orange_Pinkan_EventScript_T2_After::
	.string "Amanhã eu acordo mais cedo ainda.$"

Orange_Pinkan_EventScript_T3::
	trainerbattle_single TRAINER_ORANGE_PINKAN_T3, Orange_Pinkan_EventScript_T3_Intro, Orange_Pinkan_EventScript_T3_Lose
	msgbox Orange_Pinkan_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Orange_Pinkan_EventScript_T3_Intro::
	.string "Eu coleciono batalhas. Faltava a sua!$"

Orange_Pinkan_EventScript_T3_Lose::
	.string "Essa vai para a parte triste do álbum.$"

Orange_Pinkan_EventScript_T3_After::
	.string "Página doze: você, sorrindo.$"

Orange_Pinkan_EventScript_LegendMoltres::
	lock
	faceplayer
	goto_if_unset FLAG_SYS_GAME_CLEAR, Orange_Pinkan_EventScript_LegendMoltres_Asleep
	setwildbattle SPECIES_MOLTRES, 58
	waitse
	playmoncry SPECIES_MOLTRES, CRY_MODE_ENCOUNTER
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
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, Orange_Pinkan_EventScript_LegendMoltres_Fainted
	setflag FLAG_ORANGE_HIDE_MOLTRES
	release
	end

Orange_Pinkan_EventScript_LegendMoltres_Fainted::
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	clearflag FLAG_ORANGE_HIDE_MOLTRES
	fadescreen FADE_FROM_BLACK
	msgbox Regions_Text_LegendFled, MSGBOX_DEFAULT
	release
	end

Orange_Pinkan_EventScript_LegendMoltres_Asleep::
	msgbox Orange_Pinkan_EventScript_LegendMoltres_Text, MSGBOX_DEFAULT
	release
	end

Orange_Pinkan_EventScript_LegendMoltres_Text::
	.string "As folhas estão mornas. Alguma coisa\n"
	.string "brilhante passou por aqui.\p"
	.string "Talvez ele desperte para quem for\n"
	.string "CAMPEÃO daqui.$"

Orange_Pinkan_EventScript_Item1::
	finditem ITEM_SHINY_CHARM
	end

Orange_Pinkan_EventScript_Item2::
	finditem ITEM_MAX_REVIVE
	end

Orange_Pinkan_EventScript_Item3::
	finditem ITEM_DRAGON_SCALE
	end

Orange_Pinkan_ShowColecionador::
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 4, Orange_Pinkan_HideColecionador
	clearflag FLAG_TEMP_14
	return

Orange_Pinkan_HideColecionador::
	setflag FLAG_TEMP_14
	return

Orange_Pinkan_EventScript_TaleColecionador::
	lock
	faceplayer
	goto_if_set FLAG_ORANGE_TALE_COLECIONADOR, Orange_Pinkan_EventScript_TaleColecionador_Done
	msgbox Orange_Pinkan_EventScript_TaleColecionador_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
	goto Orange_Pinkan_EventScript_TaleColecionador_Go
Orange_Pinkan_EventScript_TaleColecionador_Done::
	msgbox Orange_Pinkan_EventScript_TaleColecionador_Again, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
Orange_Pinkan_EventScript_TaleColecionador_Go::
	closemessage
	setdynamicwarp MAP_ORANGE_PINKAN, 31, 11
	warp MAP_ORANGE_PINKAN_COLECIONADOR, 7, 17
	waitstate
	release
	end

Orange_Pinkan_EventScript_TaleColecionador_Text::
	.string "A profecia de SHAMOUTI diz: não\n"
	.string "perturbe o FOGO, o GELO e o RAIO, ou o\l"
	.string "mundo vai acabar em água.\p"
	.string "Um COLECIONADOR prendeu as três aves\n"
	.string "no navio voador dele! O mar já está\l"
	.string "girando ao contrário!\p"
	.string "A profecia fala também de um ESCOLHIDO.\n"
	.string "Tem coragem de subir?$"

Orange_Pinkan_EventScript_TaleColecionador_Again::
	.string "Quer subir de novo ao navio do\n"
	.string "COLECIONADOR?$"

