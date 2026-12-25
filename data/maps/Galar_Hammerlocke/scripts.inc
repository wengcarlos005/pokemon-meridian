Galar_Hammerlocke_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Galar_Hammerlocke_OnTransition
	.byte 0

Galar_Hammerlocke_OnTransition::
	call Galar_Hammerlocke_ShowNoiteNegra
	end

Galar_Hammerlocke_EventScript_Locked::
	msgbox Regions_Text_Locked, MSGBOX_SIGN
	end

Galar_Hammerlocke_EventScript_Sign1::
	msgbox Galar_Hammerlocke_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Galar_Hammerlocke_EventScript_Sign1_Text::
	.string "HAMMERLOCKE\p"
	.string "A muralha que virou cidade.$"

Galar_Hammerlocke_EventScript_Sign2::
	msgbox Galar_Hammerlocke_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Galar_Hammerlocke_EventScript_Sign2_Text::
	.string "ESTÁDIO DE HAMMERLOCKE\p"
	.string "LÍDER: RAIHAN\p"
	.string "O dragão das selfies!$"

Galar_Hammerlocke_EventScript_GateE::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_ge VAR_RESULT, 5, Galar_Hammerlocke_EventScript_GateE_Open
	msgbox Galar_Hammerlocke_EventScript_GateE_Text, MSGBOX_DEFAULT
	release
	end

Galar_Hammerlocke_EventScript_GateE_Open::
	setflag FLAG_GALAR_GATE_ROTA8
	goto Regions_EventScript_GateOpens

Galar_Hammerlocke_EventScript_GateE_Text::
	.string "A trilha é perigosa depois daqui.\p"
	.string "Volte com 5 INSÍGNIAs e eu abro com\n"
	.string "prazer.$"

Galar_Hammerlocke_EventScript_GateN::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_ge VAR_RESULT, 8, Galar_Hammerlocke_EventScript_GateN_Open
	msgbox Galar_Hammerlocke_EventScript_GateN_Text, MSGBOX_DEFAULT
	release
	end

Galar_Hammerlocke_EventScript_GateN_Open::
	setflag FLAG_GALAR_GATE_ROTA10
	goto Regions_EventScript_GateOpens

Galar_Hammerlocke_EventScript_GateN_Text::
	.string "Caiu uma pedra enorme no caminho.\p"
	.string "Estamos tirando! Com 8 INSÍGNIAs você\n"
	.string "ajuda a gente.$"

Galar_Hammerlocke_EventScript_Npc1::
	msgbox Galar_Hammerlocke_EventScript_Npc1_Text, MSGBOX_NPC
	end

Galar_Hammerlocke_EventScript_Npc1_Text::
	.string "No cofre há tapeçarias: dois heróis, uma\n"
	.string "espada, um escudo.$"

Galar_Hammerlocke_EventScript_Npc2::
	msgbox Galar_Hammerlocke_EventScript_Npc2_Text, MSGBOX_NPC
	end

Galar_Hammerlocke_EventScript_Npc2_Text::
	.string "Tirei uma foto com o RAIHAN! Ele tirou\n"
	.string "outra de mim tirando a foto.$"

Galar_Hammerlocke_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_CORVIKNIGHT, CRY_MODE_NORMAL
	msgbox Galar_Hammerlocke_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Galar_Hammerlocke_EventScript_Pet1_Text::
	.string "Craa! (Táxi disponível.)$"

Galar_Hammerlocke_ShowNoiteNegra::
	goto_if_unset FLAG_GALAR_VILLAIN_GONE, Galar_Hammerlocke_HideNoiteNegra
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 8, Galar_Hammerlocke_HideNoiteNegra
	clearflag FLAG_TEMP_14
	return

Galar_Hammerlocke_HideNoiteNegra::
	setflag FLAG_TEMP_14
	return

Galar_Hammerlocke_EventScript_TaleNoiteNegra::
	lock
	faceplayer
	goto_if_set FLAG_GALAR_TALE_NOITENEGRA, Galar_Hammerlocke_EventScript_TaleNoiteNegra_Done
	msgbox Galar_Hammerlocke_EventScript_TaleNoiteNegra_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
	goto Galar_Hammerlocke_EventScript_TaleNoiteNegra_Go
Galar_Hammerlocke_EventScript_TaleNoiteNegra_Done::
	msgbox Galar_Hammerlocke_EventScript_TaleNoiteNegra_Again, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Regions_EventScript_End
Galar_Hammerlocke_EventScript_TaleNoiteNegra_Go::
	closemessage
	setdynamicwarp MAP_GALAR_HAMMERLOCKE, 31, 28
	warp MAP_GALAR_HAMMERLOCKE_NOITE_NEGRA, 7, 16
	waitstate
	release
	end

Galar_Hammerlocke_EventScript_TaleNoiteNegra_Text::
	.string "HOP: O presidente ROSE acordou uma\n"
	.string "coisa debaixo do castelo! Os POKéMON\l"
	.string "estão ficando gigantes sozinhos!\p"
	.string "O LEON entrou e não voltou. Nós pegamos\n"
	.string "a ESPADA e o ESCUDO enferrujados na\l"
	.string "floresta. Os lobos ouviram, eu senti!\p"
	.string "Você vem, né? Você sempre vem!$"

Galar_Hammerlocke_EventScript_TaleNoiteNegra_Again::
	.string "HOP: Quer descer outra vez à usina do\n"
	.string "castelo?$"

