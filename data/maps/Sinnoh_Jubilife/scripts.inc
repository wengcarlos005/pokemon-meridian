Sinnoh_Jubilife_MapScripts::
	.byte 0

Sinnoh_Jubilife_EventScript_Locked::
	msgbox Regions_Text_Locked, MSGBOX_SIGN
	end

Sinnoh_Jubilife_EventScript_Sign1::
	msgbox Sinnoh_Jubilife_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Sinnoh_Jubilife_EventScript_Sign1_Text::
	.string "JUBILIFE\p"
	.string "A cidade da alegria, no centro do oeste.$"

Sinnoh_Jubilife_EventScript_Sign2::
	msgbox Sinnoh_Jubilife_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Sinnoh_Jubilife_EventScript_Sign2_Text::
	.string "JUBILIFE TV\p"
	.string "Assista ao que ninguém viu!$"

Sinnoh_Jubilife_EventScript_GateN::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_ge VAR_RESULT, 1, Sinnoh_Jubilife_EventScript_GateN_Open
	msgbox Sinnoh_Jubilife_EventScript_GateN_Text, MSGBOX_DEFAULT
	release
	end

Sinnoh_Jubilife_EventScript_GateN_Open::
	setflag FLAG_SINNOH_GATE_ROTA204
	goto Regions_EventScript_GateOpens

Sinnoh_Jubilife_EventScript_GateN_Text::
	.string "POKéMON bravos lá na frente!\p"
	.string "Só deixo passar quem tem 1 INSÍGNIA\n"
	.string "desta região.$"

Sinnoh_Jubilife_EventScript_GateW::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_ge VAR_RESULT, 5, Sinnoh_Jubilife_EventScript_GateW_Open
	msgbox Sinnoh_Jubilife_EventScript_GateW_Text, MSGBOX_DEFAULT
	release
	end

Sinnoh_Jubilife_EventScript_GateW_Open::
	setflag FLAG_SINNOH_GATE_ROTA218
	goto Regions_EventScript_GateOpens

Sinnoh_Jubilife_EventScript_GateW_Text::
	.string "A trilha é perigosa depois daqui.\p"
	.string "Volte com 5 INSÍGNIAs e eu abro com\n"
	.string "prazer.$"

Sinnoh_Jubilife_EventScript_Npc1::
	msgbox Sinnoh_Jubilife_EventScript_Npc1_Text, MSGBOX_NPC
	end

Sinnoh_Jubilife_EventScript_Npc1_Text::
	.string "Ao vivo da maior cidade de SINNOH: um\n"
	.string "CAMPEÃO de fora chegou! É você, né?$"

Sinnoh_Jubilife_EventScript_Npc2::
	msgbox Sinnoh_Jubilife_EventScript_Npc2_Text, MSGBOX_NPC
	end

Sinnoh_Jubilife_EventScript_Npc2_Text::
	.string "Leste, OREBURGH. Norte, ETERNA. Oeste,\n"
	.string "o canal de CANALAVE.$"

Sinnoh_Jubilife_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_SHINX, CRY_MODE_NORMAL
	msgbox Sinnoh_Jubilife_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Sinnoh_Jubilife_EventScript_Pet1_Text::
	.string "Shinx! (As faíscas fazem cócegas.)$"

