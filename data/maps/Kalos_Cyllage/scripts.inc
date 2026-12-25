Kalos_Cyllage_MapScripts::
	.byte 0

Kalos_Cyllage_EventScript_Sign1::
	msgbox Kalos_Cyllage_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Kalos_Cyllage_EventScript_Sign1_Text::
	.string "CYLLAGE\p"
	.string "Onde a rocha encontra o mar.$"

Kalos_Cyllage_EventScript_Sign2::
	msgbox Kalos_Cyllage_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Kalos_Cyllage_EventScript_Sign2_Text::
	.string "GINÁSIO DE CYLLAGE\p"
	.string "LÍDER: GRANT\p"
	.string "O escalador incansável!$"

Kalos_Cyllage_EventScript_GateN::
	msgbox Kalos_Cyllage_EventScript_GateN_Text, MSGBOX_NPC
	end

Kalos_Cyllage_EventScript_GateN_Text::
	.string "Neblina fechada adiante.\p"
	.string "Quem tem 2 INSÍGNIAs sabe o que faz. Os\n"
	.string "outros esperam.$"

Kalos_Cyllage_EventScript_Npc1::
	msgbox Kalos_Cyllage_EventScript_Npc1_Text, MSGBOX_NPC
	end

Kalos_Cyllage_EventScript_Npc1_Text::
	.string "O GRANT sobe este paredão antes do\n"
	.string "café da manhã. Sem corda!$"

Kalos_Cyllage_EventScript_Npc2::
	msgbox Kalos_Cyllage_EventScript_Npc2_Text, MSGBOX_NPC
	end

Kalos_Cyllage_EventScript_Npc2_Text::
	.string "A volta ciclística termina aqui. A minha\n"
	.string "terminou no poste.$"

Kalos_Cyllage_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_BINACLE, CRY_MODE_NORMAL
	msgbox Kalos_Cyllage_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Kalos_Cyllage_EventScript_Pet1_Text::
	.string "Bi! Na-cle! (Um discorda do outro.)$"

