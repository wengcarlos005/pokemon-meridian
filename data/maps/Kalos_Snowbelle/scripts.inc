Kalos_Snowbelle_MapScripts::
	.byte 0

Kalos_Snowbelle_EventScript_Sign1::
	msgbox Kalos_Snowbelle_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Kalos_Snowbelle_EventScript_Sign1_Text::
	.string "SNOWBELLE\p"
	.string "Congelada no tempo.$"

Kalos_Snowbelle_EventScript_Sign2::
	msgbox Kalos_Snowbelle_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Kalos_Snowbelle_EventScript_Sign2_Text::
	.string "GINÁSIO DE SNOWBELLE\p"
	.string "LÍDER: WULFRIC\p"
	.string "O homem de gelo e abraço quente!$"

Kalos_Snowbelle_EventScript_GateN::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_ge VAR_RESULT, 8, Kalos_Snowbelle_EventScript_GateN_Open
	msgbox Kalos_Snowbelle_EventScript_GateN_Text, MSGBOX_DEFAULT
	release
	end

Kalos_Snowbelle_EventScript_GateN_Open::
	setflag FLAG_KALOS_GATE_ROTA21
	goto Regions_EventScript_GateOpens

Kalos_Snowbelle_EventScript_GateN_Text::
	.string "Estou contando os treinadores que\n"
	.string "passam.\p"
	.string "Hoje só conto quem tem 8 INSÍGNIAs.$"

Kalos_Snowbelle_EventScript_Npc1::
	msgbox Kalos_Snowbelle_EventScript_Npc1_Text, MSGBOX_NPC
	end

Kalos_Snowbelle_EventScript_Npc1_Text::
	.string "Além da cidade fica a VILA POKéMON,\n"
	.string "onde vivem os que foram abandonados.$"

Kalos_Snowbelle_EventScript_Npc2::
	msgbox Kalos_Snowbelle_EventScript_Npc2_Text, MSGBOX_NPC
	end

Kalos_Snowbelle_EventScript_Npc2_Text::
	.string "O WULFRIC abraça todo mundo. Traga o\n"
	.string "casaco.$"

Kalos_Snowbelle_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_BERGMITE, CRY_MODE_NORMAL
	msgbox Kalos_Snowbelle_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Kalos_Snowbelle_EventScript_Pet1_Text::
	.string "Berg! (Escorrega de barriga.)$"

Kalos_Snowbelle_EventScript_TaleFossilVela::
	lock
	faceplayer
	goto_if_set FLAG_KALOS_TALE_FOSSILVELA, Kalos_Snowbelle_EventScript_TaleFossilVela_Done
	msgbox Kalos_Snowbelle_EventScript_TaleFossilVela_Text, MSGBOX_DEFAULT
	checkitem ITEM_SAIL_FOSSIL, 1
	goto_if_eq VAR_RESULT, FALSE, Kalos_Snowbelle_EventScript_TaleFossilVela_Later
	msgbox Kalos_Snowbelle_EventScript_TaleFossilVela_Mid, MSGBOX_DEFAULT
	givemon SPECIES_AMAURA, 560
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Regions_EventScript_NoRoom
	playfanfare MUS_OBTAIN_ITEM
	message Kalos_Snowbelle_EventScript_TaleFossilVela_Got0
	waitmessage
	waitfanfare
	removeitem ITEM_SAIL_FOSSIL, 1
	setflag FLAG_KALOS_TALE_FOSSILVELA
Kalos_Snowbelle_EventScript_TaleFossilVela_Done::
	msgbox Kalos_Snowbelle_EventScript_TaleFossilVela_After, MSGBOX_DEFAULT
	release
	end

Kalos_Snowbelle_EventScript_TaleFossilVela_Later::
	msgbox Kalos_Snowbelle_EventScript_TaleFossilVela_LaterText, MSGBOX_DEFAULT
	release
	end

Kalos_Snowbelle_EventScript_TaleFossilVela_Text::
	.string "Neste frio os fósseis dormem melhor. Eu\n"
	.string "sei acordar um. Você tem um FÓSSIL\l"
	.string "VELA?$"

Kalos_Snowbelle_EventScript_TaleFossilVela_Mid::
	.string "Que lindo... Com cuidado... BZZZT!$"

Kalos_Snowbelle_EventScript_TaleFossilVela_LaterText::
	.string "A EQUIPE FLARE roubou um da GRUTA\n"
	.string "BRILHO, perto de CYLLAGE.$"

Kalos_Snowbelle_EventScript_TaleFossilVela_After::
	.string "A aurora boreal na cabeça dele é de\n"
	.string "verdade!$"

Kalos_Snowbelle_EventScript_TaleFossilVela_Got0::
	.string "{PLAYER} recebeu AMAURA!$"

