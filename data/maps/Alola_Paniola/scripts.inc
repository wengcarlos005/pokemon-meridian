Alola_Paniola_MapScripts::
	.byte 0

Alola_Paniola_EventScript_Locked::
	msgbox Regions_Text_Locked, MSGBOX_SIGN
	end

Alola_Paniola_EventScript_Sign1::
	msgbox Alola_Paniola_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Alola_Paniola_EventScript_Sign1_Text::
	.string "PANIOLA\p"
	.string "Leite fresco e poeira.$"

Alola_Paniola_EventScript_Sign2::
	msgbox Alola_Paniola_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Alola_Paniola_EventScript_Sign2_Text::
	.string "PROVA DA SELVA\p"
	.string "CAPITÃ: MALLOW\p"
	.string "Chef de cozinha perigosa!$"

Alola_Paniola_EventScript_GateN::
	msgbox Alola_Paniola_EventScript_GateN_Text, MSGBOX_NPC
	end

Alola_Paniola_EventScript_GateN_Text::
	.string "A trilha é perigosa depois daqui.\p"
	.string "Volte com 3 INSÍGNIAs e eu abro com\n"
	.string "prazer.$"

Alola_Paniola_EventScript_Npc1::
	msgbox Alola_Paniola_EventScript_Npc1_Text, MSGBOX_NPC
	end

Alola_Paniola_EventScript_Npc1_Text::
	.string "A sopa da MALLOW atrai POKéMON\n"
	.string "gigantes. E espanta gente.$"

Alola_Paniola_EventScript_Npc2::
	msgbox Alola_Paniola_EventScript_Npc2_Text, MSGBOX_NPC
	end

Alola_Paniola_EventScript_Npc2_Text::
	.string "O VULCÃO WELA dorme ali atrás. Dorme de\n"
	.string "um olho só.$"

Alola_Paniola_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_MUDBRAY, CRY_MODE_NORMAL
	msgbox Alola_Paniola_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Alola_Paniola_EventScript_Pet1_Text::
	.string "Hiiin! (Puxa a carroça e mais três.)$"

