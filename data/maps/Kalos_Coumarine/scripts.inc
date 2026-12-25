Kalos_Coumarine_MapScripts::
	.byte 0

Kalos_Coumarine_EventScript_Locked::
	msgbox Regions_Text_Locked, MSGBOX_SIGN
	end

Kalos_Coumarine_EventScript_Sign1::
	msgbox Kalos_Coumarine_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Kalos_Coumarine_EventScript_Sign1_Text::
	.string "COUMARINE\p"
	.string "Porto embaixo, jardim em cima.$"

Kalos_Coumarine_EventScript_Sign2::
	msgbox Kalos_Coumarine_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Kalos_Coumarine_EventScript_Sign2_Text::
	.string "GINÁSIO DE COUMARINE\p"
	.string "LÍDER: RAMOS\p"
	.string "O jardineiro de folhas afiadas!$"

Kalos_Coumarine_EventScript_GateE::
	msgbox Kalos_Coumarine_EventScript_GateE_Text, MSGBOX_NPC
	end

Kalos_Coumarine_EventScript_GateE_Text::
	.string "Estou contando os treinadores que\n"
	.string "passam.\p"
	.string "Hoje só conto quem tem 4 INSÍGNIAs.$"

Kalos_Coumarine_EventScript_Npc1::
	msgbox Kalos_Coumarine_EventScript_Npc1_Text, MSGBOX_NPC
	end

Kalos_Coumarine_EventScript_Npc1_Text::
	.string "O bondinho liga o porto ao morro. Eu vou\n"
	.string "a pé para economizar.$"

Kalos_Coumarine_EventScript_Npc2::
	msgbox Kalos_Coumarine_EventScript_Npc2_Text, MSGBOX_NPC
	end

Kalos_Coumarine_EventScript_Npc2_Text::
	.string "O RAMOS conhece cada folha pelo nome.$"

Kalos_Coumarine_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_GOGOAT, CRY_MODE_NORMAL
	msgbox Kalos_Coumarine_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Kalos_Coumarine_EventScript_Pet1_Text::
	.string "Meeeh! (Leva você até a esquina.)$"

