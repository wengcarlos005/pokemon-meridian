Sinnoh_Oreburgh_MapScripts::
	.byte 0

Sinnoh_Oreburgh_EventScript_Locked::
	msgbox Regions_Text_Locked, MSGBOX_SIGN
	end

Sinnoh_Oreburgh_EventScript_Sign1::
	msgbox Sinnoh_Oreburgh_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Sinnoh_Oreburgh_EventScript_Sign1_Text::
	.string "OREBURGH\p"
	.string "Cidade da energia da terra.$"

Sinnoh_Oreburgh_EventScript_Sign2::
	msgbox Sinnoh_Oreburgh_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Sinnoh_Oreburgh_EventScript_Sign2_Text::
	.string "GINÁSIO DE OREBURGH\p"
	.string "LÍDER: ROARK\p"
	.string "A rocha que não racha!$"

Sinnoh_Oreburgh_EventScript_GateE::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_ge VAR_RESULT, 2, Sinnoh_Oreburgh_EventScript_GateE_Open
	msgbox Sinnoh_Oreburgh_EventScript_GateE_Text, MSGBOX_DEFAULT
	release
	end

Sinnoh_Oreburgh_EventScript_GateE_Open::
	setflag FLAG_SINNOH_GATE_ROTA208
	goto Regions_EventScript_GateOpens

Sinnoh_Oreburgh_EventScript_GateE_Text::
	.string "Ordem da LIGA: daqui para a frente, só\n"
	.string "com 2 INSÍGNIAs.\p"
	.string "O GINÁSIO mais próximo resolve isso.$"

Sinnoh_Oreburgh_EventScript_Npc1::
	msgbox Sinnoh_Oreburgh_EventScript_Npc1_Text, MSGBOX_NPC
	end

Sinnoh_Oreburgh_EventScript_Npc1_Text::
	.string "A gente cava carvão de dia e fóssil de\n"
	.string "noite.$"

Sinnoh_Oreburgh_EventScript_Npc2::
	msgbox Sinnoh_Oreburgh_EventScript_Npc2_Text, MSGBOX_NPC
	end

Sinnoh_Oreburgh_EventScript_Npc2_Text::
	.string "O ROARK usa o capacete até para dormir.$"

Sinnoh_Oreburgh_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_MACHOP, CRY_MODE_NORMAL
	msgbox Sinnoh_Oreburgh_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Sinnoh_Oreburgh_EventScript_Pet1_Text::
	.string "Chop! (Carrega três sacos de carvão.)$"

Sinnoh_Oreburgh_EventScript_TaleMuseu::
	lock
	faceplayer
	goto_if_set FLAG_SINNOH_TALE_MUSEU, Sinnoh_Oreburgh_EventScript_TaleMuseu_Done
	msgbox Sinnoh_Oreburgh_EventScript_TaleMuseu_Text, MSGBOX_DEFAULT
	checkitem ITEM_SKULL_FOSSIL, 1
	goto_if_eq VAR_RESULT, FALSE, Sinnoh_Oreburgh_EventScript_TaleMuseu_Later
	msgbox Sinnoh_Oreburgh_EventScript_TaleMuseu_Mid, MSGBOX_DEFAULT
	givemon SPECIES_CRANIDOS, 308
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Regions_EventScript_NoRoom
	playfanfare MUS_OBTAIN_ITEM
	message Sinnoh_Oreburgh_EventScript_TaleMuseu_Got0
	waitmessage
	waitfanfare
	removeitem ITEM_SKULL_FOSSIL, 1
	setflag FLAG_SINNOH_TALE_MUSEU
Sinnoh_Oreburgh_EventScript_TaleMuseu_Done::
	msgbox Sinnoh_Oreburgh_EventScript_TaleMuseu_After, MSGBOX_DEFAULT
	release
	end

Sinnoh_Oreburgh_EventScript_TaleMuseu_Later::
	msgbox Sinnoh_Oreburgh_EventScript_TaleMuseu_LaterText, MSGBOX_DEFAULT
	release
	end

Sinnoh_Oreburgh_EventScript_TaleMuseu_Text::
	.string "Eu trabalho no MUSEU da mina. A nossa\n"
	.string "máquina devolve a vida a um FÓSSIL!\p"
	.string "Você tem um FÓSSIL CRÂNIO aí?$"

Sinnoh_Oreburgh_EventScript_TaleMuseu_Mid::
	.string "Que beleza! Segura aí... Ligando...\n"
	.string "BZZZT!$"

Sinnoh_Oreburgh_EventScript_TaleMuseu_LaterText::
	.string "Os mineiros vivem achando um. Volte com\n"
	.string "ele!$"

Sinnoh_Oreburgh_EventScript_TaleMuseu_After::
	.string "Um fóssil a menos, um amigo a mais!$"

Sinnoh_Oreburgh_EventScript_TaleMuseu_Got0::
	.string "{PLAYER} recebeu CRANIDOS!$"

