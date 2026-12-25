Unova_Nuvema_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Unova_Nuvema_OnTransition
	.byte 0

Unova_Nuvema_EventScript_Sign1::
	msgbox Unova_Nuvema_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Unova_Nuvema_EventScript_Sign1_Text::
	.string "NUVEMA\p"
	.string "A brisa do mar é o começo de tudo.$"

Unova_Nuvema_OnTransition::
	setflag FLAG_UNOVA_STARTED
	setrespawn HEAL_LOCATION_UNOVA_NUVEMA
	end

Unova_Nuvema_EventScript_Npc1::
	msgbox Unova_Nuvema_EventScript_Npc1_Text, MSGBOX_NPC
	end

Unova_Nuvema_EventScript_Npc1_Text::
	.string "Três amigos saíram daqui no mesmo dia.\n"
	.string "Um deles esqueceu a mochila.$"

Unova_Nuvema_EventScript_Npc2::
	msgbox Unova_Nuvema_EventScript_Npc2_Text, MSGBOX_NPC
	end

Unova_Nuvema_EventScript_Npc2_Text::
	.string "Este mar viu nascer dois heróis. Gêmeos,\n"
	.string "dizem.$"

Unova_Nuvema_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_AUDINO, CRY_MODE_NORMAL
	msgbox Unova_Nuvema_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Unova_Nuvema_EventScript_Pet1_Text::
	.string "Audino! (Escuta o seu coração.)$"

