Galar_Spikemuth_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Galar_Spikemuth_OnTransition
	.byte 0

Galar_Spikemuth_OnTransition::
	call Galar_Spikemuth_ShowMarnieYell
	end

Galar_Spikemuth_EventScript_Sign1::
	msgbox Galar_Spikemuth_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Galar_Spikemuth_EventScript_Sign1_Text::
	.string "SPIKEMUTH\p"
	.string "Sem DYNAMAX. Só barulho!$"

Galar_Spikemuth_EventScript_Sign2::
	msgbox Galar_Spikemuth_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Galar_Spikemuth_EventScript_Sign2_Text::
	.string "GINÁSIO DE SPIKEMUTH\p"
	.string "LÍDER: PIERS\p"
	.string "A voz que não pede bis!$"

Galar_Spikemuth_EventScript_Npc1::
	msgbox Galar_Spikemuth_EventScript_Npc1_Text, MSGBOX_NPC
	end

Galar_Spikemuth_EventScript_Npc1_Text::
	.string "A EQUIPE YELL só quer que a MARNIE\n"
	.string "ganhe. A gente ama a MARNIE!$"

Galar_Spikemuth_EventScript_Npc2::
	msgbox Galar_Spikemuth_EventScript_Npc2_Text, MSGBOX_NPC
	end

Galar_Spikemuth_EventScript_Npc2_Text::
	.string "O presidente mandou todo mundo mudar\n"
	.string "de cidade. O PIERS mandou ele passear.$"

Galar_Spikemuth_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_MORPEKO_HANGRY, CRY_MODE_NORMAL
	msgbox Galar_Spikemuth_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Galar_Spikemuth_EventScript_Pet1_Text::
	.string "Grrr! (Está com fome.)$"

Galar_Spikemuth_ShowMarnieYell::
	goto_if_set FLAG_GALAR_TALE_MARNIEYELL, Galar_Spikemuth_HideMarnieYell
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 6, Galar_Spikemuth_HideMarnieYell
	clearflag FLAG_TEMP_14
	return

Galar_Spikemuth_HideMarnieYell::
	setflag FLAG_TEMP_14
	return

Galar_Spikemuth_EventScript_TaleMarnieYell::
	lock
	faceplayer
	msgbox Galar_Spikemuth_EventScript_TaleMarnieYell_Text, MSGBOX_DEFAULT
	goto_if_defeated TRAINER_GALAR_TALE_MARNIE_YELL, Galar_Spikemuth_EventScript_TaleMarnieYell_F1
	trainerbattle_no_intro TRAINER_GALAR_TALE_MARNIE_YELL, Galar_Spikemuth_EventScript_TaleMarnieYell_F1_Lose
Galar_Spikemuth_EventScript_TaleMarnieYell_F1::
	giveitem ITEM_RARE_CANDY, 2
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox Galar_Spikemuth_EventScript_TaleMarnieYell_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_GALAR_TALE_MARNIEYELL
	fadescreen FADE_FROM_BLACK
	release
	end

Galar_Spikemuth_EventScript_TaleMarnieYell_Text::
	.string "YELL: O portão da cidade está fechado!\n"
	.string "Se ninguém entra, ninguém vence a\l"
	.string "MARNIE!\p"
	.string "...O quê? Ela não pediu isso? É claro que\n"
	.string "não pediu! É SURPRESA!$"

Galar_Spikemuth_EventScript_TaleMarnieYell_F1_Lose::
	.string "YELL: A gente ama você, MARNIE!$"

Galar_Spikemuth_EventScript_TaleMarnieYell_After::
	.string "MARNIE: Já chega, pessoal. Eu quero\n"
	.string "ganhar de verdade.\p"
	.string "YELL: A MARNIE brigou com a gente! Que\n"
	.string "HONRA!$"

