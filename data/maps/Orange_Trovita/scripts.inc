Orange_Trovita_MapScripts::
	.byte 0

Orange_Trovita_EventScript_Sign1::
	msgbox Orange_Trovita_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Orange_Trovita_EventScript_Sign1_Text::
	.string "ILHA TROVITA\p"
	.string "Música até o sol nascer.$"

Orange_Trovita_EventScript_Sign2::
	msgbox Orange_Trovita_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Orange_Trovita_EventScript_Sign2_Text::
	.string "GINÁSIO DE TROVITA\p"
	.string "LÍDER: RUDY\p"
	.string "Luta é dança!$"

Orange_Trovita_EventScript_GateS::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_ge VAR_RESULT, 3, Orange_Trovita_EventScript_GateS_Open
	msgbox Orange_Trovita_EventScript_GateS_Text, MSGBOX_DEFAULT
	release
	end

Orange_Trovita_EventScript_GateS_Open::
	setflag FLAG_ORANGE_GATE_SUNBURST
	goto Regions_EventScript_GateOpens

Orange_Trovita_EventScript_GateS_Text::
	.string "Neblina fechada adiante.\p"
	.string "Quem tem 3 INSÍGNIAs sabe o que faz. Os\n"
	.string "outros esperam.$"

Orange_Trovita_EventScript_Npc1::
	msgbox Orange_Trovita_EventScript_Npc1_Text, MSGBOX_NPC
	end

Orange_Trovita_EventScript_Npc1_Text::
	.string "O RUDY dança com o STARMIE. É a coisa\n"
	.string "mais linda e mais estranha da ilha.$"

Orange_Trovita_EventScript_Npc2::
	msgbox Orange_Trovita_EventScript_Npc2_Text, MSGBOX_NPC
	end

Orange_Trovita_EventScript_Npc2_Text::
	.string "Aqui até os ELECTABUZZ acompanham o\n"
	.string "ritmo!$"

Orange_Trovita_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_EXEGGUTOR, CRY_MODE_NORMAL
	msgbox Orange_Trovita_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Orange_Trovita_EventScript_Pet1_Text::
	.string "Exe! Exe! (Ele rebola.)$"

