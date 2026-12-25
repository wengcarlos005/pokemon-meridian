Alola_Po_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Alola_Po_OnTransition
	.byte 0

Alola_Po_OnTransition::
	call Alola_Po_ShowNanu
	end

Alola_Po_EventScript_Sign1::
	msgbox Alola_Po_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Alola_Po_EventScript_Sign1_Text::
	.string "PO\p"
	.string "(Pichado: CAVEIRA É VIDA, YO!)$"

Alola_Po_EventScript_Npc1::
	msgbox Alola_Po_EventScript_Npc1_Text, MSGBOX_NPC
	end

Alola_Po_EventScript_Npc1_Text::
	.string "Eu fiquei. Alguém precisava ficar. Quer\n"
	.string "um chá?$"

Alola_Po_EventScript_Npc2::
	msgbox Alola_Po_EventScript_Npc2_Text, MSGBOX_NPC
	end

Alola_Po_EventScript_Npc2_Text::
	.string "Aqui a chuva não para. Nem a música\n"
	.string "alta.$"

Alola_Po_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_GOLISOPOD, CRY_MODE_NORMAL
	msgbox Alola_Po_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Alola_Po_EventScript_Pet1_Text::
	.string "Kssh. (Encosta e finge que não ligou.)$"

Alola_Po_ShowNanu::
	goto_if_set FLAG_ALOLA_TALE_NANU, Alola_Po_HideNanu
	goto_if_unset FLAG_ALOLA_VILLAIN_GONE, Alola_Po_HideNanu
	clearflag FLAG_TEMP_14
	return

Alola_Po_HideNanu::
	setflag FLAG_TEMP_14
	return

Alola_Po_EventScript_TaleNanu::
	lock
	faceplayer
	msgbox Alola_Po_EventScript_TaleNanu_Text, MSGBOX_DEFAULT
	goto_if_defeated TRAINER_ALOLA_TALE_NANU, Alola_Po_EventScript_TaleNanu_F1
	trainerbattle_no_intro TRAINER_ALOLA_TALE_NANU, Alola_Po_EventScript_TaleNanu_F1_Lose
Alola_Po_EventScript_TaleNanu_F1::
	giveitem ITEM_DARKINIUM_Z
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox Alola_Po_EventScript_TaleNanu_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_ALOLA_TALE_NANU
	fadescreen FADE_FROM_BLACK
	release
	end

Alola_Po_EventScript_TaleNanu_Text::
	.string "NANU: Você derrubou o GUZMA. E devolveu\n"
	.string "o YUNGOOS da menina. Que canseira, só de\l"
	.string "ver.\p"
	.string "Eu sou policial aqui. E KAHUNA de ULA\n"
	.string "ULA também, porque o TAPU BULU me\l"
	.string "obrigou.\p"
	.string "Vamos acabar logo com a GRANDE PROVA.$"

Alola_Po_EventScript_TaleNanu_F1_Lose::
	.string "NANU: Era só o que me faltava.$"

Alola_Po_EventScript_TaleNanu_After::
	.string "NANU: Tá bom, tá bom. Leva o cristal.\p"
	.string "Ah, e uma coisa: enquanto você lutava\n"
	.string "em PO, os SKULL levaram a menina loira e\l"
	.string "a bolsa dela. Para a AETHER.\p"
	.string "O garoto GLADION está em MALIE,\n"
	.string "furioso. Vai lá.$"

