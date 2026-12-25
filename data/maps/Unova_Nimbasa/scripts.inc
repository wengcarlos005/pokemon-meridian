Unova_Nimbasa_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Unova_Nimbasa_OnTransition
	.byte 0

Unova_Nimbasa_OnTransition::
	call Unova_Nimbasa_ShowRodaGigante
	end

Unova_Nimbasa_EventScript_Sign1::
	msgbox Unova_Nimbasa_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Unova_Nimbasa_EventScript_Sign1_Text::
	.string "NIMBASA\p"
	.string "A cidade que não apaga as luzes.$"

Unova_Nimbasa_EventScript_Sign2::
	msgbox Unova_Nimbasa_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Unova_Nimbasa_EventScript_Sign2_Text::
	.string "GINÁSIO DE NIMBASA\p"
	.string "LÍDER: ELESA\p"
	.string "A bela que brilha e dá choque!$"

Unova_Nimbasa_EventScript_GateW::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_ge VAR_RESULT, 4, Unova_Nimbasa_EventScript_GateW_Open
	msgbox Unova_Nimbasa_EventScript_GateW_Text, MSGBOX_DEFAULT
	release
	end

Unova_Nimbasa_EventScript_GateW_Open::
	setflag FLAG_UNOVA_GATE_ROTA5
	goto Regions_EventScript_GateOpens

Unova_Nimbasa_EventScript_GateW_Text::
	.string "Ordem da LIGA: daqui para a frente, só\n"
	.string "com 4 INSÍGNIAs.\p"
	.string "O GINÁSIO mais próximo resolve isso.$"

Unova_Nimbasa_EventScript_GateN::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_ge VAR_RESULT, 7, Unova_Nimbasa_EventScript_GateN_Open
	msgbox Unova_Nimbasa_EventScript_GateN_Text, MSGBOX_DEFAULT
	release
	end

Unova_Nimbasa_EventScript_GateN_Open::
	setflag FLAG_UNOVA_GATE_ROTA9
	goto Regions_EventScript_GateOpens

Unova_Nimbasa_EventScript_GateN_Text::
	.string "Estou contando os treinadores que\n"
	.string "passam.\p"
	.string "Hoje só conto quem tem 7 INSÍGNIAs.$"

Unova_Nimbasa_EventScript_Npc1::
	msgbox Unova_Nimbasa_EventScript_Npc1_Text, MSGBOX_NPC
	end

Unova_Nimbasa_EventScript_Npc1_Text::
	.string "A roda-gigante para lá no alto. Ótimo\n"
	.string "para conversas sérias.$"

Unova_Nimbasa_EventScript_Npc2::
	msgbox Unova_Nimbasa_EventScript_Npc2_Text, MSGBOX_NPC
	end

Unova_Nimbasa_EventScript_Npc2_Text::
	.string "O metrô de batalha sai a cada sete\n"
	.string "vitórias.$"

Unova_Nimbasa_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_EMOLGA, CRY_MODE_NORMAL
	msgbox Unova_Nimbasa_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Unova_Nimbasa_EventScript_Pet1_Text::
	.string "Emol! (Plana até o seu ombro.)$"

Unova_Nimbasa_ShowRodaGigante::
	goto_if_set FLAG_UNOVA_TALE_RODAGIGANTE, Unova_Nimbasa_HideRodaGigante
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 3, Unova_Nimbasa_HideRodaGigante
	clearflag FLAG_TEMP_14
	return

Unova_Nimbasa_HideRodaGigante::
	setflag FLAG_TEMP_14
	return

Unova_Nimbasa_EventScript_TaleRodaGigante::
	lock
	faceplayer
	msgbox Unova_Nimbasa_EventScript_TaleRodaGigante_Text, MSGBOX_DEFAULT
	goto_if_defeated TRAINER_UNOVA_TALE_RODA_GIGANTE, Unova_Nimbasa_EventScript_TaleRodaGigante_F1
	trainerbattle_no_intro TRAINER_UNOVA_TALE_RODA_GIGANTE, Unova_Nimbasa_EventScript_TaleRodaGigante_F1_Lose
Unova_Nimbasa_EventScript_TaleRodaGigante_F1::
	msgbox Unova_Nimbasa_EventScript_TaleRodaGigante_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_UNOVA_TALE_RODAGIGANTE
	fadescreen FADE_FROM_BLACK
	release
	end

Unova_Nimbasa_EventScript_TaleRodaGigante_Text::
	.string "N: Você procura a EQUIPE PLASMA? Venha\n"
	.string "comigo. Da RODA-GIGANTE dá para ver\l"
	.string "longe.\p"
	.string "...\p"
	.string "N: Eu sou o REI da EQUIPE PLASMA.\n"
	.string "GHETSIS me pediu para salvar os\l"
	.string "POKéMON.\p"
	.string "Eu vou deter você aqui, para que os\n"
	.string "meus fujam!$"

Unova_Nimbasa_EventScript_TaleRodaGigante_F1_Lose::
	.string "N: Eu não vi este resultado.$"

Unova_Nimbasa_EventScript_TaleRodaGigante_After::
	.string "N: O futuro que eu vi não muda. Mas\n"
	.string "você... é uma variável.\p"
	.string "Eu vou vencer o CAMPEÃO e fazer todos\n"
	.string "libertarem os seus amigos. Impeça-me,\l"
	.string "se puder.$"

