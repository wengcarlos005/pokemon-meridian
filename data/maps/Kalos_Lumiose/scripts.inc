Kalos_Lumiose_MapScripts::
	.byte 0

Kalos_Lumiose_EventScript_Locked::
	msgbox Regions_Text_Locked, MSGBOX_SIGN
	end

Kalos_Lumiose_EventScript_Sign1::
	msgbox Kalos_Lumiose_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Kalos_Lumiose_EventScript_Sign1_Text::
	.string "LUMIOSE\p"
	.string "Um só coração, uma só torre.$"

Kalos_Lumiose_EventScript_Sign2::
	msgbox Kalos_Lumiose_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Kalos_Lumiose_EventScript_Sign2_Text::
	.string "TORRE PRISMA E GINÁSIO\p"
	.string "LÍDER: CLEMONT\p"
	.string "O inventor que ilumina KALOS!$"

Kalos_Lumiose_EventScript_GateN::
	msgbox Kalos_Lumiose_EventScript_GateN_Text, MSGBOX_NPC
	end

Kalos_Lumiose_EventScript_GateN_Text::
	.string "POKéMON bravos lá na frente!\p"
	.string "Só deixo passar quem tem 5 INSÍGNIAs\n"
	.string "desta região.$"

Kalos_Lumiose_EventScript_GateE::
	msgbox Kalos_Lumiose_EventScript_GateE_Text, MSGBOX_NPC
	end

Kalos_Lumiose_EventScript_GateE_Text::
	.string "FLARE: Rua fechada para gente sem\n"
	.string "estilo. O seu casaco não passou.$"

Kalos_Lumiose_EventScript_Npc1::
	msgbox Kalos_Lumiose_EventScript_Npc1_Text, MSGBOX_NPC
	end

Kalos_Lumiose_EventScript_Npc1_Text::
	.string "Já me perdi três vezes hoje. E eu MORO\n"
	.string "aqui.$"

Kalos_Lumiose_EventScript_Npc2::
	msgbox Kalos_Lumiose_EventScript_Npc2_Text, MSGBOX_NPC
	end

Kalos_Lumiose_EventScript_Npc2_Text::
	.string "Aquele laboratório todo vermelho\n"
	.string "pertence a LYSANDRE, um homem muito\l"
	.string "elegante. Elegante demais.$"

Kalos_Lumiose_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_FURFROU, CRY_MODE_NORMAL
	msgbox Kalos_Lumiose_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Kalos_Lumiose_EventScript_Pet1_Text::
	.string "Fur! (Corte novo. Repare.)$"

