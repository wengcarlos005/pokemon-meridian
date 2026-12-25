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

