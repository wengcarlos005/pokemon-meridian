Orange_Mandarin_MapScripts::
	.byte 0

Orange_Mandarin_EventScript_Sign1::
	msgbox Orange_Mandarin_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Orange_Mandarin_EventScript_Sign1_Text::
	.string "ILHA MANDARIM\p"
	.string "Oeste: NAVEL - Leste: TROVITA$"

Orange_Mandarin_EventScript_T1::
	trainerbattle_single TRAINER_ORANGE_MANDARIN_T1, Orange_Mandarin_EventScript_T1_Intro, Orange_Mandarin_EventScript_T1_Lose
	msgbox Orange_Mandarin_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Orange_Mandarin_EventScript_T1_Intro::
	.string "Os meus tênis novos correm sozinhos!$"

Orange_Mandarin_EventScript_T1_Lose::
	.string "Só não correm da derrota...$"

Orange_Mandarin_EventScript_T1_After::
	.string "Tênis novos, bolhas novas.$"

Orange_Mandarin_EventScript_T2::
	trainerbattle_single TRAINER_ORANGE_MANDARIN_T2, Orange_Mandarin_EventScript_T2_Intro, Orange_Mandarin_EventScript_T2_Lose
	msgbox Orange_Mandarin_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Orange_Mandarin_EventScript_T2_Intro::
	.string "Os meus pais não sabem que eu estou\n"
	.string "aqui.$"

Orange_Mandarin_EventScript_T2_Lose::
	.string "Eles vão saber agora...$"

Orange_Mandarin_EventScript_T2_After::
	.string "Não conta para eles, por favor!$"

Orange_Mandarin_EventScript_T3::
	trainerbattle_single TRAINER_ORANGE_MANDARIN_T3, Orange_Mandarin_EventScript_T3_Intro, Orange_Mandarin_EventScript_T3_Lose
	msgbox Orange_Mandarin_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Orange_Mandarin_EventScript_T3_Intro::
	.string "Faz dias que eu não vejo ninguém.$"

Orange_Mandarin_EventScript_T3_Lose::
	.string "Que bom ver alguém. Mesmo assim.$"

Orange_Mandarin_EventScript_T3_After::
	.string "Fica mais um pouquinho?$"

Orange_Mandarin_EventScript_T4::
	trainerbattle_single TRAINER_ORANGE_MANDARIN_T4, Orange_Mandarin_EventScript_T4_Intro, Orange_Mandarin_EventScript_T4_Lose
	msgbox Orange_Mandarin_EventScript_T4_After, MSGBOX_AUTOCLOSE
	end

Orange_Mandarin_EventScript_T4_Intro::
	.string "Eu só batalho em dia bonito. Hoje está\n"
	.string "lindo!$"

Orange_Mandarin_EventScript_T4_Lose::
	.string "Ficou nublado de repente.$"

Orange_Mandarin_EventScript_T4_After::
	.string "Amanhã faz sol outra vez.$"

Orange_Mandarin_EventScript_LegendArticuno::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 4, Orange_Mandarin_EventScript_LegendArticuno_Asleep
	setwildbattle SPECIES_ARTICUNO, 52
	waitse
	playmoncry SPECIES_ARTICUNO, CRY_MODE_ENCOUNTER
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
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, Orange_Mandarin_EventScript_LegendArticuno_Fainted
	setflag FLAG_ORANGE_HIDE_ARTICUNO
	release
	end

Orange_Mandarin_EventScript_LegendArticuno_Fainted::
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	clearflag FLAG_ORANGE_HIDE_ARTICUNO
	fadescreen FADE_FROM_BLACK
	msgbox Regions_Text_LegendFled, MSGBOX_DEFAULT
	release
	end

Orange_Mandarin_EventScript_LegendArticuno_Asleep::
	msgbox Orange_Mandarin_EventScript_LegendArticuno_Text, MSGBOX_DEFAULT
	release
	end

Orange_Mandarin_EventScript_LegendArticuno_Text::
	.string "Uma pena azul cai devagar. O ar fica\n"
	.string "gelado por um instante.\p"
	.string "Talvez ele repare em você com 4\n"
	.string "INSÍGNIAS desta região.$"

Orange_Mandarin_EventScript_Item1::
	finditem ITEM_STAR_PIECE
	end

Orange_Mandarin_EventScript_Item2::
	finditem ITEM_RARE_CANDY
	end

