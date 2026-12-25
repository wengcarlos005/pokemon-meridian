Kalos_Aquacorde_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Kalos_Aquacorde_OnTransition
	.byte 0

Kalos_Aquacorde_EventScript_Sign1::
	msgbox Kalos_Aquacorde_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Kalos_Aquacorde_EventScript_Sign1_Text::
	.string "AQUACORDE\p"
	.string "Vila que ouve o rio.$"

Kalos_Aquacorde_OnTransition::
	call Kalos_Aquacorde_ShowAmigos
	setflag FLAG_KALOS_STARTED
	setrespawn HEAL_LOCATION_KALOS_AQUACORDE
	end

Kalos_Aquacorde_EventScript_Npc1::
	msgbox Kalos_Aquacorde_EventScript_Npc1_Text, MSGBOX_NPC
	end

Kalos_Aquacorde_EventScript_Npc1_Text::
	.string "Bonjour! Um CROISSANT? Ops, comi o\n"
	.string "último.$"

Kalos_Aquacorde_EventScript_Npc2::
	msgbox Kalos_Aquacorde_EventScript_Npc2_Text, MSGBOX_NPC
	end

Kalos_Aquacorde_EventScript_Npc2_Text::
	.string "O meu vizinho de VANIVILLE monta um\n"
	.string "RHYHORN de corrida!$"

Kalos_Aquacorde_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_FLETCHLING, CRY_MODE_NORMAL
	msgbox Kalos_Aquacorde_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Kalos_Aquacorde_EventScript_Pet1_Text::
	.string "Flet! Flet! (Acorda a vila inteira.)$"

Kalos_Aquacorde_ShowAmigos::
	goto_if_set FLAG_KALOS_TALE_AMIGOS, Kalos_Aquacorde_HideAmigos
	clearflag FLAG_TEMP_14
	return

Kalos_Aquacorde_HideAmigos::
	setflag FLAG_TEMP_14
	return

Kalos_Aquacorde_EventScript_TaleAmigos::
	lock
	faceplayer
	msgbox Kalos_Aquacorde_EventScript_TaleAmigos_Text, MSGBOX_DEFAULT
	giveitem ITEM_POKE_BALL, 10
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox Kalos_Aquacorde_EventScript_TaleAmigos_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_KALOS_TALE_AMIGOS
	fadescreen FADE_FROM_BLACK
	release
	end

Kalos_Aquacorde_EventScript_TaleAmigos_Text::
	.string "SHAUNA: Oi! Você é o vizinho novo? Eu\n"
	.string "sou a SHAUNA! Aqueles são o TIERNO, que\l"
	.string "dança, e o TREVOR, que fala baixinho.\p"
	.string "O professor SYCAMORE chamou nós cinco!\n"
	.string "Quem chegar por último paga o sorvete!$"

Kalos_Aquacorde_EventScript_TaleAmigos_After::
	.string "SHAUNA: Eu quero juntar lembranças,\n"
	.string "muitas! Você já é uma. Toma!$"

