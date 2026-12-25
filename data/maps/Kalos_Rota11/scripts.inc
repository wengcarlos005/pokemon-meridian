Kalos_Rota11_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Kalos_Rota11_OnTransition
	.byte 0

Kalos_Rota11_OnTransition::
	call Kalos_Rota11_ShowArma
	end

Kalos_Rota11_EventScript_Sign1::
	msgbox Kalos_Rota11_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Kalos_Rota11_EventScript_Sign1_Text::
	.string "ROTA 11\p"
	.string "Gruta dos Espelhos. Norte: SHALOUR$"

Kalos_Rota11_EventScript_T1::
	trainerbattle_single TRAINER_KALOS_ROTA11_T1, Kalos_Rota11_EventScript_T1_Intro, Kalos_Rota11_EventScript_T1_Lose
	msgbox Kalos_Rota11_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Kalos_Rota11_EventScript_T1_Intro::
	.string "Se eu ganhar, você me conta o seu\n"
	.string "segredo!$"

Kalos_Rota11_EventScript_T1_Lose::
	.string "Então conta mesmo assim?$"

Kalos_Rota11_EventScript_T1_After::
	.string "Amizade? Só isso? Uau.$"

Kalos_Rota11_EventScript_T2::
	trainerbattle_single TRAINER_KALOS_ROTA11_T2, Kalos_Rota11_EventScript_T2_Intro, Kalos_Rota11_EventScript_T2_Lose
	msgbox Kalos_Rota11_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Kalos_Rota11_EventScript_T2_Intro::
	.string "Um viajante! Traz notícias de outras\n"
	.string "terras?$"

Kalos_Rota11_EventScript_T2_Lose::
	.string "A notícia é que eu perdi.$"

Kalos_Rota11_EventScript_T2_After::
	.string "Dizem que os MERIDIANOS estão se\n"
	.string "mexendo.$"

Kalos_Rota11_EventScript_T3::
	trainerbattle_single TRAINER_KALOS_ROTA11_T3, Kalos_Rota11_EventScript_T3_Intro, Kalos_Rota11_EventScript_T3_Lose
	msgbox Kalos_Rota11_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Kalos_Rota11_EventScript_T3_Intro::
	.string "Eu sigo os treinadores fortes por aí.$"

Kalos_Rota11_EventScript_T3_Lose::
	.string "Achei quem eu procurava!$"

Kalos_Rota11_EventScript_T3_After::
	.string "Vou seguir você de longe. Bem de longe.$"

Kalos_Rota11_EventScript_LegendZygarde_10::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 6, Kalos_Rota11_EventScript_LegendZygarde_10_Asleep
	setwildbattle SPECIES_ZYGARDE_10, 48
	waitse
	playmoncry SPECIES_ZYGARDE_10, CRY_MODE_ENCOUNTER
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
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, Kalos_Rota11_EventScript_LegendZygarde_10_Fainted
	setflag FLAG_KALOS_HIDE_ZYGARDE_10
	release
	end

Kalos_Rota11_EventScript_LegendZygarde_10_Fainted::
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	clearflag FLAG_KALOS_HIDE_ZYGARDE_10
	fadescreen FADE_FROM_BLACK
	msgbox Regions_Text_LegendFled, MSGBOX_DEFAULT
	release
	end

Kalos_Rota11_EventScript_LegendZygarde_10_Asleep::
	msgbox Kalos_Rota11_EventScript_LegendZygarde_10_Text, MSGBOX_DEFAULT
	release
	end

Kalos_Rota11_EventScript_LegendZygarde_10_Text::
	.string "Pequenas células verdes se juntam na\n"
	.string "grama. Dois olhos o avaliam.\p"
	.string "Talvez ele repare em você com 6\n"
	.string "INSÍGNIAS desta região.$"

Kalos_Rota11_EventScript_Item1::
	finditem ITEM_KINGS_ROCK
	end

Kalos_Rota11_EventScript_Item2::
	finditem ITEM_EVERSTONE
	end

Kalos_Rota11_ShowArma::
	goto_if_unset FLAG_KALOS_VILLAIN_GONE, Kalos_Rota11_HideArma
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 7, Kalos_Rota11_HideArma
	clearflag FLAG_TEMP_14
	return

Kalos_Rota11_HideArma::
	setflag FLAG_TEMP_14
	return

Kalos_Rota11_EventScript_TaleArma::
	lock
	faceplayer
	goto_if_set FLAG_KALOS_TALE_ARMA, Kalos_Rota11_EventScript_TaleArma_Done
	msgbox Kalos_Rota11_EventScript_TaleArma_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
	goto Kalos_Rota11_EventScript_TaleArma_Go
Kalos_Rota11_EventScript_TaleArma_Done::
	msgbox Kalos_Rota11_EventScript_TaleArma_Again, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
Kalos_Rota11_EventScript_TaleArma_Go::
	closemessage
	setdynamicwarp MAP_KALOS_ROTA11, 12, 21
	warp MAP_KALOS_ROTA11_ARMA, 7, 17
	waitstate
	release
	end

Kalos_Rota11_EventScript_TaleArma_Text::
	.string "SERENA: Aqueles menires... são túmulos!\n"
	.string "E embaixo deles existe uma ARMA de três\l"
	.string "mil anos!\p"
	.string "A EQUIPE FLARE vai dispará-la com a\n"
	.string "vida de um POKéMON lendário. KALOS\l"
	.string "inteira ia virar uma flor murcha.\p"
	.string "Eu achei a entrada. Vamos?$"

Kalos_Rota11_EventScript_TaleArma_Again::
	.string "SERENA: O buraco de GEOSENGE ainda\n"
	.string "está aberto. Quer descer?$"

