Alola_Hauoli_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Alola_Hauoli_OnTransition
	.byte 0

Alola_Hauoli_OnTransition::
	call Alola_Hauoli_ShowHala
	end

Alola_Hauoli_EventScript_Sign1::
	msgbox Alola_Hauoli_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Alola_Hauoli_EventScript_Sign1_Text::
	.string "HAU OLI\p"
	.string "Praia, compras e MALASADAS.$"

Alola_Hauoli_EventScript_Sign2::
	msgbox Alola_Hauoli_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Alola_Hauoli_EventScript_Sign2_Text::
	.string "PROVA DE MELEMELE\p"
	.string "CAPITÃO: ILIMA\p"
	.string "Pureza e elegância!$"

Alola_Hauoli_EventScript_GateE::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_ge VAR_RESULT, 1, Alola_Hauoli_EventScript_GateE_Open
	msgbox Alola_Hauoli_EventScript_GateE_Text, MSGBOX_DEFAULT
	release
	end

Alola_Hauoli_EventScript_GateE_Open::
	setflag FLAG_ALOLA_GATE_ROTA2
	goto Regions_EventScript_GateOpens

Alola_Hauoli_EventScript_GateE_Text::
	.string "Neblina fechada adiante.\p"
	.string "Quem tem 1 INSÍGNIA sabe o que faz. Os\n"
	.string "outros esperam.$"

Alola_Hauoli_EventScript_Npc1::
	msgbox Alola_Hauoli_EventScript_Npc1_Text, MSGBOX_NPC
	end

Alola_Hauoli_EventScript_Npc1_Text::
	.string "O mar daqui é morno até de noite.$"

Alola_Hauoli_EventScript_Npc2::
	msgbox Alola_Hauoli_EventScript_Npc2_Text, MSGBOX_NPC
	end

Alola_Hauoli_EventScript_Npc2_Text::
	.string "O EXEGGUTOR não cabe na foto! Nunca\n"
	.string "cabe!$"

Alola_Hauoli_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_PIKACHU, CRY_MODE_NORMAL
	msgbox Alola_Hauoli_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Alola_Hauoli_EventScript_Pet1_Text::
	.string "Pika! (Usa um colar de flores.)$"

Alola_Hauoli_ShowHala::
	goto_if_set FLAG_ALOLA_TALE_HALA, Alola_Hauoli_HideHala
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 1, Alola_Hauoli_HideHala
	clearflag FLAG_TEMP_14
	return

Alola_Hauoli_HideHala::
	setflag FLAG_TEMP_14
	return

Alola_Hauoli_EventScript_TaleHala::
	lock
	faceplayer
	msgbox Alola_Hauoli_EventScript_TaleHala_Text, MSGBOX_DEFAULT
	goto_if_defeated TRAINER_ALOLA_TALE_HALA, Alola_Hauoli_EventScript_TaleHala_F1
	trainerbattle_no_intro TRAINER_ALOLA_TALE_HALA, Alola_Hauoli_EventScript_TaleHala_F1_Lose
Alola_Hauoli_EventScript_TaleHala_F1::
	giveitem ITEM_FIGHTINIUM_Z
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox Alola_Hauoli_EventScript_TaleHala_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_ALOLA_TALE_HALA
	fadescreen FADE_FROM_BLACK
	release
	end

Alola_Hauoli_EventScript_TaleHala_Text::
	.string "HALA: ALOLA! Eu sou o HALA, KAHUNA de\n"
	.string "MELEMELE e avô do HAU.\p"
	.string "Você passou na prova do ILIMA. Falta a\n"
	.string "GRANDE PROVA da ilha!\p"
	.string "TAPU KOKO está olhando. Mostre a sua\n"
	.string "força inteira!$"

Alola_Hauoli_EventScript_TaleHala_F1_Lose::
	.string "HALA: Que espírito! Que espírito!$"

Alola_Hauoli_EventScript_TaleHala_After::
	.string "HALA: Hahaha! TAPU KOKO bateu o sino!\n"
	.string "Este cristal é seu.\p"
	.string "A próxima ilha é AKALA. Leve o meu neto\n"
	.string "junto, se conseguir alcançá-lo!$"

