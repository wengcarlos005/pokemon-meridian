Orange_Kumquat_MapScripts::
	.byte 0

Orange_Kumquat_EventScript_Sign1::
	msgbox Orange_Kumquat_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Orange_Kumquat_EventScript_Sign1_Text::
	.string "ILHA KUMQUAT\p"
	.string "Águas termais e hotéis de cinco\n"
	.string "estrelas.$"

Orange_Kumquat_EventScript_Sign2::
	msgbox Orange_Kumquat_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Orange_Kumquat_EventScript_Sign2_Text::
	.string "GINÁSIO DE KUMQUAT\p"
	.string "LÍDER: LUANA\p"
	.string "Sincronia é tudo.$"

Orange_Kumquat_EventScript_GateW::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_ge VAR_RESULT, 4, Orange_Kumquat_EventScript_GateW_Open
	msgbox Orange_Kumquat_EventScript_GateW_Text, MSGBOX_DEFAULT
	release
	end

Orange_Kumquat_EventScript_GateW_Open::
	setflag FLAG_ORANGE_GATE_PINKAN
	goto Regions_EventScript_GateOpens

Orange_Kumquat_EventScript_GateW_Text::
	.string "Ordem da LIGA: daqui para a frente, só\n"
	.string "com 4 INSÍGNIAs.\p"
	.string "O GINÁSIO mais próximo resolve isso.$"

Orange_Kumquat_EventScript_Npc1::
	msgbox Orange_Kumquat_EventScript_Npc1_Text, MSGBOX_NPC
	end

Orange_Kumquat_EventScript_Npc1_Text::
	.string "LUANA cuida do hotel de manhã e do\n"
	.string "GINÁSIO de tarde. Que mulher!$"

Orange_Kumquat_EventScript_Npc2::
	msgbox Orange_Kumquat_EventScript_Npc2_Text, MSGBOX_NPC
	end

Orange_Kumquat_EventScript_Npc2_Text::
	.string "O ALAKAZAM dela dobra as toalhas com o\n"
	.string "pensamento.$"

Orange_Kumquat_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_PIKACHU, CRY_MODE_NORMAL
	msgbox Orange_Kumquat_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Orange_Kumquat_EventScript_Pet1_Text::
	.string "Pika? (Este usa um colar de flores.)$"

