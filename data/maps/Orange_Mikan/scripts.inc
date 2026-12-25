Orange_Mikan_MapScripts::
	.byte 0

Orange_Mikan_EventScript_Sign1::
	msgbox Orange_Mikan_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Orange_Mikan_EventScript_Sign1_Text::
	.string "ILHA MIKAN\p"
	.string "A primeira parada dos corajosos.$"

Orange_Mikan_EventScript_Sign2::
	msgbox Orange_Mikan_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Orange_Mikan_EventScript_Sign2_Text::
	.string "GINÁSIO DE MIKAN\p"
	.string "LÍDER: CISSY\p"
	.string "Pontaria e ondas grandes!$"

Orange_Mikan_EventScript_GateN::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_ge VAR_RESULT, 1, Orange_Mikan_EventScript_GateN_Open
	msgbox Orange_Mikan_EventScript_GateN_Text, MSGBOX_DEFAULT
	release
	end

Orange_Mikan_EventScript_GateN_Open::
	setflag FLAG_ORANGE_GATE_TANGELO
	goto Regions_EventScript_GateOpens

Orange_Mikan_EventScript_GateN_Text::
	.string "A estrada está em obras.\p"
	.string "Quem tem 1 INSÍGNIA pode passar com\n"
	.string "capacete!$"

Orange_Mikan_EventScript_Npc1::
	msgbox Orange_Mikan_EventScript_Npc1_Text, MSGBOX_NPC
	end

Orange_Mikan_EventScript_Npc1_Text::
	.string "CISSY acerta uma latinha do outro lado\n"
	.string "da praia. Com um jato de água!$"

Orange_Mikan_EventScript_Npc2::
	msgbox Orange_Mikan_EventScript_Npc2_Text, MSGBOX_NPC
	end

Orange_Mikan_EventScript_Npc2_Text::
	.string "Só segue viagem para o norte quem leva\n"
	.string "a INSÍGNIA de coral.$"

Orange_Mikan_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_BLASTOISE, CRY_MODE_NORMAL
	msgbox Orange_Mikan_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Orange_Mikan_EventScript_Pet1_Text::
	.string "Blaaas...$"

