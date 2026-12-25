Galar_Hulbury_MapScripts::
	.byte 0

Galar_Hulbury_EventScript_Sign1::
	msgbox Galar_Hulbury_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Galar_Hulbury_EventScript_Sign1_Text::
	.string "HULBURY\p"
	.string "Mercado de peixe e brisa boa.$"

Galar_Hulbury_EventScript_Sign2::
	msgbox Galar_Hulbury_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Galar_Hulbury_EventScript_Sign2_Text::
	.string "GINÁSIO DE HULBURY\p"
	.string "LÍDER: NESSA\p"
	.string "A onda que desfila!$"

Galar_Hulbury_EventScript_Npc1::
	msgbox Galar_Hulbury_EventScript_Npc1_Text, MSGBOX_NPC
	end

Galar_Hulbury_EventScript_Npc1_Text::
	.string "A NESSA é modelo e LÍDER. Eu sou só\n"
	.string "bonito.$"

Galar_Hulbury_EventScript_Npc2::
	msgbox Galar_Hulbury_EventScript_Npc2_Text, MSGBOX_NPC
	end

Galar_Hulbury_EventScript_Npc2_Text::
	.string "O presidente ROSE janta aqui. Ele nunca\n"
	.string "olha o cardápio, só o relógio.$"

Galar_Hulbury_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_ARROKUDA, CRY_MODE_NORMAL
	msgbox Galar_Hulbury_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Galar_Hulbury_EventScript_Pet1_Text::
	.string "Ró! (Passou como uma flecha.)$"

