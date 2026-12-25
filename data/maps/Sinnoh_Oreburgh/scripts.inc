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
	msgbox Sinnoh_Oreburgh_EventScript_GateE_Text, MSGBOX_NPC
	end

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

