Paldea_Montenevera_MapScripts::
	.byte 0

Paldea_Montenevera_EventScript_Sign1::
	msgbox Paldea_Montenevera_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Paldea_Montenevera_EventScript_Sign1_Text::
	.string "MONTENEVERA\p"
	.string "Silêncio, por favor. O show já vai\n"
	.string "começar.$"

Paldea_Montenevera_EventScript_Sign2::
	msgbox Paldea_Montenevera_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Paldea_Montenevera_EventScript_Sign2_Text::
	.string "GINÁSIO DE MONTENEVERA\p"
	.string "LÍDER: RYME\p"
	.string "A MC das almas!$"

Paldea_Montenevera_EventScript_Npc1::
	msgbox Paldea_Montenevera_EventScript_Npc1_Text, MSGBOX_NPC
	end

Paldea_Montenevera_EventScript_Npc1_Text::
	.string "A RYME canta e os fantasmas batem\n"
	.string "palma. Com que mãos?$"

Paldea_Montenevera_EventScript_Npc2::
	msgbox Paldea_Montenevera_EventScript_Npc2_Text, MSGBOX_NPC
	end

Paldea_Montenevera_EventScript_Npc2_Text::
	.string "Plateia gelada, literalmente.$"

Paldea_Montenevera_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_HOUNDSTONE, CRY_MODE_NORMAL
	msgbox Paldea_Montenevera_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Paldea_Montenevera_EventScript_Pet1_Text::
	.string "Auuuu... (Quer um cemitério e um\n"
	.string "carinho.)$"

