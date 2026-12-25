Galar_Circhester_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Galar_Circhester_OnTransition
	.byte 0

Galar_Circhester_OnTransition::
	call Galar_Circhester_ShowPeony
	end

Galar_Circhester_EventScript_Sign1::
	msgbox Galar_Circhester_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Galar_Circhester_EventScript_Sign1_Text::
	.string "CIRCHESTER\p"
	.string "Banhos quentes, telhados brancos.$"

Galar_Circhester_EventScript_Sign2::
	msgbox Galar_Circhester_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Galar_Circhester_EventScript_Sign2_Text::
	.string "GINÁSIO DE CIRCHESTER\p"
	.string "LÍDER: GORDIE\p"
	.string "Pedra rara de óculos escuros!$"

Galar_Circhester_EventScript_GateN::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_ge VAR_RESULT, 6, Galar_Circhester_EventScript_GateN_Open
	msgbox Galar_Circhester_EventScript_GateN_Text, MSGBOX_DEFAULT
	release
	end

Galar_Circhester_EventScript_GateN_Open::
	setflag FLAG_GALAR_GATE_ROTA9
	goto Regions_EventScript_GateOpens

Galar_Circhester_EventScript_GateN_Text::
	.string "Neblina fechada adiante.\p"
	.string "Quem tem 6 INSÍGNIAs sabe o que faz. Os\n"
	.string "outros esperam.$"

Galar_Circhester_EventScript_Npc1::
	msgbox Galar_Circhester_EventScript_Npc1_Text, MSGBOX_NPC
	end

Galar_Circhester_EventScript_Npc1_Text::
	.string "O GORDIE e a mãe dele, MELONY, só\n"
	.string "conversam por batalhas.$"

Galar_Circhester_EventScript_Npc2::
	msgbox Galar_Circhester_EventScript_Npc2_Text, MSGBOX_NPC
	end

Galar_Circhester_EventScript_Npc2_Text::
	.string "Ahhh. Entre, a água está ótima. Neve em\n"
	.string "cima, calor embaixo.$"

Galar_Circhester_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_SNOM, CRY_MODE_NORMAL
	msgbox Galar_Circhester_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Galar_Circhester_EventScript_Pet1_Text::
	.string "Snom. (Come neve.)$"

Galar_Circhester_ShowPeony::
	goto_if_unset FLAG_SYS_GAME_CLEAR, Galar_Circhester_HidePeony
	clearflag FLAG_TEMP_14
	return

Galar_Circhester_HidePeony::
	setflag FLAG_TEMP_14
	return

Galar_Circhester_EventScript_TalePeony::
	lock
	faceplayer
	goto_if_set FLAG_GALAR_TALE_PEONY, Galar_Circhester_EventScript_TalePeony_Done
	msgbox Galar_Circhester_EventScript_TalePeony_Text, MSGBOX_DEFAULT
	giveitem ITEM_MAX_REVIVE, 5
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_GALAR_TALE_PEONY
Galar_Circhester_EventScript_TalePeony_Done::
	msgbox Galar_Circhester_EventScript_TalePeony_After, MSGBOX_DEFAULT
	release
	end

Galar_Circhester_EventScript_TalePeony_Text::
	.string "PEONY: AÍ, CAMPEÃO! Eu sou o PEONY! A\n"
	.string "minha filha fugiu do nosso passeio,\l"
	.string "então o passeio é com VOCÊ!\p"
	.string "Na TUNDRA DA COROA tem um rei sem\n"
	.string "cavalo, dois gigantes trancados e três\l"
	.string "aves zangadas!\p"
	.string "Eu marquei tudo: ROTA 8, ROTA 9 e a ÁREA\n"
	.string "SELVAGEM! VAI LÁ!$"

Galar_Circhester_EventScript_TalePeony_After::
	.string "PEONY: O ROSE é meu irmão, sabia? Eu\n"
	.string "visito ele na cadeia. Levo bolo. BOLO!$"

