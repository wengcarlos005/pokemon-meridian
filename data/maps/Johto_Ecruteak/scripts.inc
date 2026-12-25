Johto_Ecruteak_MapScripts::
	.byte 0

Johto_Ecruteak_EventScript_Locked::
	msgbox Regions_Text_Locked, MSGBOX_SIGN
	end

Johto_Ecruteak_EventScript_Sign1::
	msgbox Johto_Ecruteak_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Johto_Ecruteak_EventScript_Sign1_Text::
	.string "TIN TOWER Um pássaro de sete cores já\n"
	.string "pousou no telhado.$"

Johto_Ecruteak_EventScript_Sign2::
	msgbox Johto_Ecruteak_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Johto_Ecruteak_EventScript_Sign2_Text::
	.string "GINÁSIO DE ECRUTEAK CITY LÍDER: MORTY\p"
	.string "O vidente místico do futuro!$"

Johto_Ecruteak_EventScript_Sign3::
	msgbox Johto_Ecruteak_EventScript_Sign3_Text, MSGBOX_SIGN
	end

Johto_Ecruteak_EventScript_Sign3_Text::
	.string "ECRUTEAK CITY Onde o passado encontra\n"
	.string "o presente.$"

Johto_Ecruteak_EventScript_GateW::
	msgbox Johto_Ecruteak_EventScript_GateW_Text, MSGBOX_NPC
	end

Johto_Ecruteak_EventScript_GateW_Text::
	.string "Desculpe! A estrada se partiu com o\n"
	.string "tremor de ontem.\p"
	.string "Só passam TREINADORES fortes: 4\n"
	.string "INSÍGNIAS DE JOHTO.$"

Johto_Ecruteak_EventScript_GateE::
	msgbox Johto_Ecruteak_EventScript_GateE_Text, MSGBOX_NPC
	end

Johto_Ecruteak_EventScript_GateE_Text::
	.string "Desculpe! A estrada se partiu com o\n"
	.string "tremor de ontem.\p"
	.string "Só passam TREINADORES fortes: 6\n"
	.string "INSÍGNIAS DE JOHTO.$"

Johto_Ecruteak_EventScript_Npc1::
	msgbox Johto_Ecruteak_EventScript_Npc1_Text, MSGBOX_NPC
	end

Johto_Ecruteak_EventScript_Npc1_Text::
	.string "Duas torres, dois pássaros. Uma\n"
	.string "queimou. Os três que morreram lá ainda\l"
	.string "correm.$"

Johto_Ecruteak_EventScript_Silver::
	lock
	faceplayer
	msgbox Johto_Ecruteak_EventScript_Silver_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_JOHTO_SILVER_2, Johto_Ecruteak_EventScript_Silver_Lose
	msgbox Johto_Ecruteak_EventScript_Silver_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_SAGA_JOHTO_SILVER_2
	fadescreen FADE_FROM_BLACK
	release
	end

Johto_Ecruteak_EventScript_Silver_Intro::
	.string "Você de novo. Essa música na torre… meu\n"
	.string "pai cantarolava isso.\p"
	.string "Esqueça o que eu disse. Batalha!$"

Johto_Ecruteak_EventScript_Silver_Lose::
	.string "Por quê? Eu exigi tanto deles…$"

Johto_Ecruteak_EventScript_Silver_After::
	.string "SILVER: Um homem de capa disse que não\n"
	.string "amo os meus POKéMON.\p"
	.string "O que ele sabe disso?$"

