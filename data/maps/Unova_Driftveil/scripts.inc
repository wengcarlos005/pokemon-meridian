Unova_Driftveil_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Unova_Driftveil_OnTransition
	.byte 0

Unova_Driftveil_OnTransition::
	call Unova_Driftveil_ShowFrigorifico
	end

Unova_Driftveil_EventScript_Locked::
	msgbox Regions_Text_Locked, MSGBOX_SIGN
	end

Unova_Driftveil_EventScript_Sign1::
	msgbox Unova_Driftveil_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Unova_Driftveil_EventScript_Sign1_Text::
	.string "DRIFTVEIL\p"
	.string "O porto de UNOVA.$"

Unova_Driftveil_EventScript_Sign2::
	msgbox Unova_Driftveil_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Unova_Driftveil_EventScript_Sign2_Text::
	.string "GINÁSIO DE DRIFTVEIL\p"
	.string "LÍDER: CLAY\p"
	.string "O chefe da mina!$"

Unova_Driftveil_EventScript_GateN::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_ge VAR_RESULT, 5, Unova_Driftveil_EventScript_GateN_Open
	msgbox Unova_Driftveil_EventScript_GateN_Text, MSGBOX_DEFAULT
	release
	end

Unova_Driftveil_EventScript_GateN_Open::
	setflag FLAG_UNOVA_GATE_ROTA6
	goto Regions_EventScript_GateOpens

Unova_Driftveil_EventScript_GateN_Text::
	.string "A trilha é perigosa depois daqui.\p"
	.string "Volte com 5 INSÍGNIAs e eu abro com\n"
	.string "prazer.$"

Unova_Driftveil_EventScript_Npc1::
	msgbox Unova_Driftveil_EventScript_Npc1_Text, MSGBOX_NPC
	end

Unova_Driftveil_EventScript_Npc1_Text::
	.string "O CLAY fala pouco e cava muito. Quer\n"
	.string "dizer, fala bastante também.$"

Unova_Driftveil_EventScript_Npc2::
	msgbox Unova_Driftveil_EventScript_Npc2_Text, MSGBOX_NPC
	end

Unova_Driftveil_EventScript_Npc2_Text::
	.string "No frigorífico do cais, até as lágrimas\n"
	.string "congelam.$"

Unova_Driftveil_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_DRILBUR, CRY_MODE_NORMAL
	msgbox Unova_Driftveil_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Unova_Driftveil_EventScript_Pet1_Text::
	.string "Drrrrrl!$"

Unova_Driftveil_ShowFrigorifico::
	goto_if_set FLAG_UNOVA_TALE_FRIGORIFICO, Unova_Driftveil_HideFrigorifico
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 4, Unova_Driftveil_HideFrigorifico
	clearflag FLAG_TEMP_14
	return

Unova_Driftveil_HideFrigorifico::
	setflag FLAG_TEMP_14
	return

Unova_Driftveil_EventScript_TaleFrigorifico::
	lock
	faceplayer
	msgbox Unova_Driftveil_EventScript_TaleFrigorifico_Text, MSGBOX_DEFAULT
	goto_if_defeated TRAINER_UNOVA_TALE_FRIGORIFICO, Unova_Driftveil_EventScript_TaleFrigorifico_F1
	trainerbattle_no_intro TRAINER_UNOVA_TALE_FRIGORIFICO, Unova_Driftveil_EventScript_TaleFrigorifico_F1_Lose
Unova_Driftveil_EventScript_TaleFrigorifico_F1::
	giveitem ITEM_NEVER_MELT_ICE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox Unova_Driftveil_EventScript_TaleFrigorifico_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_UNOVA_TALE_FRIGORIFICO
	fadescreen FADE_FROM_BLACK
	release
	end

Unova_Driftveil_EventScript_TaleFrigorifico_Text::
	.string "ZINZOLIN: B-brrr. O que você faz no meu\n"
	.string "f-frigorífico?\p"
	.string "A EQUIPE PLASMA se esconde aqui porque\n"
	.string "ninguém procura no gelo. S-soldados!\l"
	.string "Congelem este intruso!$"

Unova_Driftveil_EventScript_TaleFrigorifico_F1_Lose::
	.string "PLASMA: Os meus d-dentes...$"

Unova_Driftveil_EventScript_TaleFrigorifico_After::
	.string "CLAY: Hã! Então era aqui! Polícia, leva\n"
	.string "todo mundo.\p"
	.string "Você serve para alguma coisa,\n"
	.string "forasteiro. O GINÁSIO está aberto.$"

