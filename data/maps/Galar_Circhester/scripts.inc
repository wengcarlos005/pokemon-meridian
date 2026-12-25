Galar_Circhester_MapScripts::
	.byte 0

Galar_Circhester_EventScript_Sign1::
	msgbox Galar_Circhester_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Galar_Circhester_EventScript_Sign1_Text::
	.string "CIRCHESTER\p"
	.string "Banhos quentes, telhados brancos.$"

Galar_Circhester_EventScript_Sign2::
	msgbox Galar_Circhester_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Galar_Circhester_EventScript_Sign2_Text::
	.string "GINÁSIO DE CIRCHESTER\p"
	.string "LÍDER: GORDIE\p"
	.string "Pedra rara de óculos escuros!$"

Galar_Circhester_EventScript_GateN::
	msgbox Galar_Circhester_EventScript_GateN_Text, MSGBOX_NPC
	end

Galar_Circhester_EventScript_GateN_Text::
	.string "Neblina fechada adiante.\p"
	.string "Quem tem 6 INSÍGNIAs sabe o que faz. Os\n"
	.string "outros esperam.$"

Galar_Circhester_EventScript_Npc1::
	msgbox Galar_Circhester_EventScript_Npc1_Text, MSGBOX_NPC
	end

Galar_Circhester_EventScript_Npc1_Text::
	.string "O GORDIE e a mãe dele, MELONY, só\n"
	.string "conversam por batalhas.$"

Galar_Circhester_EventScript_Npc2::
	msgbox Galar_Circhester_EventScript_Npc2_Text, MSGBOX_NPC
	end

Galar_Circhester_EventScript_Npc2_Text::
	.string "Ahhh. Entre, a água está ótima. Neve em\n"
	.string "cima, calor embaixo.$"

Galar_Circhester_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_SNOM, CRY_MODE_NORMAL
	msgbox Galar_Circhester_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Galar_Circhester_EventScript_Pet1_Text::
	.string "Snom. (Come neve.)$"

