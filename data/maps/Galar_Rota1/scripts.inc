Galar_Rota1_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Galar_Rota1_OnTransition
	.byte 0

Galar_Rota1_OnTransition::
	call Galar_Rota1_ShowFlorestaSono
	end

Galar_Rota1_EventScript_Sign1::
	msgbox Galar_Rota1_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Galar_Rota1_EventScript_Sign1_Text::
	.string "ROTA 1\p"
	.string "Norte: MOTOSTOKE. Cuidado, ovelhas\n"
	.string "rolando!$"

Galar_Rota1_EventScript_T1::
	trainerbattle_single TRAINER_GALAR_ROTA1_T1, Galar_Rota1_EventScript_T1_Intro, Galar_Rota1_EventScript_T1_Lose
	msgbox Galar_Rota1_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Galar_Rota1_EventScript_T1_Intro::
	.string "Eu coleciono batalhas. Faltava a sua!$"

Galar_Rota1_EventScript_T1_Lose::
	.string "Essa vai para a parte triste do álbum.$"

Galar_Rota1_EventScript_T1_After::
	.string "Página doze: você, sorrindo.$"

Galar_Rota1_EventScript_T2::
	trainerbattle_single TRAINER_GALAR_ROTA1_T2, Galar_Rota1_EventScript_T2_Intro, Galar_Rota1_EventScript_T2_Lose
	msgbox Galar_Rota1_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Galar_Rota1_EventScript_T2_Intro::
	.string "O meu parceiro veio de muito longe,\n"
	.string "sabia?$"

Galar_Rota1_EventScript_T2_Lose::
	.string "Ele estranhou o clima.$"

Galar_Rota1_EventScript_T2_After::
	.string "Um dia volto com ele para a terra dele.$"

Galar_Rota1_EventScript_T3::
	trainerbattle_single TRAINER_GALAR_ROTA1_T3, Galar_Rota1_EventScript_T3_Intro, Galar_Rota1_EventScript_T3_Lose
	msgbox Galar_Rota1_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Galar_Rota1_EventScript_T3_Intro::
	.string "Escute o chão. Ele conta quem vem\n"
	.string "vindo.$"

Galar_Rota1_EventScript_T3_Lose::
	.string "Ele não contou que era você.$"

Galar_Rota1_EventScript_T3_After::
	.string "Agora ele diz que está na hora do\n"
	.string "lanche.$"

Galar_Rota1_EventScript_Item1::
	finditem ITEM_POTION
	end

Galar_Rota1_EventScript_Item2::
	finditem ITEM_LEMONADE
	end

Galar_Rota1_ShowFlorestaSono::
	goto_if_set FLAG_GALAR_TALE_FLORESTASONO, Galar_Rota1_HideFlorestaSono
	clearflag FLAG_TEMP_14
	return

Galar_Rota1_HideFlorestaSono::
	setflag FLAG_TEMP_14
	return

Galar_Rota1_EventScript_TaleFlorestaSono::
	lock
	faceplayer
	msgbox Galar_Rota1_EventScript_TaleFlorestaSono_Text, MSGBOX_DEFAULT
	giveitem ITEM_GREAT_BALL, 10
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	playmoncry SPECIES_ZACIAN_HERO, CRY_MODE_ENCOUNTER
	msgbox Galar_Rota1_EventScript_TaleFlorestaSono_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_GALAR_TALE_FLORESTASONO
	fadescreen FADE_FROM_BLACK
	release
	end

Galar_Rota1_EventScript_TaleFlorestaSono_Text::
	.string "HOP: Um WOOLOO entrou na FLORESTA DO\n"
	.string "SONO! Ninguém pode entrar lá!\p"
	.string "Vem comigo, rápido! ...Que neblina. Não\n"
	.string "vejo a minha mão.\p"
	.string "Um lobo enorme sai da névoa. Os golpes\n"
	.string "de vocês o atravessam, como se ele\l"
	.string "fosse de ar. Ele uiva!$"

Galar_Rota1_EventScript_TaleFlorestaSono_After::
	.string "HOP: Eu desmaiei? Você também?\p"
	.string "O meu irmão, o LEON, achou a gente. Ele\n"
	.string "nem brigou! Ele disse que a gente foi\l"
	.string "corajoso.\p"
	.string "Toma, ele mandou para nós dois. Vamos\n"
	.string "ser rivais!$"

