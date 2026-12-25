Unova_PonteFlecha_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Unova_PonteFlecha_OnTransition
	.byte 0

Unova_PonteFlecha_OnTransition::
	call Unova_PonteFlecha_ShowCaveiraDragao
	end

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
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, Unova_PonteFlecha_EventScript_LegendVirizion_Fainted
	setflag FLAG_UNOVA_HIDE_VIRIZION
	release
	end

Unova_PonteFlecha_EventScript_LegendVirizion_Fainted::
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	clearflag FLAG_UNOVA_HIDE_VIRIZION
	fadescreen FADE_FROM_BLACK
	msgbox Regions_Text_LegendFled, MSGBOX_DEFAULT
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

Unova_PonteFlecha_ShowCaveiraDragao::
	goto_if_set FLAG_UNOVA_TALE_CAVEIRADRAGAO, Unova_PonteFlecha_HideCaveiraDragao
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 2, Unova_PonteFlecha_HideCaveiraDragao
	clearflag FLAG_TEMP_14
	return

Unova_PonteFlecha_HideCaveiraDragao::
	setflag FLAG_TEMP_14
	return

Unova_PonteFlecha_EventScript_TaleCaveiraDragao::
	lock
	faceplayer
	msgbox Unova_PonteFlecha_EventScript_TaleCaveiraDragao_Text, MSGBOX_DEFAULT
	goto_if_defeated TRAINER_UNOVA_TALE_CAVEIRA_DRAGAO, Unova_PonteFlecha_EventScript_TaleCaveiraDragao_F1
	trainerbattle_no_intro TRAINER_UNOVA_TALE_CAVEIRA_DRAGAO, Unova_PonteFlecha_EventScript_TaleCaveiraDragao_F1_Lose
Unova_PonteFlecha_EventScript_TaleCaveiraDragao_F1::
	giveitem ITEM_UPGRADE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox Unova_PonteFlecha_EventScript_TaleCaveiraDragao_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_UNOVA_TALE_CAVEIRADRAGAO
	fadescreen FADE_FROM_BLACK
	release
	end

Unova_PonteFlecha_EventScript_TaleCaveiraDragao_Text::
	.string "PLASMA: Corre! A LENORA vem aí!\p"
	.string "Esta CAVEIRA DE DRAGÃO do museu é do\n"
	.string "nosso REI agora. Ele vai despertar o\l"
	.string "dragão da lenda!$"

Unova_PonteFlecha_EventScript_TaleCaveiraDragao_F1_Lose::
	.string "PLASMA: O rei vai entender. Ele entende\n"
	.string "todo mundo.$"

Unova_PonteFlecha_EventScript_TaleCaveiraDragao_After::
	.string "PLASMA: Toma! Toma a caveira! Não era\n"
	.string "nem a certa!\p"
	.string "BURGH: Belo trabalho! A LENORA mandou\n"
	.string "isto para você. Eu espero você em\l"
	.string "CASTELIA.$"

Unova_PonteFlecha_EventScript_TaleLabP2::
	lock
	goto_if_unset FLAG_SYS_GAME_CLEAR, Unova_PonteFlecha_EventScript_TaleLabP2_Asleep
	goto_if_unset FLAG_UNOVA_RIFT_GENESECT, Unova_PonteFlecha_EventScript_TaleLabP2_0
	msgbox Unova_PonteFlecha_EventScript_TaleLabP2_Empty, MSGBOX_DEFAULT
	release
	end

Unova_PonteFlecha_EventScript_TaleLabP2_Asleep::
	msgbox Unova_PonteFlecha_EventScript_TaleLabP2_Hint, MSGBOX_DEFAULT
	release
	end

Unova_PonteFlecha_EventScript_TaleLabP2_0::
	bufferspeciesname STR_VAR_1, SPECIES_GENESECT
	msgbox Unova_PonteFlecha_EventScript_TaleLabP2_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
	closemessage
	setwildbattle SPECIES_GENESECT, 62
	playmoncry SPECIES_GENESECT, CRY_MODE_ENCOUNTER
	waitmoncry
	playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
	special BattleSetup_StartLegendaryBattle
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Regions_EventScript_RiftCloses
	setflag FLAG_UNOVA_RIFT_GENESECT
	setflag FLAG_UNOVA_TALE_LABP2
	release
	end

Unova_PonteFlecha_EventScript_TaleLabP2_Text::
	.string "Uma cápsula roxa zumbe no mato.\n"
	.string "LABORATÓRIO P2, diz a etiqueta.\p"
	.string "O {STR_VAR_1} acordou! Quer enfrentar?$"

Unova_PonteFlecha_EventScript_TaleLabP2_Hint::
	.string "Uma cápsula roxa, fechada. LABORATÓRIO\n"
	.string "P2: projeto cancelado pelo senhor N.$"

Unova_PonteFlecha_EventScript_TaleLabP2_Empty::
	.string "A cápsula está vazia.$"

