Unova_Undella_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Unova_Undella_OnTransition
	.byte 0

Unova_Undella_OnTransition::
	call Unova_Undella_ShowAlderVolta
	end

Unova_Undella_EventScript_Sign1::
	msgbox Unova_Undella_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Unova_Undella_EventScript_Sign1_Text::
	.string "UNDELLA\p"
	.string "Férias, mar e ruínas submersas.$"

Unova_Undella_EventScript_Npc1::
	msgbox Unova_Undella_EventScript_Npc1_Text, MSGBOX_NPC
	end

Unova_Undella_EventScript_Npc1_Text::
	.string "Debaixo da baía há um templo. Na parede\n"
	.string "está escrito: rei.$"

Unova_Undella_EventScript_Npc2::
	msgbox Unova_Undella_EventScript_Npc2_Text, MSGBOX_NPC
	end

Unova_Undella_EventScript_Npc2_Text::
	.string "A CYNTHIA de SINNOH passa o verão aqui.\n"
	.string "Ela treina mais que descansa!$"

Unova_Undella_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_FRILLISH, CRY_MODE_NORMAL
	msgbox Unova_Undella_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Unova_Undella_EventScript_Pet1_Text::
	.string "Friii... (Todo cor-de-rosa.)$"

Unova_Undella_ShowAlderVolta::
	goto_if_set FLAG_UNOVA_TALE_ALDERVOLTA, Unova_Undella_HideAlderVolta
	goto_if_unset FLAG_SYS_GAME_CLEAR, Unova_Undella_HideAlderVolta
	clearflag FLAG_TEMP_14
	return

Unova_Undella_HideAlderVolta::
	setflag FLAG_TEMP_14
	return

Unova_Undella_EventScript_TaleAlderVolta::
	lock
	faceplayer
	msgbox Unova_Undella_EventScript_TaleAlderVolta_Text, MSGBOX_DEFAULT
	goto_if_defeated TRAINER_UNOVA_TALE_ALDER_VOLTA, Unova_Undella_EventScript_TaleAlderVolta_F1
	trainerbattle_no_intro TRAINER_UNOVA_TALE_ALDER_VOLTA, Unova_Undella_EventScript_TaleAlderVolta_F1_Lose
Unova_Undella_EventScript_TaleAlderVolta_F1::
	giveitem ITEM_RARE_CANDY, 5
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox Unova_Undella_EventScript_TaleAlderVolta_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_UNOVA_TALE_ALDERVOLTA
	fadescreen FADE_FROM_BLACK
	release
	end

Unova_Undella_EventScript_TaleAlderVolta_Text::
	.string "ALDER: Então o N voou para longe, atrás\n"
	.string "dele mesmo. E você ficou com a coroa.\p"
	.string "Eu era o CAMPEÃO antes de o N me vencer.\n"
	.string "Hoje eu só quero uma luta sem o mundo\l"
	.string "nas costas.\p"
	.string "Topa?$"

Unova_Undella_EventScript_TaleAlderVolta_F1_Lose::
	.string "ALDER: Bravo! BRAVO!$"

Unova_Undella_EventScript_TaleAlderVolta_After::
	.string "ALDER: Que alegria! O meu primeiro\n"
	.string "parceiro ia gostar de você.\p"
	.string "A CYNTHIA também passa o verão por\n"
	.string "aqui. Cuidado com ela!$"

