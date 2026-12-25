Paldea_Poco_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Paldea_Poco_OnTransition
	.byte 0

Paldea_Poco_EventScript_Sign1::
	msgbox Paldea_Poco_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Paldea_Poco_EventScript_Sign1_Text::
	.string "CABO POCO\p"
	.string "Casa, praia e um farol antigo.$"

Paldea_Poco_OnTransition::
	setflag FLAG_PALDEA_STARTED
	setrespawn HEAL_LOCATION_PALDEA_POCO
	end

Paldea_Poco_EventScript_Npc1::
	msgbox Paldea_Poco_EventScript_Npc1_Text, MSGBOX_NPC
	end

Paldea_Poco_EventScript_Npc1_Text::
	.string "Vista do mar todo dia! E sanduíche no\n"
	.string "terraço.$"

Paldea_Poco_EventScript_Npc2::
	msgbox Paldea_Poco_EventScript_Npc2_Text, MSGBOX_NPC
	end

Paldea_Poco_EventScript_Npc2_Text::
	.string "Tem uma caverna na praia. De lá sai um\n"
	.string "rugido... meio triste.$"

Paldea_Poco_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_LECHONK, CRY_MODE_NORMAL
	msgbox Paldea_Poco_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Paldea_Poco_EventScript_Pet1_Text::
	.string "Oinc! (Achou a sua merenda.)$"

