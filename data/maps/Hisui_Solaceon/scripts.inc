Hisui_Solaceon_MapScripts::
	.byte 0

Hisui_Solaceon_EventScript_Locked::
	msgbox Regions_Text_Locked, MSGBOX_SIGN
	end

Hisui_Solaceon_EventScript_Sign1::
	msgbox Hisui_Solaceon_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Hisui_Solaceon_EventScript_Sign1_Text::
	.string "ACAMPAMENTO DO CLÃ DIAMANTE\p"
	.string "O tempo é precioso.$"

Hisui_Solaceon_EventScript_Sign2::
	msgbox Hisui_Solaceon_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Hisui_Solaceon_EventScript_Sign2_Text::
	.string "ALTAR DE LILLIGANT\p"
	.string "GUARDIÃ: AREZU\p"
	.string "Dança e tesoura!$"

Hisui_Solaceon_EventScript_GateS::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_ge VAR_RESULT, 3, Hisui_Solaceon_EventScript_GateS_Open
	msgbox Hisui_Solaceon_EventScript_GateS_Text, MSGBOX_DEFAULT
	release
	end

Hisui_Solaceon_EventScript_GateS_Open::
	setflag FLAG_HISUI_GATE_CHARCO2
	goto Regions_EventScript_GateOpens

Hisui_Solaceon_EventScript_GateS_Text::
	.string "Estou contando os treinadores que\n"
	.string "passam.\p"
	.string "Hoje só conto quem tem 3 INSÍGNIAs.$"

Hisui_Solaceon_EventScript_Npc1::
	msgbox Hisui_Solaceon_EventScript_Npc1_Text, MSGBOX_NPC
	end

Hisui_Solaceon_EventScript_Npc1_Text::
	.string "A AREZU corta o cabelo de todo mundo.\n"
	.string "Até do LILLIGANT!$"

Hisui_Solaceon_EventScript_Npc2::
	msgbox Hisui_Solaceon_EventScript_Npc2_Text, MSGBOX_NPC
	end

Hisui_Solaceon_EventScript_Npc2_Text::
	.string "O nosso chefe ADAMAN diz: cada segundo\n"
	.string "conta. Ele diz isso devagar.$"

Hisui_Solaceon_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_LEAFEON, CRY_MODE_NORMAL
	msgbox Hisui_Solaceon_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Hisui_Solaceon_EventScript_Pet1_Text::
	.string "Leaf. (Dorme na sua sombra.)$"

