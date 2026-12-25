Alola_Paniola_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Alola_Paniola_OnTransition
	.byte 0

Alola_Paniola_OnTransition::
	call Alola_Paniola_ShowGladion
	end

Alola_Paniola_EventScript_Locked::
	msgbox Regions_Text_Locked, MSGBOX_SIGN
	end

Alola_Paniola_EventScript_Sign1::
	msgbox Alola_Paniola_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Alola_Paniola_EventScript_Sign1_Text::
	.string "PANIOLA\p"
	.string "Leite fresco e poeira.$"

Alola_Paniola_EventScript_Sign2::
	msgbox Alola_Paniola_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Alola_Paniola_EventScript_Sign2_Text::
	.string "PROVA DA SELVA\p"
	.string "CAPITÃ: MALLOW\p"
	.string "Chef de cozinha perigosa!$"

Alola_Paniola_EventScript_GateN::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_ge VAR_RESULT, 3, Alola_Paniola_EventScript_GateN_Open
	msgbox Alola_Paniola_EventScript_GateN_Text, MSGBOX_DEFAULT
	release
	end

Alola_Paniola_EventScript_GateN_Open::
	setflag FLAG_ALOLA_GATE_ROTA8
	goto Regions_EventScript_GateOpens

Alola_Paniola_EventScript_GateN_Text::
	.string "A trilha é perigosa depois daqui.\p"
	.string "Volte com 3 INSÍGNIAs e eu abro com\n"
	.string "prazer.$"

Alola_Paniola_EventScript_Npc1::
	msgbox Alola_Paniola_EventScript_Npc1_Text, MSGBOX_NPC
	end

Alola_Paniola_EventScript_Npc1_Text::
	.string "A sopa da MALLOW atrai POKéMON\n"
	.string "gigantes. E espanta gente.$"

Alola_Paniola_EventScript_Npc2::
	msgbox Alola_Paniola_EventScript_Npc2_Text, MSGBOX_NPC
	end

Alola_Paniola_EventScript_Npc2_Text::
	.string "O VULCÃO WELA dorme ali atrás. Dorme de\n"
	.string "um olho só.$"

Alola_Paniola_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_MUDBRAY, CRY_MODE_NORMAL
	msgbox Alola_Paniola_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Alola_Paniola_EventScript_Pet1_Text::
	.string "Hiiin! (Puxa a carroça e mais três.)$"

Alola_Paniola_ShowGladion::
	goto_if_set FLAG_ALOLA_TALE_GLADION, Alola_Paniola_HideGladion
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 2, Alola_Paniola_HideGladion
	clearflag FLAG_TEMP_14
	return

Alola_Paniola_HideGladion::
	setflag FLAG_TEMP_14
	return

Alola_Paniola_EventScript_TaleGladion::
	lock
	faceplayer
	msgbox Alola_Paniola_EventScript_TaleGladion_Text, MSGBOX_DEFAULT
	goto_if_defeated TRAINER_ALOLA_TALE_GLADION, Alola_Paniola_EventScript_TaleGladion_F1
	trainerbattle_no_intro TRAINER_ALOLA_TALE_GLADION, Alola_Paniola_EventScript_TaleGladion_F1_Lose
Alola_Paniola_EventScript_TaleGladion_F1::
	msgbox Alola_Paniola_EventScript_TaleGladion_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_ALOLA_TALE_GLADION
	fadescreen FADE_FROM_BLACK
	release
	end

Alola_Paniola_EventScript_TaleGladion_Text::
	.string "GLADION: ...Eu sou o GLADION. A EQUIPE\n"
	.string "SKULL me paga para fazer o serviço\l"
	.string "sujo.\p"
	.string "O meu parceiro foi feito num laboratório\n"
	.string "e jogado fora. Nós dois só temos um ao\l"
	.string "outro.\p"
	.string "Fique na minha frente.$"

Alola_Paniola_EventScript_TaleGladion_F1_Lose::
	.string "GLADION: Isso não prova nada.$"

Alola_Paniola_EventScript_TaleGladion_After::
	.string "GLADION: Hm. Você não machucou o NULO\n"
	.string "mais do que precisava.\p"
	.string "Escute: cuide da menina da bolsa. Se\n"
	.string "aquele POKéMON sofrer, o céu se abre.$"

