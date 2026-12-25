Paldea_Oeste3_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Paldea_Oeste3_OnTransition
	.byte 0

Paldea_Oeste3_OnTransition::
	call Paldea_Oeste3_ShowTitan5
	end

Paldea_Oeste3_EventScript_Sign1::
	msgbox Paldea_Oeste3_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Paldea_Oeste3_EventScript_Sign1_Text::
	.string "PRADO ALTO\p"
	.string "Leste: MEDALI$"

Paldea_Oeste3_EventScript_T1::
	trainerbattle_single TRAINER_PALDEA_OESTE3_T1, Paldea_Oeste3_EventScript_T1_Intro, Paldea_Oeste3_EventScript_T1_Lose
	msgbox Paldea_Oeste3_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Paldea_Oeste3_EventScript_T1_Intro::
	.string "Parou, olhou, batalhou! É a regra da\n"
	.string "estrada.$"

Paldea_Oeste3_EventScript_T1_Lose::
	.string "A regra não falava em perder.$"

Paldea_Oeste3_EventScript_T1_After::
	.string "Quem perde conta a história. Também é\n"
	.string "regra.$"

Paldea_Oeste3_EventScript_T2::
	trainerbattle_single TRAINER_PALDEA_OESTE3_T2, Paldea_Oeste3_EventScript_T2_Intro, Paldea_Oeste3_EventScript_T2_Lose
	msgbox Paldea_Oeste3_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Paldea_Oeste3_EventScript_T2_Intro::
	.string "Troquei figurinhas o dia todo. Hora da\n"
	.string "ação!$"

Paldea_Oeste3_EventScript_T2_Lose::
	.string "Troco esta derrota por uma figurinha?$"

Paldea_Oeste3_EventScript_T2_After::
	.string "Tenho três repetidas, quer?$"

Paldea_Oeste3_EventScript_T3::
	trainerbattle_single TRAINER_PALDEA_OESTE3_T3, Paldea_Oeste3_EventScript_T3_Intro, Paldea_Oeste3_EventScript_T3_Lose
	msgbox Paldea_Oeste3_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Paldea_Oeste3_EventScript_T3_Intro::
	.string "Aqui não passa ninguém sem treinar!$"

Paldea_Oeste3_EventScript_T3_Lose::
	.string "Você passou por cima.$"

Paldea_Oeste3_EventScript_T3_After::
	.string "Treino é todo dia, chuva ou sol.$"

Paldea_Oeste3_EventScript_LegendChi_Yu::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 8, Paldea_Oeste3_EventScript_LegendChi_Yu_Asleep
	setwildbattle SPECIES_CHI_YU, 55
	waitse
	playmoncry SPECIES_CHI_YU, CRY_MODE_ENCOUNTER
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
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, Paldea_Oeste3_EventScript_LegendChi_Yu_Fainted
	setflag FLAG_PALDEA_HIDE_CHI_YU
	release
	end

Paldea_Oeste3_EventScript_LegendChi_Yu_Fainted::
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	clearflag FLAG_PALDEA_HIDE_CHI_YU
	fadescreen FADE_FROM_BLACK
	msgbox Regions_Text_LegendFled, MSGBOX_DEFAULT
	release
	end

Paldea_Oeste3_EventScript_LegendChi_Yu_Asleep::
	msgbox Paldea_Oeste3_EventScript_LegendChi_Yu_Text, MSGBOX_DEFAULT
	release
	end

Paldea_Oeste3_EventScript_LegendChi_Yu_Text::
	.string "Duas contas de fogo flutuam, chorando\n"
	.string "faíscas.\p"
	.string "Talvez ele repare em você com 8\n"
	.string "INSÍGNIAS desta região.$"

Paldea_Oeste3_EventScript_Item1::
	finditem ITEM_STAR_PIECE
	end

Paldea_Oeste3_EventScript_Item2::
	finditem ITEM_LIFE_ORB
	end

Paldea_Oeste3_ShowTitan5::
	goto_if_set FLAG_PALDEA_TALE_TITAN5, Paldea_Oeste3_HideTitan5
	goto_if_unset FLAG_PALDEA_TALE_TITAN4, Paldea_Oeste3_HideTitan5
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 5, Paldea_Oeste3_HideTitan5
	clearflag FLAG_TEMP_14
	return

Paldea_Oeste3_HideTitan5::
	setflag FLAG_TEMP_14
	return

Paldea_Oeste3_EventScript_TaleTitan5::
	lock
	faceplayer
	msgbox Paldea_Oeste3_EventScript_TaleTitan5_Text, MSGBOX_DEFAULT
	giveitem ITEM_MAX_REVIVE, 2
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox Paldea_Oeste3_EventScript_TaleTitan5_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_PALDEA_TALE_TITAN5
	fadescreen FADE_FROM_BLACK
	release
	end

Paldea_Oeste3_EventScript_TaleTitan5_Text::
	.string "ARVEN: Isso não é um DONPHAN! Está no\n"
	.string "LIVRO ESCARLATE da minha mãe: um\l"
	.string "POKéMON de um tempo que já passou!\p"
	.string "O TITÃ DA TERRA QUE TREME! É o último.\n"
	.string "Vamos juntos, nós todos!$"

Paldea_Oeste3_EventScript_TaleTitan5_After::
	.string "ARVEN: Ele correu! Ele CORREU e pulou em\n"
	.string "mim!\p"
	.string "...O telefone tocou. É a professora. Ela\n"
	.string "quer que a gente leve o LIVRO até a\l"
	.string "ÁREA ZERO, no fundo da CRATERA.\p"
	.string "Depois que você tiver as oito\n"
	.string "INSÍGNIAS, me encontre lá.$"

