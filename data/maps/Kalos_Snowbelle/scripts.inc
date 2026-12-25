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
	msgbox Kalos_Snowbelle_EventScript_GateN_Text, MSGBOX_NPC
	end

Kalos_Snowbelle_EventScript_GateN_Text::
	.string "Ordem da LIGA: daqui para a frente, só\n"
	.string "com 8 INSÍGNIAs.\p"
	.string "O GINÁSIO mais próximo resolve isso.$"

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

