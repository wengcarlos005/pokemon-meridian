Sinnoh_Snowpoint_MapScripts::
	.byte 0

Sinnoh_Snowpoint_EventScript_Sign1::
	msgbox Sinnoh_Snowpoint_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Sinnoh_Snowpoint_EventScript_Sign1_Text::
	.string "SNOWPOINT\p"
	.string "A cidade da neve.$"

Sinnoh_Snowpoint_EventScript_Sign2::
	msgbox Sinnoh_Snowpoint_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Sinnoh_Snowpoint_EventScript_Sign2_Text::
	.string "GINÁSIO DE SNOWPOINT\p"
	.string "LÍDER: CANDICE\p"
	.string "Garota de gelo, coração quente!$"

Sinnoh_Snowpoint_EventScript_Npc1::
	msgbox Sinnoh_Snowpoint_EventScript_Npc1_Text, MSGBOX_NPC
	end

Sinnoh_Snowpoint_EventScript_Npc1_Text::
	.string "Saia curta na neve? A CANDICE diz que é\n"
	.string "questão de FOCO.$"

Sinnoh_Snowpoint_EventScript_Npc2::
	msgbox Sinnoh_Snowpoint_EventScript_Npc2_Text, MSGBOX_NPC
	end

Sinnoh_Snowpoint_EventScript_Npc2_Text::
	.string "O templo guarda um gigante que\n"
	.string "arrastou continentes. Fale baixo.$"

Sinnoh_Snowpoint_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_FROSLASS, CRY_MODE_NORMAL
	msgbox Sinnoh_Snowpoint_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Sinnoh_Snowpoint_EventScript_Pet1_Text::
	.string "Froooos... (O ar esfria.)$"

