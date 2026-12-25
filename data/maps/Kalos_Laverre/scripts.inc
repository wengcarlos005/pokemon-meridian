Kalos_Laverre_MapScripts::
	.byte 0

Kalos_Laverre_EventScript_Sign1::
	msgbox Kalos_Laverre_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Kalos_Laverre_EventScript_Sign1_Text::
	.string "LAVERRE\p"
	.string "Um conto de fadas em cada janela.$"

Kalos_Laverre_EventScript_Sign2::
	msgbox Kalos_Laverre_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Kalos_Laverre_EventScript_Sign2_Text::
	.string "GINÁSIO DE LAVERRE\p"
	.string "LÍDER: VALERIE\p"
	.string "A estilista feérica!$"

Kalos_Laverre_EventScript_GateS::
	msgbox Kalos_Laverre_EventScript_GateS_Text, MSGBOX_NPC
	end

Kalos_Laverre_EventScript_GateS_Text::
	.string "Estou contando os treinadores que\n"
	.string "passam.\p"
	.string "Hoje só conto quem tem 5 INSÍGNIAs.$"

Kalos_Laverre_EventScript_Npc1::
	msgbox Kalos_Laverre_EventScript_Npc1_Text, MSGBOX_NPC
	end

Kalos_Laverre_EventScript_Npc1_Text::
	.string "A árvore gigante é o GINÁSIO. Dizem que\n"
	.string "tem mil e quinhentos anos.$"

Kalos_Laverre_EventScript_Npc2::
	msgbox Kalos_Laverre_EventScript_Npc2_Text, MSGBOX_NPC
	end

Kalos_Laverre_EventScript_Npc2_Text::
	.string "No brejo, uma casa conta histórias de\n"
	.string "terror para quem paga.$"

Kalos_Laverre_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_SYLVEON, CRY_MODE_NORMAL
	msgbox Kalos_Laverre_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Kalos_Laverre_EventScript_Pet1_Text::
	.string "Syyyl! (Enrola a fita no seu pulso.)$"

