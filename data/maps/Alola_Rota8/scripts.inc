Alola_Rota8_MapScripts::
	.byte 0

Alola_Rota8_EventScript_Sign1::
	msgbox Alola_Rota8_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Alola_Rota8_EventScript_Sign1_Text::
	.string "PARQUE DO VULCÃO WELA\p"
	.string "Chão quente!$"

Alola_Rota8_EventScript_T1::
	trainerbattle_single TRAINER_ALOLA_ROTA8_T1, Alola_Rota8_EventScript_T1_Intro, Alola_Rota8_EventScript_T1_Lose
	msgbox Alola_Rota8_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Alola_Rota8_EventScript_T1_Intro::
	.string "Shhh! Tem um POKéMON raro por aqui.$"

Alola_Rota8_EventScript_T1_Lose::
	.string "Assustei todo mundo com o meu grito.$"

Alola_Rota8_EventScript_T1_After::
	.string "Se você ouvir um barulhinho, é ele!$"

Alola_Rota8_EventScript_T2::
	trainerbattle_single TRAINER_ALOLA_ROTA8_T2, Alola_Rota8_EventScript_T2_Intro, Alola_Rota8_EventScript_T2_Lose
	msgbox Alola_Rota8_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Alola_Rota8_EventScript_T2_Intro::
	.string "Parou, olhou, batalhou! É a regra da\n"
	.string "estrada.$"

Alola_Rota8_EventScript_T2_Lose::
	.string "A regra não falava em perder.$"

Alola_Rota8_EventScript_T2_After::
	.string "Quem perde conta a história. Também é\n"
	.string "regra.$"

Alola_Rota8_EventScript_T3::
	trainerbattle_single TRAINER_ALOLA_ROTA8_T3, Alola_Rota8_EventScript_T3_Intro, Alola_Rota8_EventScript_T3_Lose
	msgbox Alola_Rota8_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Alola_Rota8_EventScript_T3_Intro::
	.string "Já fui mais jovem, mas nunca fui mais\n"
	.string "forte!$"

Alola_Rota8_EventScript_T3_Lose::
	.string "Fui mais forte, sim. Ontem.$"

Alola_Rota8_EventScript_T3_After::
	.string "A estrada ensina quem anda nela.$"

Alola_Rota8_EventScript_LegendTapu_Lele::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 7, Alola_Rota8_EventScript_LegendTapu_Lele_Asleep
	setwildbattle SPECIES_TAPU_LELE, 48
	waitse
	playmoncry SPECIES_TAPU_LELE, CRY_MODE_ENCOUNTER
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
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, Alola_Rota8_EventScript_LegendTapu_Lele_Fainted
	setflag FLAG_ALOLA_HIDE_TAPU_LELE
	release
	end

Alola_Rota8_EventScript_LegendTapu_Lele_Fainted::
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	clearflag FLAG_ALOLA_HIDE_TAPU_LELE
	fadescreen FADE_FROM_BLACK
	msgbox Regions_Text_LegendFled, MSGBOX_DEFAULT
	release
	end

Alola_Rota8_EventScript_LegendTapu_Lele_Asleep::
	msgbox Alola_Rota8_EventScript_LegendTapu_Lele_Text, MSGBOX_DEFAULT
	release
	end

Alola_Rota8_EventScript_LegendTapu_Lele_Text::
	.string "Escamas coloridas caem do céu como\n"
	.string "neve. Dão vontade de dormir.\p"
	.string "Talvez ele repare em você com 7\n"
	.string "INSÍGNIAS desta região.$"

Alola_Rota8_EventScript_Item1::
	finditem ITEM_CHARCOAL
	end

Alola_Rota8_EventScript_Item2::
	finditem ITEM_FIRE_STONE
	end

Alola_Rota8_EventScript_TaleTrovao::
	lock
	goto_if_unset FLAG_SYS_GAME_CLEAR, Alola_Rota8_EventScript_TaleTrovao_Asleep
	goto_if_unset FLAG_ALOLA_RIFT_ZERAORA, Alola_Rota8_EventScript_TaleTrovao_0
	msgbox Alola_Rota8_EventScript_TaleTrovao_Empty, MSGBOX_DEFAULT
	release
	end

Alola_Rota8_EventScript_TaleTrovao_Asleep::
	msgbox Alola_Rota8_EventScript_TaleTrovao_Hint, MSGBOX_DEFAULT
	release
	end

Alola_Rota8_EventScript_TaleTrovao_0::
	bufferspeciesname STR_VAR_1, SPECIES_ZERAORA
	msgbox Alola_Rota8_EventScript_TaleTrovao_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
	closemessage
	setwildbattle SPECIES_ZERAORA, 63
	playmoncry SPECIES_ZERAORA, CRY_MODE_ENCOUNTER
	waitmoncry
	playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
	special BattleSetup_StartLegendaryBattle
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Regions_EventScript_RiftCloses
	setflag FLAG_ALOLA_RIFT_ZERAORA
	setflag FLAG_ALOLA_TALE_TROVAO
	release
	end

Alola_Rota8_EventScript_TaleTrovao_Text::
	.string "Um trovão correu pelo chão, sobre\n"
	.string "quatro patas! É o {STR_VAR_1}! Quer\l"
	.string "enfrentar?$"

Alola_Rota8_EventScript_TaleTrovao_Hint::
	.string "O capim está queimado em zigue-zague.\n"
	.string "Alguém muito rápido passa por aqui.$"

Alola_Rota8_EventScript_TaleTrovao_Empty::
	.string "O capim cresceu de novo.$"

