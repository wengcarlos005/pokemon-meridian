Alola_Konikoni_MapScripts::
	.byte 0

Alola_Konikoni_EventScript_Sign1::
	msgbox Alola_Konikoni_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Alola_Konikoni_EventScript_Sign1_Text::
	.string "KONIKONI\p"
	.string "A feira do fim da estrada.$"

Alola_Konikoni_EventScript_Sign2::
	msgbox Alola_Konikoni_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Alola_Konikoni_EventScript_Sign2_Text::
	.string "GRANDE PROVA DE AKALA\p"
	.string "KAHUNA: OLIVIA\p"
	.string "Coração de pedra preciosa!$"

Alola_Konikoni_EventScript_GateE::
	msgbox Alola_Konikoni_EventScript_GateE_Text, MSGBOX_NPC
	end

Alola_Konikoni_EventScript_GateE_Text::
	.string "Ordem da LIGA: daqui para a frente, só\n"
	.string "com 4 INSÍGNIAs.\p"
	.string "O GINÁSIO mais próximo resolve isso.$"

Alola_Konikoni_EventScript_Npc1::
	msgbox Alola_Konikoni_EventScript_Npc1_Text, MSGBOX_NPC
	end

Alola_Konikoni_EventScript_Npc1_Text::
	.string "A joalheria da OLIVIA fecha quando ela\n"
	.string "chora por amor. Fecha muito.$"

Alola_Konikoni_EventScript_Npc2::
	msgbox Alola_Konikoni_EventScript_Npc2_Text, MSGBOX_NPC
	end

Alola_Konikoni_EventScript_Npc2_Text::
	.string "O farol guia os barcos de ULA ULA.$"

Alola_Konikoni_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_CARBINK, CRY_MODE_NORMAL
	msgbox Alola_Konikoni_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Alola_Konikoni_EventScript_Pet1_Text::
	.string "Kiiin! (Brilha.)$"

