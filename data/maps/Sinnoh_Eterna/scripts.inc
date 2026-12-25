Sinnoh_Eterna_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Sinnoh_Eterna_OnTransition
	.byte 0

Sinnoh_Eterna_OnTransition::
	call Sinnoh_Eterna_ShowPredioEterna
	call Sinnoh_Eterna_ShowOvoCynthia
	end

Sinnoh_Eterna_EventScript_Sign1::
	msgbox Sinnoh_Eterna_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Sinnoh_Eterna_EventScript_Sign1_Text::
	.string "ETERNA\p"
	.string "Cidade da história viva.$"

Sinnoh_Eterna_EventScript_Sign2::
	msgbox Sinnoh_Eterna_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Sinnoh_Eterna_EventScript_Sign2_Text::
	.string "GINÁSIO DE ETERNA\p"
	.string "LÍDER: GARDENIA\p"
	.string "A mestra das plantas vívidas!$"

Sinnoh_Eterna_EventScript_GateN::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_ge VAR_RESULT, 6, Sinnoh_Eterna_EventScript_GateN_Open
	msgbox Sinnoh_Eterna_EventScript_GateN_Text, MSGBOX_DEFAULT
	release
	end

Sinnoh_Eterna_EventScript_GateN_Open::
	setflag FLAG_SINNOH_GATE_ROTA216
	goto Regions_EventScript_GateOpens

Sinnoh_Eterna_EventScript_GateN_Text::
	.string "Caiu uma pedra enorme no caminho.\p"
	.string "Estamos tirando! Com 6 INSÍGNIAs você\n"
	.string "ajuda a gente.$"

Sinnoh_Eterna_EventScript_Npc1::
	msgbox Sinnoh_Eterna_EventScript_Npc1_Text, MSGBOX_NPC
	end

Sinnoh_Eterna_EventScript_Npc1_Text::
	.string "A estátua do parque é de um deus. Ou de\n"
	.string "dois. Ninguém concorda.$"

Sinnoh_Eterna_EventScript_Npc2::
	msgbox Sinnoh_Eterna_EventScript_Npc2_Text, MSGBOX_NPC
	end

Sinnoh_Eterna_EventScript_Npc2_Text::
	.string "A GARDENIA tem medo da mansão do\n"
	.string "bosque. Eu também!$"

Sinnoh_Eterna_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_ROSERADE, CRY_MODE_NORMAL
	msgbox Sinnoh_Eterna_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Sinnoh_Eterna_EventScript_Pet1_Text::
	.string "Rose! (Ela oferece um buquê.)$"

Sinnoh_Eterna_ShowPredioEterna::
	goto_if_set FLAG_SINNOH_TALE_PREDIOETERNA, Sinnoh_Eterna_HidePredioEterna
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 2, Sinnoh_Eterna_HidePredioEterna
	clearflag FLAG_TEMP_14
	return

Sinnoh_Eterna_HidePredioEterna::
	setflag FLAG_TEMP_14
	return

Sinnoh_Eterna_EventScript_TalePredioEterna::
	lock
	faceplayer
	msgbox Sinnoh_Eterna_EventScript_TalePredioEterna_Text, MSGBOX_DEFAULT
	goto_if_defeated TRAINER_SINNOH_TALE_PREDIO_ETERNA, Sinnoh_Eterna_EventScript_TalePredioEterna_F1
	trainerbattle_no_intro TRAINER_SINNOH_TALE_PREDIO_ETERNA, Sinnoh_Eterna_EventScript_TalePredioEterna_F1_Lose
Sinnoh_Eterna_EventScript_TalePredioEterna_F1::
	giveitem ITEM_NUGGET
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox Sinnoh_Eterna_EventScript_TalePredioEterna_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_SINNOH_TALE_PREDIOETERNA
	fadescreen FADE_FROM_BLACK
	release
	end

Sinnoh_Eterna_EventScript_TalePredioEterna_Text::
	.string "JUPITER: Aquele prédio espelhado é\n"
	.string "nosso. E as bicicletas e os POKéMON que\l"
	.string "estão nele também.\p"
	.string "Estudamos a estátua da cidade: o deus\n"
	.string "do TEMPO e o do ESPAÇO.\p"
	.string "Você quer os POKéMON de volta? Então\n"
	.string "venha buscar!$"

Sinnoh_Eterna_EventScript_TalePredioEterna_F1_Lose::
	.string "JUPITER: Ah! Você tem força. Por\n"
	.string "enquanto.$"

Sinnoh_Eterna_EventScript_TalePredioEterna_After::
	.string "JUPITER: O chefe se interessa por\n"
	.string "mitos. Eu me interesso por quem me\l"
	.string "vence.\p"
	.string "Nós nos vemos de novo.$"

Sinnoh_Eterna_ShowOvoCynthia::
	goto_if_set FLAG_SINNOH_TALE_OVOCYNTHIA, Sinnoh_Eterna_HideOvoCynthia
	goto_if_unset FLAG_SINNOH_TALE_PREDIOETERNA, Sinnoh_Eterna_HideOvoCynthia
	clearflag FLAG_TEMP_15
	return

Sinnoh_Eterna_HideOvoCynthia::
	setflag FLAG_TEMP_15
	return

Sinnoh_Eterna_EventScript_TaleOvoCynthia::
	lock
	faceplayer
	msgbox Sinnoh_Eterna_EventScript_TaleOvoCynthia_Text, MSGBOX_DEFAULT
	givemon SPECIES_TOGEPI, 314
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Regions_EventScript_NoRoom
	playfanfare MUS_OBTAIN_ITEM
	message Sinnoh_Eterna_EventScript_TaleOvoCynthia_Got0
	waitmessage
	waitfanfare
	msgbox Sinnoh_Eterna_EventScript_TaleOvoCynthia_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_SINNOH_TALE_OVOCYNTHIA
	fadescreen FADE_FROM_BLACK
	release
	end

Sinnoh_Eterna_EventScript_TaleOvoCynthia_Text::
	.string "CYNTHIA: Foi você que tirou a EQUIPE\n"
	.string "GALÁCTICA daquele prédio?\p"
	.string "Eu sou a CYNTHIA. Estudo os mitos de\n"
	.string "SINNOH.\p"
	.string "Este OVO chocou nas minhas mãos hoje.\n"
	.string "Ele precisa de alguém que caminhe. Leve\l"
	.string "com você!$"

Sinnoh_Eterna_EventScript_TaleOvoCynthia_After::
	.string "CYNTHIA: Quando dois corações se\n"
	.string "encontram, nasce uma história. Até a\l"
	.string "próxima!$"

Sinnoh_Eterna_EventScript_TaleOvoCynthia_Got0::
	.string "{PLAYER} recebeu TOGEPI!$"

