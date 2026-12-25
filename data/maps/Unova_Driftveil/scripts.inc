Unova_Driftveil_MapScripts::
	.byte 0

Unova_Driftveil_EventScript_Locked::
	msgbox Regions_Text_Locked, MSGBOX_SIGN
	end

Unova_Driftveil_EventScript_Sign1::
	msgbox Unova_Driftveil_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Unova_Driftveil_EventScript_Sign1_Text::
	.string "DRIFTVEIL\p"
	.string "O porto de UNOVA.$"

Unova_Driftveil_EventScript_Sign2::
	msgbox Unova_Driftveil_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Unova_Driftveil_EventScript_Sign2_Text::
	.string "GINÁSIO DE DRIFTVEIL\p"
	.string "LÍDER: CLAY\p"
	.string "O chefe da mina!$"

Unova_Driftveil_EventScript_GateN::
	msgbox Unova_Driftveil_EventScript_GateN_Text, MSGBOX_NPC
	end

Unova_Driftveil_EventScript_GateN_Text::
	.string "A trilha é perigosa depois daqui.\p"
	.string "Volte com 5 INSÍGNIAs e eu abro com\n"
	.string "prazer.$"

Unova_Driftveil_EventScript_Npc1::
	msgbox Unova_Driftveil_EventScript_Npc1_Text, MSGBOX_NPC
	end

Unova_Driftveil_EventScript_Npc1_Text::
	.string "O CLAY fala pouco e cava muito. Quer\n"
	.string "dizer, fala bastante também.$"

Unova_Driftveil_EventScript_Npc2::
	msgbox Unova_Driftveil_EventScript_Npc2_Text, MSGBOX_NPC
	end

Unova_Driftveil_EventScript_Npc2_Text::
	.string "No frigorífico do cais, até as lágrimas\n"
	.string "congelam.$"

Unova_Driftveil_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_DRILBUR, CRY_MODE_NORMAL
	msgbox Unova_Driftveil_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Unova_Driftveil_EventScript_Pet1_Text::
	.string "Drrrrrl!$"

