Paldea_Mesagoza_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Paldea_Mesagoza_OnTransition
	.byte 0

Paldea_Mesagoza_OnTransition::
	call Paldea_Mesagoza_ShowCassiopeia
	end

Paldea_Mesagoza_EventScript_Locked::
	msgbox Regions_Text_Locked, MSGBOX_SIGN
	end

Paldea_Mesagoza_EventScript_Sign1::
	msgbox Paldea_Mesagoza_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Paldea_Mesagoza_EventScript_Sign1_Text::
	.string "MESAGOZA\p"
	.string "Todas as estradas saem daqui.$"

Paldea_Mesagoza_EventScript_Sign2::
	msgbox Paldea_Mesagoza_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Paldea_Mesagoza_EventScript_Sign2_Text::
	.string "ACADEMIA\p"
	.string "A escadaria tem 117 degraus. Boa aula!$"

Paldea_Mesagoza_EventScript_GateE::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_ge VAR_RESULT, 1, Paldea_Mesagoza_EventScript_GateE_Open
	msgbox Paldea_Mesagoza_EventScript_GateE_Text, MSGBOX_DEFAULT
	release
	end

Paldea_Mesagoza_EventScript_GateE_Open::
	setflag FLAG_PALDEA_GATE_SUL3
	goto Regions_EventScript_GateOpens

Paldea_Mesagoza_EventScript_GateE_Text::
	.string "Caiu uma pedra enorme no caminho.\p"
	.string "Estamos tirando! Com 1 INSÍGNIA você\n"
	.string "ajuda a gente.$"

Paldea_Mesagoza_EventScript_GateN::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_ge VAR_RESULT, 8, Paldea_Mesagoza_EventScript_GateN_Open
	msgbox Paldea_Mesagoza_EventScript_GateN_Text, MSGBOX_DEFAULT
	release
	end

Paldea_Mesagoza_EventScript_GateN_Open::
	setflag FLAG_PALDEA_GATE_CRATERA
	goto Regions_EventScript_GateOpens

Paldea_Mesagoza_EventScript_GateN_Text::
	.string "Estou contando os treinadores que\n"
	.string "passam.\p"
	.string "Hoje só conto quem tem 8 INSÍGNIAs.$"

Paldea_Mesagoza_EventScript_Npc1::
	msgbox Paldea_Mesagoza_EventScript_Npc1_Text, MSGBOX_NPC
	end

Paldea_Mesagoza_EventScript_Npc1_Text::
	.string "Cheguei atrasada por causa da escada.\n"
	.string "De novo.$"

Paldea_Mesagoza_EventScript_Npc2::
	msgbox Paldea_Mesagoza_EventScript_Npc2_Text, MSGBOX_NPC
	end

Paldea_Mesagoza_EventScript_Npc2_Text::
	.string "Oeste: CORTONDO. Leste: ARTAZON. Norte:\n"
	.string "a CRATERA, mas é proibido.$"

Paldea_Mesagoza_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_FIDOUGH, CRY_MODE_NORMAL
	msgbox Paldea_Mesagoza_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Paldea_Mesagoza_EventScript_Pet1_Text::
	.string "Au! (Cheira a pão quente.)$"

Paldea_Mesagoza_ShowCassiopeia::
	goto_if_set FLAG_PALDEA_TALE_CASSIOPEIA, Paldea_Mesagoza_HideCassiopeia
	goto_if_unset FLAG_PALDEA_TALE_ERI, Paldea_Mesagoza_HideCassiopeia
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 6, Paldea_Mesagoza_HideCassiopeia
	clearflag FLAG_TEMP_14
	return

Paldea_Mesagoza_HideCassiopeia::
	setflag FLAG_TEMP_14
	return

Paldea_Mesagoza_EventScript_TaleCassiopeia::
	lock
	faceplayer
	msgbox Paldea_Mesagoza_EventScript_TaleCassiopeia_Text, MSGBOX_DEFAULT
	goto_if_defeated TRAINER_PALDEA_TALE_CASSIOPEIA, Paldea_Mesagoza_EventScript_TaleCassiopeia_F1
	trainerbattle_no_intro TRAINER_PALDEA_TALE_CASSIOPEIA, Paldea_Mesagoza_EventScript_TaleCassiopeia_F1_Lose
Paldea_Mesagoza_EventScript_TaleCassiopeia_F1::
	giveitem ITEM_RARE_CANDY, 5
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	giveitem ITEM_LINKING_CORD, 3
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox Paldea_Mesagoza_EventScript_TaleCassiopeia_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_PALDEA_TALE_CASSIOPEIA
	fadescreen FADE_FROM_BLACK
	release
	end

Paldea_Mesagoza_EventScript_TaleCassiopeia_Text::
	.string "O pátio da ACADEMIA está vazio. Uma\n"
	.string "menina de óculos aperta uma mochila de\l"
	.string "EEVEE.\p"
	.string "PENNY: ...Sou eu. Eu sou a CASSIOPEIA. E\n"
	.string "sou a CHEFONA da STAR.\p"
	.string "Eu pedi para você acabar com ela,\n"
	.string "porque eles não me ouviam mais. Falta\l"
	.string "uma pessoa só. Eu.$"

Paldea_Mesagoza_EventScript_TaleCassiopeia_F1_Lose::
	.string "PENNY: Obrigada...$"

Paldea_Mesagoza_EventScript_TaleCassiopeia_After::
	.string "PENNY: Eu perdi. Então a STAR acabou...\p"
	.string "GIACOMO, MELA, ATTICUS, ORTEGA e ERI\n"
	.string "aparecem no portão. Eles ouviram tudo.\p"
	.string "Ninguém fala. Eles só abraçam a menina,\n"
	.string "todos juntos.\p"
	.string "PENNY: O diretor deixou a gente ficar.\n"
	.string "Agora eu vou com você para a ÁREA ZERO.\l"
	.string "É sério.$"

