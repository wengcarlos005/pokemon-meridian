Paldea_Medali_MapScripts::
	.byte 0

Paldea_Medali_EventScript_Sign1::
	msgbox Paldea_Medali_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Paldea_Medali_EventScript_Sign1_Text::
	.string "MEDALI\p"
	.string "A cidade que cheira a almoço.$"

Paldea_Medali_EventScript_Sign2::
	msgbox Paldea_Medali_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Paldea_Medali_EventScript_Sign2_Text::
	.string "GINÁSIO DE MEDALI\p"
	.string "LÍDER: LARRY\p"
	.string "O funcionário mais comum do mundo!$"

Paldea_Medali_EventScript_GateN::
	msgbox Paldea_Medali_EventScript_GateN_Text, MSGBOX_NPC
	end

Paldea_Medali_EventScript_GateN_Text::
	.string "POKéMON bravos lá na frente!\p"
	.string "Só deixo passar quem tem 5 INSÍGNIAs\n"
	.string "desta região.$"

Paldea_Medali_EventScript_Npc1::
	msgbox Paldea_Medali_EventScript_Npc1_Text, MSGBOX_NPC
	end

Paldea_Medali_EventScript_Npc1_Text::
	.string "O LARRY pede sempre o mesmo prato, no\n"
	.string "mesmo horário, com a mesma cara.$"

Paldea_Medali_EventScript_Npc2::
	msgbox Paldea_Medali_EventScript_Npc2_Text, MSGBOX_NPC
	end

Paldea_Medali_EventScript_Npc2_Text::
	.string "O prato secreto só sai para quem sabe a\n"
	.string "senha. Eu sei. Não conto.$"

Paldea_Medali_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_DUDUNSPARCE_TWO_SEGMENT, CRY_MODE_NORMAL
	msgbox Paldea_Medali_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Paldea_Medali_EventScript_Pet1_Text::
	.string "... (Muito, muito comprido.)$"

