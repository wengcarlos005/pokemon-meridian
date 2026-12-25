Alola_Heahea_MapScripts::
	.byte 0

Alola_Heahea_EventScript_Sign1::
	msgbox Alola_Heahea_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Alola_Heahea_EventScript_Sign1_Text::
	.string "HEAHEA\p"
	.string "Hotéis e pores do sol.$"

Alola_Heahea_EventScript_Sign2::
	msgbox Alola_Heahea_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Alola_Heahea_EventScript_Sign2_Text::
	.string "PROVA DO RIACHO\p"
	.string "CAPITÃ: LANA\p"
	.string "Pescadora de mentirinhas!$"

Alola_Heahea_EventScript_GateN::
	msgbox Alola_Heahea_EventScript_GateN_Text, MSGBOX_NPC
	end

Alola_Heahea_EventScript_GateN_Text::
	.string "Caiu uma pedra enorme no caminho.\p"
	.string "Estamos tirando! Com 2 INSÍGNIAs você\n"
	.string "ajuda a gente.$"

Alola_Heahea_EventScript_Npc1::
	msgbox Alola_Heahea_EventScript_Npc1_Text, MSGBOX_NPC
	end

Alola_Heahea_EventScript_Npc1_Text::
	.string "A LANA disse que pescou um KYOGRE. Ela\n"
	.string "disse isso com a cara mais séria.$"

Alola_Heahea_EventScript_Npc2::
	msgbox Alola_Heahea_EventScript_Npc2_Text, MSGBOX_NPC
	end

Alola_Heahea_EventScript_Npc2_Text::
	.string "Vim por uma semana. Isso foi há dois\n"
	.string "anos.$"

Alola_Heahea_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_ORICORIO_PAU, CRY_MODE_NORMAL
	msgbox Alola_Heahea_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Alola_Heahea_EventScript_Pet1_Text::
	.string "Ori! (Balança o quadril.)$"

