Alola_Konikoni_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Alola_Konikoni_OnTransition
	.byte 0

Alola_Konikoni_OnTransition::
	call Alola_Konikoni_ShowParaisoAether
	end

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
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_ge VAR_RESULT, 4, Alola_Konikoni_EventScript_GateE_Open
	msgbox Alola_Konikoni_EventScript_GateE_Text, MSGBOX_DEFAULT
	release
	end

Alola_Konikoni_EventScript_GateE_Open::
	setflag FLAG_ALOLA_GATE_ROTA10
	goto Regions_EventScript_GateOpens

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

Alola_Konikoni_ShowParaisoAether::
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 4, Alola_Konikoni_HideParaisoAether
	clearflag FLAG_TEMP_14
	return

Alola_Konikoni_HideParaisoAether::
	setflag FLAG_TEMP_14
	return

Alola_Konikoni_EventScript_TaleParaisoAether::
	lock
	faceplayer
	goto_if_set FLAG_ALOLA_TALE_PARAISOAETHER, Alola_Konikoni_EventScript_TaleParaisoAether_Done
	msgbox Alola_Konikoni_EventScript_TaleParaisoAether_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
	goto Alola_Konikoni_EventScript_TaleParaisoAether_Go
Alola_Konikoni_EventScript_TaleParaisoAether_Done::
	msgbox Alola_Konikoni_EventScript_TaleParaisoAether_Again, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
Alola_Konikoni_EventScript_TaleParaisoAether_Go::
	closemessage
	setdynamicwarp MAP_ALOLA_KONIKONI, 12, 17
	warp MAP_ALOLA_KONIKONI_PARAISO_AETHER, 5, 21
	waitstate
	release
	end

Alola_Konikoni_EventScript_TaleParaisoAether_Text::
	.string "FABA: Eu sou o FABA, diretor da\n"
	.string "FUNDAÇÃO AETHER. O mais importante\l"
	.string "deles!\p"
	.string "Nós cuidamos de POKéMON feridos numa\n"
	.string "ilha artificial toda branca. A\l"
	.string "PRESIDENTE quer conhecer você.\p"
	.string "O barco sai agora. Vamos?$"

Alola_Konikoni_EventScript_TaleParaisoAether_Again::
	.string "FABA: A FUNDAÇÃO AETHER está de portas\n"
	.string "abertas. Vamos?$"

