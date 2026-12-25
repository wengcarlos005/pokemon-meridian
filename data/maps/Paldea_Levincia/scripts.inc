Paldea_Levincia_MapScripts::
	.byte 0

Paldea_Levincia_EventScript_Sign1::
	msgbox Paldea_Levincia_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Paldea_Levincia_EventScript_Sign1_Text::
	.string "LEVINCIA\p"
	.string "A cidade que nunca carrega 100%.$"

Paldea_Levincia_EventScript_Sign2::
	msgbox Paldea_Levincia_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Paldea_Levincia_EventScript_Sign2_Text::
	.string "GINÁSIO DE LEVINCIA\p"
	.string "LÍDER: IONO\p"
	.string "Olá, olá, mundo!$"

Paldea_Levincia_EventScript_Npc1::
	msgbox Paldea_Levincia_EventScript_Npc1_Text, MSGBOX_NPC
	end

Paldea_Levincia_EventScript_Npc1_Text::
	.string "Estamos ao vivo! Dá um tchau! Dois\n"
	.string "milhões de pessoas viram o seu cabelo.$"

Paldea_Levincia_EventScript_Npc2::
	msgbox Paldea_Levincia_EventScript_Npc2_Text, MSGBOX_NPC
	end

Paldea_Levincia_EventScript_Npc2_Text::
	.string "A IONO tem dois MAGNEMITE no cabelo.\n"
	.string "São de verdade?$"

Paldea_Levincia_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_BELLIBOLT, CRY_MODE_NORMAL
	msgbox Paldea_Levincia_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Paldea_Levincia_EventScript_Pet1_Text::
	.string "Bélli! (A barriga acende.)$"

