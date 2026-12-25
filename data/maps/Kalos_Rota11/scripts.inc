Kalos_Rota11_MapScripts::
	.byte 0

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
	setflag FLAG_KALOS_HIDE_ZYGARDE_10
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, EventScript_RemoveStaticMon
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

