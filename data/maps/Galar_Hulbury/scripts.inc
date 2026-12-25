Galar_Hulbury_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Galar_Hulbury_OnTransition
	.byte 0

Galar_Hulbury_OnTransition::
	call Galar_Hulbury_ShowMustard
	end

Galar_Hulbury_EventScript_Sign1::
	msgbox Galar_Hulbury_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Galar_Hulbury_EventScript_Sign1_Text::
	.string "HULBURY\p"
	.string "Mercado de peixe e brisa boa.$"

Galar_Hulbury_EventScript_Sign2::
	msgbox Galar_Hulbury_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Galar_Hulbury_EventScript_Sign2_Text::
	.string "GINÁSIO DE HULBURY\p"
	.string "LÍDER: NESSA\p"
	.string "A onda que desfila!$"

Galar_Hulbury_EventScript_Npc1::
	msgbox Galar_Hulbury_EventScript_Npc1_Text, MSGBOX_NPC
	end

Galar_Hulbury_EventScript_Npc1_Text::
	.string "A NESSA é modelo e LÍDER. Eu sou só\n"
	.string "bonito.$"

Galar_Hulbury_EventScript_Npc2::
	msgbox Galar_Hulbury_EventScript_Npc2_Text, MSGBOX_NPC
	end

Galar_Hulbury_EventScript_Npc2_Text::
	.string "O presidente ROSE janta aqui. Ele nunca\n"
	.string "olha o cardápio, só o relógio.$"

Galar_Hulbury_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_ARROKUDA, CRY_MODE_NORMAL
	msgbox Galar_Hulbury_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Galar_Hulbury_EventScript_Pet1_Text::
	.string "Ró! (Passou como uma flecha.)$"

Galar_Hulbury_ShowMustard::
	goto_if_set FLAG_GALAR_TALE_MUSTARD, Galar_Hulbury_HideMustard
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 5, Galar_Hulbury_HideMustard
	clearflag FLAG_TEMP_14
	return

Galar_Hulbury_HideMustard::
	setflag FLAG_TEMP_14
	return

Galar_Hulbury_EventScript_TaleMustard::
	lock
	faceplayer
	msgbox Galar_Hulbury_EventScript_TaleMustard_Text, MSGBOX_DEFAULT
	goto_if_defeated TRAINER_GALAR_TALE_MUSTARD, Galar_Hulbury_EventScript_TaleMustard_F1
	trainerbattle_no_intro TRAINER_GALAR_TALE_MUSTARD, Galar_Hulbury_EventScript_TaleMustard_F1_Lose
Galar_Hulbury_EventScript_TaleMustard_F1::
	giveitem ITEM_SCROLL_OF_DARKNESS
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	giveitem ITEM_SCROLL_OF_WATERS
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	givemon SPECIES_KUBFU, 760
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Regions_EventScript_NoRoom
	playfanfare MUS_OBTAIN_ITEM
	message Galar_Hulbury_EventScript_TaleMustard_Got0
	waitmessage
	waitfanfare
	msgbox Galar_Hulbury_EventScript_TaleMustard_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_GALAR_TALE_MUSTARD
	fadescreen FADE_FROM_BLACK
	release
	end

Galar_Hulbury_EventScript_TaleMustard_Text::
	.string "MUSTARD: Olha só, freguês novo! Eu sou o\n"
	.string "MUSTARD, do DOJO da ILHA DA ARMADURA.\l"
	.string "Dezoito anos CAMPEÃO, mas isso foi\l"
	.string "ontem.\p"
	.string "O meu urso pequeno quer um mestre. Ele é\n"
	.string "teimoso e bate forte.\p"
	.string "Mostra para ele o que é uma luta?$"

Galar_Hulbury_EventScript_TaleMustard_F1_Lose::
	.string "MUSTARD: Ho, ho! Que chute!$"

Galar_Hulbury_EventScript_TaleMustard_After::
	.string "MUSTARD: Ele abaixou a cabeça! Ele\n"
	.string "nunca abaixa!\p"
	.string "Quando ele crescer, escolha UM caminho:\n"
	.string "o das TREVAS ou o das ÁGUAS. Leve os\l"
	.string "dois pergaminhos.$"

Galar_Hulbury_EventScript_TaleMustard_Got0::
	.string "{PLAYER} recebeu KUBFU!$"

