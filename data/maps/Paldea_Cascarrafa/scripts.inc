Paldea_Cascarrafa_MapScripts::
	.byte 0

Paldea_Cascarrafa_EventScript_Sign1::
	msgbox Paldea_Cascarrafa_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Paldea_Cascarrafa_EventScript_Sign1_Text::
	.string "CASCARRAFA\p"
	.string "Azulejo, água e deserto.$"

Paldea_Cascarrafa_EventScript_Sign2::
	msgbox Paldea_Cascarrafa_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Paldea_Cascarrafa_EventScript_Sign2_Text::
	.string "GINÁSIO DE CASCARRAFA\p"
	.string "LÍDER: KOFU\p"
	.string "O chef que esqueceu a carteira!$"

Paldea_Cascarrafa_EventScript_GateW::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_ge VAR_RESULT, 4, Paldea_Cascarrafa_EventScript_GateW_Open
	msgbox Paldea_Cascarrafa_EventScript_GateW_Text, MSGBOX_DEFAULT
	release
	end

Paldea_Cascarrafa_EventScript_GateW_Open::
	setflag FLAG_PALDEA_GATE_OESTE2
	goto Regions_EventScript_GateOpens

Paldea_Cascarrafa_EventScript_GateW_Text::
	.string "A estrada está em obras.\p"
	.string "Quem tem 4 INSÍGNIAs pode passar com\n"
	.string "capacete!$"

Paldea_Cascarrafa_EventScript_GateE::
	msgbox Paldea_Cascarrafa_EventScript_GateE_Text, MSGBOX_NPC
	end

Paldea_Cascarrafa_EventScript_GateE_Text::
	.string "EQUIPE STAR: Alto lá! Sem estrela na\n"
	.string "testa, não passa! O QG fica em\l"
	.string "MARINADA.$"

Paldea_Cascarrafa_EventScript_Npc1::
	msgbox Paldea_Cascarrafa_EventScript_Npc1_Text, MSGBOX_NPC
	end

Paldea_Cascarrafa_EventScript_Npc1_Text::
	.string "O KOFU largou a carteira no balcão. De\n"
	.string "novo. Pergunte pelo mar.$"

Paldea_Cascarrafa_EventScript_Npc2::
	msgbox Paldea_Cascarrafa_EventScript_Npc2_Text, MSGBOX_NPC
	end

Paldea_Cascarrafa_EventScript_Npc2_Text::
	.string "Fontes no meio do deserto! Isso é que é\n"
	.string "luxo.$"

Paldea_Cascarrafa_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_VELUZA, CRY_MODE_NORMAL
	msgbox Paldea_Cascarrafa_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Paldea_Cascarrafa_EventScript_Pet1_Text::
	.string "Velu! (Perde peso e continua feliz.)$"

