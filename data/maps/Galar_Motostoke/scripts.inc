Galar_Motostoke_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Galar_Motostoke_OnTransition
	.byte 0

Galar_Motostoke_OnTransition::
	call Galar_Motostoke_ShowMarnie1
	end

Galar_Motostoke_EventScript_Locked::
	msgbox Regions_Text_Locked, MSGBOX_SIGN
	end

Galar_Motostoke_EventScript_Sign1::
	msgbox Galar_Motostoke_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Galar_Motostoke_EventScript_Sign1_Text::
	.string "MOTOSTOKE\p"
	.string "Vapor, tijolo e engrenagens.$"

Galar_Motostoke_EventScript_Sign2::
	msgbox Galar_Motostoke_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Galar_Motostoke_EventScript_Sign2_Text::
	.string "GINÁSIO DE MOTOSTOKE\p"
	.string "LÍDER: KABU\p"
	.string "O veterano que ainda ferve!$"

Galar_Motostoke_EventScript_GateN::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_ge VAR_RESULT, 3, Galar_Motostoke_EventScript_GateN_Open
	msgbox Galar_Motostoke_EventScript_GateN_Text, MSGBOX_DEFAULT
	release
	end

Galar_Motostoke_EventScript_GateN_Open::
	setflag FLAG_GALAR_GATE_SELVAGEM
	goto Regions_EventScript_GateOpens

Galar_Motostoke_EventScript_GateN_Text::
	.string "A estrada está em obras.\p"
	.string "Quem tem 3 INSÍGNIAs pode passar com\n"
	.string "capacete!$"

Galar_Motostoke_EventScript_Npc1::
	msgbox Galar_Motostoke_EventScript_Npc1_Text, MSGBOX_NPC
	end

Galar_Motostoke_EventScript_Npc1_Text::
	.string "As engrenagens movem os elevadores. Os\n"
	.string "elevadores movem a gente. Quem move as\l"
	.string "engrenagens?$"

Galar_Motostoke_EventScript_Npc2::
	msgbox Galar_Motostoke_EventScript_Npc2_Text, MSGBOX_NPC
	end

Galar_Motostoke_EventScript_Npc2_Text::
	.string "O KABU treina de toalha no pescoço às\n"
	.string "cinco da manhã.$"

Galar_Motostoke_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_ROLYCOLY, CRY_MODE_NORMAL
	msgbox Galar_Motostoke_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Galar_Motostoke_EventScript_Pet1_Text::
	.string "Rolrol! (Soltou uma fumacinha.)$"

Galar_Motostoke_ShowMarnie1::
	goto_if_set FLAG_GALAR_TALE_MARNIE1, Galar_Motostoke_HideMarnie1
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 2, Galar_Motostoke_HideMarnie1
	clearflag FLAG_TEMP_14
	return

Galar_Motostoke_HideMarnie1::
	setflag FLAG_TEMP_14
	return

Galar_Motostoke_EventScript_TaleMarnie1::
	lock
	faceplayer
	msgbox Galar_Motostoke_EventScript_TaleMarnie1_Text, MSGBOX_DEFAULT
	goto_if_defeated TRAINER_GALAR_TALE_MARNIE1, Galar_Motostoke_EventScript_TaleMarnie1_F1
	trainerbattle_no_intro TRAINER_GALAR_TALE_MARNIE1, Galar_Motostoke_EventScript_TaleMarnie1_F1_Lose
Galar_Motostoke_EventScript_TaleMarnie1_F1::
	giveitem ITEM_BURN_HEAL, 3
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox Galar_Motostoke_EventScript_TaleMarnie1_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_GALAR_TALE_MARNIE1
	fadescreen FADE_FROM_BLACK
	release
	end

Galar_Motostoke_EventScript_TaleMarnie1_Text::
	.string "MARNIE: ...Oi. Eu sou a MARNIE. Aqueles\n"
	.string "de rosto pintado são a EQUIPE YELL.\l"
	.string "Eles torcem por mim. Demais.\p"
	.string "Desculpa se eles taparam a sua porta.\n"
	.string "Eu queria mesmo era ver você lutar.$"

Galar_Motostoke_EventScript_TaleMarnie1_F1_Lose::
	.string "MARNIE: Hm. Tá anotado.$"

Galar_Motostoke_EventScript_TaleMarnie1_After::
	.string "MARNIE: Você é bom. O MORPEKO gostou.\p"
	.string "Eu vou ser CAMPEÃ e trazer gente de\n"
	.string "volta para a minha cidade. Não pega leve\l"
	.string "comigo.$"

