Galar_Turffield_MapScripts::
	.byte 0

Galar_Turffield_EventScript_Locked::
	msgbox Regions_Text_Locked, MSGBOX_SIGN
	end

Galar_Turffield_EventScript_Sign1::
	msgbox Galar_Turffield_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Galar_Turffield_EventScript_Sign1_Text::
	.string "TURFFIELD\p"
	.string "Terra fértil, gente de braço forte.$"

Galar_Turffield_EventScript_Sign2::
	msgbox Galar_Turffield_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Galar_Turffield_EventScript_Sign2_Text::
	.string "GINÁSIO DE TURFFIELD\p"
	.string "LÍDER: MILO\p"
	.string "O fazendeiro lutador!$"

Galar_Turffield_EventScript_GateN::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_ge VAR_RESULT, 1, Galar_Turffield_EventScript_GateN_Open
	msgbox Galar_Turffield_EventScript_GateN_Text, MSGBOX_DEFAULT
	release
	end

Galar_Turffield_EventScript_GateN_Open::
	setflag FLAG_GALAR_GATE_ROTA5
	goto Regions_EventScript_GateOpens

Galar_Turffield_EventScript_GateN_Text::
	.string "POKéMON bravos lá na frente!\p"
	.string "Só deixo passar quem tem 1 INSÍGNIA\n"
	.string "desta região.$"

Galar_Turffield_EventScript_Npc1::
	msgbox Galar_Turffield_EventScript_Npc1_Text, MSGBOX_NPC
	end

Galar_Turffield_EventScript_Npc1_Text::
	.string "O desenho gigante no morro mostra um\n"
	.string "POKéMON do tamanho da colina. Meu avô\l"
	.string "ria. Eu não.$"

Galar_Turffield_EventScript_Npc2::
	msgbox Galar_Turffield_EventScript_Npc2_Text, MSGBOX_NPC
	end

Galar_Turffield_EventScript_Npc2_Text::
	.string "O desafio do GINÁSIO é juntar WOOLOO.\n"
	.string "Boa sorte.$"

Galar_Turffield_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_ELDEGOSS, CRY_MODE_NORMAL
	msgbox Galar_Turffield_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Galar_Turffield_EventScript_Pet1_Text::
	.string "Goss... (Espirra algodão.)$"

