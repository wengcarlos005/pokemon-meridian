Hisui_Campos2_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Hisui_Campos2_OnTransition
	.byte 0

Hisui_Campos2_OnTransition::
	call Hisui_Campos2_ShowKleavor
	end

Hisui_Campos2_EventScript_Sign1::
	msgbox Hisui_Campos2_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Hisui_Campos2_EventScript_Sign1_Text::
	.string "MATA DA ÁRVORE GRANDE\p"
	.string "Machados cortam sozinhos.$"

Hisui_Campos2_EventScript_Rival::
	lock
	faceplayer
	msgbox Hisui_Campos2_EventScript_Rival_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_HISUI_RIVAL_1, Hisui_Campos2_EventScript_Rival_Lose
	msgbox Hisui_Campos2_EventScript_Rival_After, MSGBOX_DEFAULT
	giveitem ITEM_MAWILITE
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_HISUI_RIVAL_1
	fadescreen FADE_FROM_BLACK
	release
	end

Hisui_Campos2_EventScript_Rival_Intro::
	.string "AKARI: Eu sou a AKARI, da EQUIPE DE\n"
	.string "PESQUISA! Era eu a novata até ontem!\p"
	.string "Me mostra como você joga a bola? A\n"
	.string "minha sempre cai no meu pé.$"

Hisui_Campos2_EventScript_Rival_Lose::
	.string "AKARI: No pé de novo!$"

Hisui_Campos2_EventScript_Rival_After::
	.string "AKARI: Anotei tudo! Quer dizer, quase\n"
	.string "tudo. Fica com isto!$"

Hisui_Campos2_EventScript_T1::
	trainerbattle_single TRAINER_HISUI_CAMPOS2_T1, Hisui_Campos2_EventScript_T1_Intro, Hisui_Campos2_EventScript_T1_Lose
	msgbox Hisui_Campos2_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Hisui_Campos2_EventScript_T1_Intro::
	.string "Escute o chão. Ele conta quem vem\n"
	.string "vindo.$"

Hisui_Campos2_EventScript_T1_Lose::
	.string "Ele não contou que era você.$"

Hisui_Campos2_EventScript_T1_After::
	.string "Agora ele diz que está na hora do\n"
	.string "lanche.$"

Hisui_Campos2_EventScript_T2::
	trainerbattle_single TRAINER_HISUI_CAMPOS2_T2, Hisui_Campos2_EventScript_T2_Intro, Hisui_Campos2_EventScript_T2_Lose
	msgbox Hisui_Campos2_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Hisui_Campos2_EventScript_T2_Intro::
	.string "Este lugar é meu ponto de treino!$"

Hisui_Campos2_EventScript_T2_Lose::
	.string "Tudo bem, a gente divide.$"

Hisui_Campos2_EventScript_T2_After::
	.string "A vista daqui compensa qualquer\n"
	.string "derrota.$"

Hisui_Campos2_EventScript_T3::
	trainerbattle_single TRAINER_HISUI_CAMPOS2_T3, Hisui_Campos2_EventScript_T3_Intro, Hisui_Campos2_EventScript_T3_Lose
	msgbox Hisui_Campos2_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Hisui_Campos2_EventScript_T3_Intro::
	.string "O vento virou. Sinal de batalha!$"

Hisui_Campos2_EventScript_T3_Lose::
	.string "Virou para o seu lado.$"

Hisui_Campos2_EventScript_T3_After::
	.string "Quando ele vira de novo, me avisa.$"

Hisui_Campos2_EventScript_Item1::
	finditem ITEM_BLACK_AUGURITE
	end

Hisui_Campos2_EventScript_Item2::
	finditem ITEM_SILVER_POWDER
	end

Hisui_Campos2_ShowKleavor::
	goto_if_set FLAG_HISUI_TALE_KLEAVOR, Hisui_Campos2_HideKleavor
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 1, Hisui_Campos2_HideKleavor
	clearflag FLAG_TEMP_14
	return

Hisui_Campos2_HideKleavor::
	setflag FLAG_TEMP_14
	return

Hisui_Campos2_EventScript_TaleKleavor::
	lock
	faceplayer
	msgbox Hisui_Campos2_EventScript_TaleKleavor_Text, MSGBOX_DEFAULT
	giveitem ITEM_BLACK_AUGURITE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox Hisui_Campos2_EventScript_TaleKleavor_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_HISUI_TALE_KLEAVOR
	fadescreen FADE_FROM_BLACK
	release
	end

Hisui_Campos2_EventScript_TaleKleavor_Text::
	.string "LIAN: O NOBRE dos bosques, o KLEAVOR,\n"
	.string "está dourado e em FÚRIA! Um raio caiu da\l"
	.string "fenda em cima dele!\p"
	.string "Eu sou o guardião dele. Dói tanto ver\n"
	.string "assim... Acalme-o, por favor!$"

Hisui_Campos2_EventScript_TaleKleavor_After::
	.string "A luz dourada se desfaz. O KLEAVOR\n"
	.string "abaixa os machados e olha para LIAN.\p"
	.string "LIAN: Ele voltou! Obrigado, gente do\n"
	.string "céu!$"

