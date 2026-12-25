Paldea_Alfornada_MapScripts::
	.byte 0

Paldea_Alfornada_EventScript_Sign1::
	msgbox Paldea_Alfornada_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Paldea_Alfornada_EventScript_Sign1_Text::
	.string "ALFORNADA\p"
	.string "Barro, forno e paciência.$"

Paldea_Alfornada_EventScript_Sign2::
	msgbox Paldea_Alfornada_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Paldea_Alfornada_EventScript_Sign2_Text::
	.string "GINÁSIO DE ALFORNADA\p"
	.string "LÍDER: TULIP\p"
	.string "Beleza, mente e disciplina!$"

Paldea_Alfornada_EventScript_Npc1::
	msgbox Paldea_Alfornada_EventScript_Npc1_Text, MSGBOX_NPC
	end

Paldea_Alfornada_EventScript_Npc1_Text::
	.string "Da cratera, de noite, sobe uma luz. O meu\n"
	.string "pai via. O pai dele também.$"

Paldea_Alfornada_EventScript_Npc2::
	msgbox Paldea_Alfornada_EventScript_Npc2_Text, MSGBOX_NPC
	end

Paldea_Alfornada_EventScript_Npc2_Text::
	.string "A TULIP disse: beba água. Mudou a minha\n"
	.string "vida.$"

Paldea_Alfornada_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_ESPATHRA, CRY_MODE_NORMAL
	msgbox Paldea_Alfornada_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Paldea_Alfornada_EventScript_Pet1_Text::
	.string "Espaaa! (Desfila de propósito.)$"

