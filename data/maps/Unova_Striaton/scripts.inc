Unova_Striaton_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Unova_Striaton_OnTransition
	.byte 0

Unova_Striaton_OnTransition::
	call Unova_Striaton_ShowBianca
	call Unova_Striaton_ShowPatioSonhos
	end

Unova_Striaton_EventScript_Sign1::
	msgbox Unova_Striaton_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Unova_Striaton_EventScript_Sign1_Text::
	.string "STRIATON\p"
	.string "Cidade dos três irmãos.$"

Unova_Striaton_EventScript_Sign2::
	msgbox Unova_Striaton_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Unova_Striaton_EventScript_Sign2_Text::
	.string "GINÁSIO DE STRIATON\p"
	.string "LÍDER: CILAN\p"
	.string "Conhecedor de sabores e de tipos!$"

Unova_Striaton_EventScript_GateW::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_ge VAR_RESULT, 1, Unova_Striaton_EventScript_GateW_Open
	msgbox Unova_Striaton_EventScript_GateW_Text, MSGBOX_DEFAULT
	release
	end

Unova_Striaton_EventScript_GateW_Open::
	setflag FLAG_UNOVA_GATE_ROTA3
	goto Regions_EventScript_GateOpens

Unova_Striaton_EventScript_GateW_Text::
	.string "A estrada está em obras.\p"
	.string "Quem tem 1 INSÍGNIA pode passar com\n"
	.string "capacete!$"

Unova_Striaton_EventScript_Npc1::
	msgbox Unova_Striaton_EventScript_Npc1_Text, MSGBOX_NPC
	end

Unova_Striaton_EventScript_Npc1_Text::
	.string "O GINÁSIO é um restaurante. Você luta e\n"
	.string "depois come a sobremesa.$"

Unova_Striaton_EventScript_Npc2::
	msgbox Unova_Striaton_EventScript_Npc2_Text, MSGBOX_NPC
	end

Unova_Striaton_EventScript_Npc2_Text::
	.string "No jardim dos sonhos tem uma fumacinha\n"
	.string "cor-de-rosa!$"

Unova_Striaton_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_PANSAGE, CRY_MODE_NORMAL
	msgbox Unova_Striaton_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Unova_Striaton_EventScript_Pet1_Text::
	.string "Pan! Pansage!$"

Unova_Striaton_ShowBianca::
	goto_if_set FLAG_UNOVA_TALE_BIANCA, Unova_Striaton_HideBianca
	clearflag FLAG_TEMP_14
	return

Unova_Striaton_HideBianca::
	setflag FLAG_TEMP_14
	return

Unova_Striaton_EventScript_TaleBianca::
	lock
	faceplayer
	msgbox Unova_Striaton_EventScript_TaleBianca_Text, MSGBOX_DEFAULT
	goto_if_defeated TRAINER_UNOVA_TALE_BIANCA, Unova_Striaton_EventScript_TaleBianca_F1
	trainerbattle_no_intro TRAINER_UNOVA_TALE_BIANCA, Unova_Striaton_EventScript_TaleBianca_F1_Lose
Unova_Striaton_EventScript_TaleBianca_F1::
	giveitem ITEM_SUPER_POTION, 3
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox Unova_Striaton_EventScript_TaleBianca_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_UNOVA_TALE_BIANCA
	fadescreen FADE_FROM_BLACK
	release
	end

Unova_Striaton_EventScript_TaleBianca_Text::
	.string "BIANCA: Oiê! Eu sou a BIANCA! O CHEREN e\n"
	.string "eu também saímos de NUVEMA hoje.\p"
	.string "Eu já caí duas vezes e perdi o chapéu\n"
	.string "uma. Quer lutar? Prometo não chorar!$"

Unova_Striaton_EventScript_TaleBianca_F1_Lose::
	.string "BIANCA: Ops! Foi tudo tão rápido!$"

Unova_Striaton_EventScript_TaleBianca_After::
	.string "BIANCA: Você e o seu POKéMON combinam\n"
	.string "tanto! Eu também quero ser assim. Toma,\l"
	.string "eu trouxe a mais!$"

Unova_Striaton_ShowPatioSonhos::
	goto_if_set FLAG_UNOVA_TALE_PATIOSONHOS, Unova_Striaton_HidePatioSonhos
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 1, Unova_Striaton_HidePatioSonhos
	clearflag FLAG_TEMP_15
	return

Unova_Striaton_HidePatioSonhos::
	setflag FLAG_TEMP_15
	return

Unova_Striaton_EventScript_TalePatioSonhos::
	lock
	faceplayer
	msgbox Unova_Striaton_EventScript_TalePatioSonhos_Text, MSGBOX_DEFAULT
	goto_if_defeated TRAINER_UNOVA_TALE_PATIO_SONHOS, Unova_Striaton_EventScript_TalePatioSonhos_F1
	trainerbattle_no_intro TRAINER_UNOVA_TALE_PATIO_SONHOS, Unova_Striaton_EventScript_TalePatioSonhos_F1_Lose
Unova_Striaton_EventScript_TalePatioSonhos_F1::
	giveitem ITEM_MOON_STONE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox Unova_Striaton_EventScript_TalePatioSonhos_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_UNOVA_TALE_PATIOSONHOS
	fadescreen FADE_FROM_BLACK
	release
	end

Unova_Striaton_EventScript_TalePatioSonhos_Text::
	.string "PLASMA: Solta a névoa dos sonhos,\n"
	.string "MUNNA! Vai, solta! Chuta ele de novo!\p"
	.string "O quê? É claro que a gente liberta\n"
	.string "POKéMON. Este aqui ainda não entendeu,\l"
	.string "só isso.$"

Unova_Striaton_EventScript_TalePatioSonhos_F1_Lose::
	.string "PLASMA: Isso atrapalha a libertação!$"

Unova_Striaton_EventScript_TalePatioSonhos_After::
	.string "De repente aparece GHETSIS, zangado,\n"
	.string "em dois lugares ao mesmo tempo! Os\l"
	.string "PLASMA fogem aos gritos.\p"
	.string "Era só um sonho: um MUSHARNA protegia o\n"
	.string "filhote. Ele deixa algo para você.$"

