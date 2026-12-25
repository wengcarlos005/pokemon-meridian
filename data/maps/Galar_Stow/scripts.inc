Galar_Stow_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Galar_Stow_OnTransition
	.byte 0

Galar_Stow_OnTransition::
	call Galar_Stow_ShowMural
	end

Galar_Stow_EventScript_Sign1::
	msgbox Galar_Stow_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Galar_Stow_EventScript_Sign1_Text::
	.string "STOW ON SIDE\p"
	.string "Feira, ruínas e um mural suspeito.$"

Galar_Stow_EventScript_Sign2::
	msgbox Galar_Stow_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Galar_Stow_EventScript_Sign2_Text::
	.string "GINÁSIO DE STOW\p"
	.string "LÍDER: BEA\p"
	.string "Punhos que não tremem!$"

Galar_Stow_EventScript_GateN::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_ge VAR_RESULT, 4, Galar_Stow_EventScript_GateN_Open
	msgbox Galar_Stow_EventScript_GateN_Text, MSGBOX_DEFAULT
	release
	end

Galar_Stow_EventScript_GateN_Open::
	setflag FLAG_GALAR_GATE_BOSQUE
	goto Regions_EventScript_GateOpens

Galar_Stow_EventScript_GateN_Text::
	.string "Ordem da LIGA: daqui para a frente, só\n"
	.string "com 4 INSÍGNIAs.\p"
	.string "O GINÁSIO mais próximo resolve isso.$"

Galar_Stow_EventScript_Npc1::
	msgbox Galar_Stow_EventScript_Npc1_Text, MSGBOX_NPC
	end

Galar_Stow_EventScript_Npc1_Text::
	.string "O mural antigo parece pintado por uma\n"
	.string "criança. Porque foi.$"

Galar_Stow_EventScript_Npc2::
	msgbox Galar_Stow_EventScript_Npc2_Text, MSGBOX_NPC
	end

Galar_Stow_EventScript_Npc2_Text::
	.string "A BEA não come doce na frente dos fãs.\n"
	.string "Só escondida.$"

Galar_Stow_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_RUNERIGUS, CRY_MODE_NORMAL
	msgbox Galar_Stow_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Galar_Stow_EventScript_Pet1_Text::
	.string "Rrr... (Não toque.)$"

Galar_Stow_ShowMural::
	goto_if_set FLAG_GALAR_TALE_MURAL, Galar_Stow_HideMural
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 4, Galar_Stow_HideMural
	clearflag FLAG_TEMP_14
	return

Galar_Stow_HideMural::
	setflag FLAG_TEMP_14
	return

Galar_Stow_EventScript_TaleMural::
	lock
	faceplayer
	msgbox Galar_Stow_EventScript_TaleMural_Text, MSGBOX_DEFAULT
	giveitem ITEM_STAR_PIECE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox Galar_Stow_EventScript_TaleMural_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_GALAR_TALE_MURAL
	fadescreen FADE_FROM_BLACK
	release
	end

Galar_Stow_EventScript_TaleMural_Text::
	.string "SONIA: Este mural conta a NOITE NEGRA...\n"
	.string "mas o BEDE está quebrando a parede com\l"
	.string "um COPPERAJAH!\p"
	.string "BEDE: O presidente QUER as estrelas! Eu\n"
	.string "faço qualquer coisa pelo presidente!\p"
	.string "ROSE: Um menino que destrói a nossa\n"
	.string "história não serve para mim. Você está\l"
	.string "fora do DESAFIO.$"

Galar_Stow_EventScript_TaleMural_After::
	.string "BEDE sai sem dizer nada. Atrás da\n"
	.string "parede caída aparecem DUAS estátuas:\l"
	.string "uma espada, um escudo e dois lobos!\p"
	.string "SONIA: Então os heróis de GALAR eram...\n"
	.string "POKéMON!$"

