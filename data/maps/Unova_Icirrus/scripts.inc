Unova_Icirrus_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Unova_Icirrus_OnTransition
	.byte 0

Unova_Icirrus_OnTransition::
	call Unova_Icirrus_ShowTorreDragao
	end

Unova_Icirrus_EventScript_Locked::
	msgbox Regions_Text_Locked, MSGBOX_SIGN
	end

Unova_Icirrus_EventScript_Sign1::
	msgbox Unova_Icirrus_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Unova_Icirrus_EventScript_Sign1_Text::
	.string "ICIRRUS\p"
	.string "Inverno longo, amigos de sobra.$"

Unova_Icirrus_EventScript_Sign2::
	msgbox Unova_Icirrus_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Unova_Icirrus_EventScript_Sign2_Text::
	.string "GINÁSIO DE ICIRRUS\p"
	.string "LÍDER: BRYCEN\p"
	.string "O ator que virou gelo!$"

Unova_Icirrus_EventScript_GateE::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_ge VAR_RESULT, 7, Unova_Icirrus_EventScript_GateE_Open
	msgbox Unova_Icirrus_EventScript_GateE_Text, MSGBOX_DEFAULT
	release
	end

Unova_Icirrus_EventScript_GateE_Open::
	setflag FLAG_UNOVA_GATE_ROTA8
	goto Regions_EventScript_GateOpens

Unova_Icirrus_EventScript_GateE_Text::
	.string "POKéMON bravos lá na frente!\p"
	.string "Só deixo passar quem tem 7 INSÍGNIAs\n"
	.string "desta região.$"

Unova_Icirrus_EventScript_Npc1::
	msgbox Unova_Icirrus_EventScript_Npc1_Text, MSGBOX_NPC
	end

Unova_Icirrus_EventScript_Npc1_Text::
	.string "O BRYCEN fazia filmes de luta. Agora faz\n"
	.string "lutas de filme.$"

Unova_Icirrus_EventScript_Npc2::
	msgbox Unova_Icirrus_EventScript_Npc2_Text, MSGBOX_NPC
	end

Unova_Icirrus_EventScript_Npc2_Text::
	.string "A TORRE DO DRAGÃO já foi mais alta. O\n"
	.string "raio foi mais forte.$"

Unova_Icirrus_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_VANILLITE, CRY_MODE_NORMAL
	msgbox Unova_Icirrus_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Unova_Icirrus_EventScript_Pet1_Text::
	.string "Nini! (Não lamba.)$"

Unova_Icirrus_ShowTorreDragao::
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 7, Unova_Icirrus_HideTorreDragao
	clearflag FLAG_TEMP_14
	return

Unova_Icirrus_HideTorreDragao::
	setflag FLAG_TEMP_14
	return

Unova_Icirrus_EventScript_TaleTorreDragao::
	lock
	faceplayer
	goto_if_set FLAG_UNOVA_TALE_TORREDRAGAO, Unova_Icirrus_EventScript_TaleTorreDragao_Done
	msgbox Unova_Icirrus_EventScript_TaleTorreDragao_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
	goto Unova_Icirrus_EventScript_TaleTorreDragao_Go
Unova_Icirrus_EventScript_TaleTorreDragao_Done::
	msgbox Unova_Icirrus_EventScript_TaleTorreDragao_Again, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
Unova_Icirrus_EventScript_TaleTorreDragao_Go::
	closemessage
	setdynamicwarp MAP_UNOVA_ICIRRUS, 24, 23
	warp MAP_UNOVA_ICIRRUS_TORRE_DRAGAO, 6, 20
	waitstate
	release
	end

Unova_Icirrus_EventScript_TaleTorreDragao_Text::
	.string "CHEREN: A EQUIPE PLASMA invadiu a\n"
	.string "TORRE DO DRAGÃO! O BRYCEN já entrou.\p"
	.string "O N quer despertar o dragão branco... ou\n"
	.string "o negro. Ninguém sabe qual!\p"
	.string "Vamos subir?$"

Unova_Icirrus_EventScript_TaleTorreDragao_Again::
	.string "CHEREN: A torre ainda está de pé. Quer\n"
	.string "subir de novo?$"

