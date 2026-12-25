Sinnoh_Veilstone_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Sinnoh_Veilstone_OnTransition
	.byte 0

Sinnoh_Veilstone_OnTransition::
	call Sinnoh_Veilstone_ShowLooker
	end

Sinnoh_Veilstone_EventScript_Sign1::
	msgbox Sinnoh_Veilstone_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Sinnoh_Veilstone_EventScript_Sign1_Text::
	.string "VEILSTONE\p"
	.string "Cidade talhada na pedra.$"

Sinnoh_Veilstone_EventScript_Sign2::
	msgbox Sinnoh_Veilstone_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Sinnoh_Veilstone_EventScript_Sign2_Text::
	.string "GINÁSIO DE VEILSTONE\p"
	.string "LÍDER: MAYLENE\p"
	.string "A lutadora de pés descalços!$"

Sinnoh_Veilstone_EventScript_GateS::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_ge VAR_RESULT, 4, Sinnoh_Veilstone_EventScript_GateS_Open
	msgbox Sinnoh_Veilstone_EventScript_GateS_Text, MSGBOX_DEFAULT
	release
	end

Sinnoh_Veilstone_EventScript_GateS_Open::
	setflag FLAG_SINNOH_GATE_ROTA214
	goto Regions_EventScript_GateOpens

Sinnoh_Veilstone_EventScript_GateS_Text::
	.string "A estrada está em obras.\p"
	.string "Quem tem 4 INSÍGNIAs pode passar com\n"
	.string "capacete!$"

Sinnoh_Veilstone_EventScript_Npc1::
	msgbox Sinnoh_Veilstone_EventScript_Npc1_Text, MSGBOX_NPC
	end

Sinnoh_Veilstone_EventScript_Npc1_Text::
	.string "Aquele prédio cheio de espinhos? É a\n"
	.string "EQUIPE GALÁCTICA. Energia limpa, dizem.$"

Sinnoh_Veilstone_EventScript_Npc2::
	msgbox Sinnoh_Veilstone_EventScript_Npc2_Text, MSGBOX_NPC
	end

Sinnoh_Veilstone_EventScript_Npc2_Text::
	.string "Os homens de cabelo azul não sorriem\n"
	.string "nunca.$"

Sinnoh_Veilstone_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_LUCARIO, CRY_MODE_NORMAL
	msgbox Sinnoh_Veilstone_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Sinnoh_Veilstone_EventScript_Pet1_Text::
	.string "Grrau. (Ele sente a sua aura.)$"

Sinnoh_Veilstone_ShowLooker::
	goto_if_set FLAG_SINNOH_TALE_LOOKER, Sinnoh_Veilstone_HideLooker
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 4, Sinnoh_Veilstone_HideLooker
	clearflag FLAG_TEMP_14
	return

Sinnoh_Veilstone_HideLooker::
	setflag FLAG_TEMP_14
	return

Sinnoh_Veilstone_EventScript_TaleLooker::
	lock
	faceplayer
	msgbox Sinnoh_Veilstone_EventScript_TaleLooker_Text, MSGBOX_DEFAULT
	goto_if_defeated TRAINER_SINNOH_TALE_LOOKER, Sinnoh_Veilstone_EventScript_TaleLooker_F1
	trainerbattle_no_intro TRAINER_SINNOH_TALE_LOOKER, Sinnoh_Veilstone_EventScript_TaleLooker_F1_Lose
Sinnoh_Veilstone_EventScript_TaleLooker_F1::
	giveitem ITEM_FULL_HEAL, 5
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox Sinnoh_Veilstone_EventScript_TaleLooker_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_SINNOH_TALE_LOOKER
	fadescreen FADE_FROM_BLACK
	release
	end

Sinnoh_Veilstone_EventScript_TaleLooker_Text::
	.string "LOOKER: Psiu! Eu sou da POLÍCIA\n"
	.string "INTERNACIONAL. Nome de código: LOOKER.\p"
	.string "Dois GALÁCTICOS roubaram a POKéDEX de\n"
	.string "um pesquisador perto do depósito. Me\l"
	.string "ajude!$"

Sinnoh_Veilstone_EventScript_TaleLooker_F1_Lose::
	.string "GALÁCTICO: A gente só estava...\n"
	.string "estudando!$"

Sinnoh_Veilstone_EventScript_TaleLooker_After::
	.string "LOOKER: Excelente! Eles guardam uma\n"
	.string "BOMBA. Um deles fugiu para PASTORIA.\p"
	.string "Eu vou investigar disfarçado. De poste.$"

