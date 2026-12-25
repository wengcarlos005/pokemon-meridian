Sinnoh_Sandgem_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Sinnoh_Sandgem_OnTransition
	.byte 0

Sinnoh_Sandgem_EventScript_Sign1::
	msgbox Sinnoh_Sandgem_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Sinnoh_Sandgem_EventScript_Sign1_Text::
	.string "SANDGEM\p"
	.string "Cidade de areia.$"

Sinnoh_Sandgem_OnTransition::
	setflag FLAG_SINNOH_STARTED
	setrespawn HEAL_LOCATION_SINNOH_SANDGEM
	end

Sinnoh_Sandgem_EventScript_Npc1::
	msgbox Sinnoh_Sandgem_EventScript_Npc1_Text, MSGBOX_NPC
	end

Sinnoh_Sandgem_EventScript_Npc1_Text::
	.string "O professor ROWAN não morde. O BIDOOF\n"
	.string "dele, sim!$"

Sinnoh_Sandgem_EventScript_Npc2::
	msgbox Sinnoh_Sandgem_EventScript_Npc2_Text, MSGBOX_NPC
	end

Sinnoh_Sandgem_EventScript_Npc2_Text::
	.string "Daqui se vê o navio e a floresta ao\n"
	.string "mesmo tempo. Que sorte a minha.$"

Sinnoh_Sandgem_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_BIDOOF, CRY_MODE_NORMAL
	msgbox Sinnoh_Sandgem_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Sinnoh_Sandgem_EventScript_Pet1_Text::
	.string "Bi! Bidoof!$"

