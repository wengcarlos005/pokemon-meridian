Unova_PonteFlecha_MapScripts::
	.byte 0

Unova_PonteFlecha_EventScript_Sign1::
	msgbox Unova_PonteFlecha_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Unova_PonteFlecha_EventScript_Sign1_Text::
	.string "PONTE FLECHA DO CÉU\p"
	.string "Oeste: CASTELIA$"

Unova_PonteFlecha_EventScript_T1::
	trainerbattle_single TRAINER_UNOVA_PONTE_FLECHA_T1, Unova_PonteFlecha_EventScript_T1_Intro, Unova_PonteFlecha_EventScript_T1_Lose
	msgbox Unova_PonteFlecha_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Unova_PonteFlecha_EventScript_T1_Intro::
	.string "Dizem que uma lenda dorme nesta região.$"

Unova_PonteFlecha_EventScript_T1_Lose::
	.string "Quem dormiu no ponto fui eu.$"

Unova_PonteFlecha_EventScript_T1_After::
	.string "Se ela acordar, eu quero estar perto.$"

Unova_PonteFlecha_EventScript_T2::
	trainerbattle_single TRAINER_UNOVA_PONTE_FLECHA_T2, Unova_PonteFlecha_EventScript_T2_Intro, Unova_PonteFlecha_EventScript_T2_Lose
	msgbox Unova_PonteFlecha_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Unova_PonteFlecha_EventScript_T2_Intro::
	.string "Você tem INSÍGNIAS? Então serve!$"

Unova_PonteFlecha_EventScript_T2_Lose::
	.string "Agora eu sei como você as ganhou.$"

Unova_PonteFlecha_EventScript_T2_After::
	.string "Vou atrás das minhas também.$"

Unova_PonteFlecha_EventScript_T3::
	trainerbattle_single TRAINER_UNOVA_PONTE_FLECHA_T3, Unova_PonteFlecha_EventScript_T3_Intro, Unova_PonteFlecha_EventScript_T3_Lose
	msgbox Unova_PonteFlecha_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Unova_PonteFlecha_EventScript_T3_Intro::
	.string "Se eu ganhar, você me conta o seu\n"
	.string "segredo!$"

Unova_PonteFlecha_EventScript_T3_Lose::
	.string "Então conta mesmo assim?$"

Unova_PonteFlecha_EventScript_T3_After::
	.string "Amizade? Só isso? Uau.$"

Unova_PonteFlecha_EventScript_LegendVirizion::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 5, Unova_PonteFlecha_EventScript_LegendVirizion_Asleep
	setwildbattle SPECIES_VIRIZION, 36
	waitse
	playmoncry SPECIES_VIRIZION, CRY_MODE_ENCOUNTER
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
	setflag FLAG_UNOVA_HIDE_VIRIZION
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, EventScript_RemoveStaticMon
	release
	end

Unova_PonteFlecha_EventScript_LegendVirizion_Asleep::
	msgbox Unova_PonteFlecha_EventScript_LegendVirizion_Text, MSGBOX_DEFAULT
	release
	end

Unova_PonteFlecha_EventScript_LegendVirizion_Text::
	.string "As folhas do bosque se abrem, como\n"
	.string "cortinas, para alguém passar.\p"
	.string "Talvez ele repare em você com 5\n"
	.string "INSÍGNIAS desta região.$"

Unova_PonteFlecha_EventScript_Item1::
	finditem ITEM_SILVER_POWDER
	end

Unova_PonteFlecha_EventScript_Item2::
	finditem ITEM_SUN_STONE
	end

