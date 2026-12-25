Unova_Icirrus_MapScripts::
	.byte 0

Unova_Icirrus_EventScript_Locked::
	msgbox Regions_Text_Locked, MSGBOX_SIGN
	end

Unova_Icirrus_EventScript_Sign1::
	msgbox Unova_Icirrus_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Unova_Icirrus_EventScript_Sign1_Text::
	.string "ICIRRUS\p"
	.string "Inverno longo, amigos de sobra.$"

Unova_Icirrus_EventScript_Sign2::
	msgbox Unova_Icirrus_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Unova_Icirrus_EventScript_Sign2_Text::
	.string "GINÁSIO DE ICIRRUS\p"
	.string "LÍDER: BRYCEN\p"
	.string "O ator que virou gelo!$"

Unova_Icirrus_EventScript_GateE::
	msgbox Unova_Icirrus_EventScript_GateE_Text, MSGBOX_NPC
	end

Unova_Icirrus_EventScript_GateE_Text::
	.string "POKéMON bravos lá na frente!\p"
	.string "Só deixo passar quem tem 7 INSÍGNIAs\n"
	.string "desta região.$"

Unova_Icirrus_EventScript_Npc1::
	msgbox Unova_Icirrus_EventScript_Npc1_Text, MSGBOX_NPC
	end

Unova_Icirrus_EventScript_Npc1_Text::
	.string "O BRYCEN fazia filmes de luta. Agora faz\n"
	.string "lutas de filme.$"

Unova_Icirrus_EventScript_Npc2::
	msgbox Unova_Icirrus_EventScript_Npc2_Text, MSGBOX_NPC
	end

Unova_Icirrus_EventScript_Npc2_Text::
	.string "A TORRE DO DRAGÃO já foi mais alta. O\n"
	.string "raio foi mais forte.$"

Unova_Icirrus_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_VANILLITE, CRY_MODE_NORMAL
	msgbox Unova_Icirrus_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Unova_Icirrus_EventScript_Pet1_Text::
	.string "Nini! (Não lamba.)$"

