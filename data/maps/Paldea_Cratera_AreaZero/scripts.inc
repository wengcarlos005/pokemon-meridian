Paldea_Cratera_AreaZero_MapScripts::
	.byte 0

Paldea_Cratera_AreaZero_EventScript_Boss::
	lock
	faceplayer
	msgbox Paldea_Cratera_AreaZero_EventScript_Boss_Text, MSGBOX_DEFAULT
	goto_if_defeated TRAINER_PALDEA_TALE_AREA_ZERO, Paldea_Cratera_AreaZero_EventScript_Boss_F1
	trainerbattle_no_intro TRAINER_PALDEA_TALE_AREA_ZERO, Paldea_Cratera_AreaZero_EventScript_Boss_F1_Lose
Paldea_Cratera_AreaZero_EventScript_Boss_F1::
	goto_if_defeated TRAINER_PALDEA_TALE_AREA_ZERO_2, Paldea_Cratera_AreaZero_EventScript_Boss_F2
	msgbox Paldea_Cratera_AreaZero_EventScript_Boss_F2_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_PALDEA_TALE_AREA_ZERO_2, Paldea_Cratera_AreaZero_EventScript_Boss_F2_Lose
Paldea_Cratera_AreaZero_EventScript_Boss_F2::
	msgbox Paldea_Cratera_AreaZero_EventScript_Boss_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_PALDEA_TALE_AREAZERO
	fadescreen FADE_FROM_BLACK
	release
	end

Paldea_Cratera_AreaZero_EventScript_Boss_Text::
	.string "A professora sorri, mas o sorriso trava.\p"
	.string "SADA: Eu não sou a professora. Eu sou\n"
	.string "uma INTELIGÊNCIA com as memórias dela.\l"
	.string "A original se foi, protegendo um\l"
	.string "POKéMON.\p"
	.string "A MÁQUINA DO TEMPO vai soltar todos\n"
	.string "eles e acabar com PALDEA. Eu quero\l"
	.string "impedir. Mas o meu programa vai lutar\l"
	.string "contra você.\p"
	.string "Por favor... vença-me!$"

Paldea_Cratera_AreaZero_EventScript_Boss_F1_Lose::
	.string "IA: Protocolo do PARAÍSO... falhou. Que\n"
	.string "alívio.$"

Paldea_Cratera_AreaZero_EventScript_Boss_F2_Intro::
	.string "A luz muda de roxo para azul. Uma\n"
	.string "segunda voz acorda dentro da máquina!\p"
	.string "IA TURO: O futuro também se defende!$"

Paldea_Cratera_AreaZero_EventScript_Boss_F2_Lose::
	.string "IA: Fim da simulação. Obrigado.$"

Paldea_Cratera_AreaZero_EventScript_Boss_After::
	.string "IA: ARVEN. Ela tinha orgulho de você.\n"
	.string "Está em cada arquivo.\p"
	.string "Só desligo a máquina se eu for embora\n"
	.string "com ela. Eu vou ver o tempo com que\l"
	.string "sonhei. Tchau, meu menino.\p"
	.string "ARVEN: ...Vamos pelo caminho mais longo\n"
	.string "para casa, tá?$"

Paldea_Cratera_AreaZero_EventScript_LegendKoraidon::
	lock
	faceplayer
	goto_if_unset FLAG_PALDEA_TALE_AREAZERO, Paldea_Cratera_AreaZero_EventScript_LegendKoraidon_Asleep
	setwildbattle SPECIES_KORAIDON, 61
	waitse
	playmoncry SPECIES_KORAIDON, CRY_MODE_ENCOUNTER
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
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, Paldea_Cratera_AreaZero_EventScript_LegendKoraidon_Fainted
	setflag FLAG_PALDEA_HIDE_KORAIDON
	release
	end

Paldea_Cratera_AreaZero_EventScript_LegendKoraidon_Fainted::
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	clearflag FLAG_PALDEA_HIDE_KORAIDON
	fadescreen FADE_FROM_BLACK
	msgbox Regions_Text_LegendFled, MSGBOX_DEFAULT
	release
	end

Paldea_Cratera_AreaZero_EventScript_LegendKoraidon_Asleep::
	msgbox Paldea_Cratera_AreaZero_EventScript_LegendKoraidon_Text, MSGBOX_DEFAULT
	release
	end

Paldea_Cratera_AreaZero_EventScript_LegendKoraidon_Text::
	.string "Um dragão vermelho, com penas como\n"
	.string "fogueira. Ele fareja o seu sanduíche.$"

Paldea_Cratera_AreaZero_EventScript_LegendMiraidon::
	lock
	faceplayer
	goto_if_unset FLAG_PALDEA_TALE_AREAZERO, Paldea_Cratera_AreaZero_EventScript_LegendMiraidon_Asleep
	setwildbattle SPECIES_MIRAIDON, 61
	waitse
	playmoncry SPECIES_MIRAIDON, CRY_MODE_ENCOUNTER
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
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, Paldea_Cratera_AreaZero_EventScript_LegendMiraidon_Fainted
	setflag FLAG_PALDEA_HIDE_MIRAIDON
	release
	end

Paldea_Cratera_AreaZero_EventScript_LegendMiraidon_Fainted::
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	clearflag FLAG_PALDEA_HIDE_MIRAIDON
	fadescreen FADE_FROM_BLACK
	msgbox Regions_Text_LegendFled, MSGBOX_DEFAULT
	release
	end

Paldea_Cratera_AreaZero_EventScript_LegendMiraidon_Asleep::
	msgbox Paldea_Cratera_AreaZero_EventScript_LegendMiraidon_Text, MSGBOX_DEFAULT
	release
	end

Paldea_Cratera_AreaZero_EventScript_LegendMiraidon_Text::
	.string "Um dragão roxo, com motores no pescoço.\n"
	.string "Os olhos piscam: olá.$"

Paldea_Cratera_AreaZero_EventScript_P1::
	msgbox Paldea_Cratera_AreaZero_EventScript_P1_Text, MSGBOX_NPC
	end

Paldea_Cratera_AreaZero_EventScript_P1_Text::
	.string "PENNY: Eu travei as quatro trancas. Se\n"
	.string "der ruim, corre.$"

