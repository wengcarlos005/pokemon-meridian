Unova_Mistralton_MapScripts::
	.byte 0

Unova_Mistralton_EventScript_Locked::
	msgbox Regions_Text_Locked, MSGBOX_SIGN
	end

Unova_Mistralton_EventScript_Sign1::
	msgbox Unova_Mistralton_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Unova_Mistralton_EventScript_Sign1_Text::
	.string "MISTRALTON\p"
	.string "Pista de pouso: olhe para cima!$"

Unova_Mistralton_EventScript_Sign2::
	msgbox Unova_Mistralton_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Unova_Mistralton_EventScript_Sign2_Text::
	.string "GINÁSIO DE MISTRALTON\p"
	.string "LÍDER: SKYLA\p"
	.string "A aviadora dos céus altos!$"

Unova_Mistralton_EventScript_GateN::
	msgbox Unova_Mistralton_EventScript_GateN_Text, MSGBOX_NPC
	end

Unova_Mistralton_EventScript_GateN_Text::
	.string "POKéMON bravos lá na frente!\p"
	.string "Só deixo passar quem tem 6 INSÍGNIAs\n"
	.string "desta região.$"

Unova_Mistralton_EventScript_Npc1::
	msgbox Unova_Mistralton_EventScript_Npc1_Text, MSGBOX_NPC
	end

Unova_Mistralton_EventScript_Npc1_Text::
	.string "A SKYLA entrega legumes de avião. São\n"
	.string "os legumes mais rápidos do mundo.$"

Unova_Mistralton_EventScript_Npc2::
	msgbox Unova_Mistralton_EventScript_Npc2_Text, MSGBOX_NPC
	end

Unova_Mistralton_EventScript_Npc2_Text::
	.string "Na torre, o sino toca por quem partiu.\n"
	.string "Toque uma vez por mim.$"

Unova_Mistralton_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_SWANNA, CRY_MODE_NORMAL
	msgbox Unova_Mistralton_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Unova_Mistralton_EventScript_Pet1_Text::
	.string "Swaaan!$"

