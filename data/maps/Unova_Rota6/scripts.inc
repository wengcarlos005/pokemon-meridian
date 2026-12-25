Unova_Rota6_MapScripts::
	.byte 0

Unova_Rota6_EventScript_Sign1::
	msgbox Unova_Rota6_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Unova_Rota6_EventScript_Sign1_Text::
	.string "ROTA 6\p"
	.string "Gruta elétrica à frente. Norte:\n"
	.string "MISTRALTON$"

Unova_Rota6_EventScript_Rival::
	lock
	faceplayer
	msgbox Unova_Rota6_EventScript_Rival_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_UNOVA_RIVAL_2, Unova_Rota6_EventScript_Rival_Lose
	msgbox Unova_Rota6_EventScript_Rival_After, MSGBOX_DEFAULT
	giveitem ITEM_MEDICHAMITE
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_UNOVA_RIVAL_2
	fadescreen FADE_FROM_BLACK
	release
	end

Unova_Rota6_EventScript_Rival_Intro::
	.string "N: Esta gruta é linda. Pura eletricidade,\n"
	.string "sem mentira.\p"
	.string "GHETSIS diz que eu devo libertar todos\n"
	.string "eles. Me convença do contrário.$"

Unova_Rota6_EventScript_Rival_Lose::
	.string "N: Os meus amigos também sorriem para\n"
	.string "você...$"

Unova_Rota6_EventScript_Rival_After::
	.string "N: Se dois ideais se chocam, nasce um\n"
	.string "mundo novo. Até breve.$"

Unova_Rota6_EventScript_T1::
	trainerbattle_single TRAINER_UNOVA_ROTA6_T1, Unova_Rota6_EventScript_T1_Intro, Unova_Rota6_EventScript_T1_Lose
	msgbox Unova_Rota6_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Unova_Rota6_EventScript_T1_Intro::
	.string "O meu time comeu bem hoje. Azar o seu!$"

Unova_Rota6_EventScript_T1_Lose::
	.string "Comeram demais, eu acho.$"

Unova_Rota6_EventScript_T1_After::
	.string "Barriga cheia não ganha batalha,\n"
	.string "aprendi.$"

Unova_Rota6_EventScript_T2::
	trainerbattle_single TRAINER_UNOVA_ROTA6_T2, Unova_Rota6_EventScript_T2_Intro, Unova_Rota6_EventScript_T2_Lose
	msgbox Unova_Rota6_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Unova_Rota6_EventScript_T2_Intro::
	.string "O vento virou. Sinal de batalha!$"

Unova_Rota6_EventScript_T2_Lose::
	.string "Virou para o seu lado.$"

Unova_Rota6_EventScript_T2_After::
	.string "Quando ele vira de novo, me avisa.$"

Unova_Rota6_EventScript_T3::
	trainerbattle_single TRAINER_UNOVA_ROTA6_T3, Unova_Rota6_EventScript_T3_Intro, Unova_Rota6_EventScript_T3_Lose
	msgbox Unova_Rota6_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Unova_Rota6_EventScript_T3_Intro::
	.string "Eu nunca vi essa tática nos livros.$"

Unova_Rota6_EventScript_T3_Lose::
	.string "Vou ter que comprar outro livro.$"

Unova_Rota6_EventScript_T3_After::
	.string "Capítulo um: não subestime viajantes.$"

Unova_Rota6_EventScript_LegendCobalion::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 6, Unova_Rota6_EventScript_LegendCobalion_Asleep
	setwildbattle SPECIES_COBALION, 42
	waitse
	playmoncry SPECIES_COBALION, CRY_MODE_ENCOUNTER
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
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, Unova_Rota6_EventScript_LegendCobalion_Fainted
	setflag FLAG_UNOVA_HIDE_COBALION
	release
	end

Unova_Rota6_EventScript_LegendCobalion_Fainted::
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	clearflag FLAG_UNOVA_HIDE_COBALION
	fadescreen FADE_FROM_BLACK
	msgbox Regions_Text_LegendFled, MSGBOX_DEFAULT
	release
	end

Unova_Rota6_EventScript_LegendCobalion_Asleep::
	msgbox Unova_Rota6_EventScript_LegendCobalion_Text, MSGBOX_DEFAULT
	release
	end

Unova_Rota6_EventScript_LegendCobalion_Text::
	.string "Cascos de aço ecoam na gruta. Um olhar\n"
	.string "mede a sua justiça.\p"
	.string "Talvez ele repare em você com 6\n"
	.string "INSÍGNIAS desta região.$"

Unova_Rota6_EventScript_Item1::
	finditem ITEM_THUNDER_STONE
	end

Unova_Rota6_EventScript_Item2::
	finditem ITEM_MAGNET
	end

