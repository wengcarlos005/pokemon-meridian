Alola_Iki_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Alola_Iki_OnTransition
	.byte 0

Alola_Iki_EventScript_Sign1::
	msgbox Alola_Iki_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Alola_Iki_EventScript_Sign1_Text::
	.string "IKI\p"
	.string "ALOLA! Bem-vindo a MELEMELE.$"

Alola_Iki_OnTransition::
	setflag FLAG_ALOLA_STARTED
	setrespawn HEAL_LOCATION_ALOLA_IKI
	end

Alola_Iki_EventScript_Npc1::
	msgbox Alola_Iki_EventScript_Npc1_Text, MSGBOX_NPC
	end

Alola_Iki_EventScript_Npc1_Text::
	.string "O TAPU KOKO escolhe os corajosos. Ou os\n"
	.string "distraídos. Ele é meio imprevisível.$"

Alola_Iki_EventScript_Npc2::
	msgbox Alola_Iki_EventScript_Npc2_Text, MSGBOX_NPC
	end

Alola_Iki_EventScript_Npc2_Text::
	.string "O festival é de noite. O meu POKéMON\n"
	.string "dança melhor que eu.$"

Alola_Iki_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_ROCKRUFF, CRY_MODE_NORMAL
	msgbox Alola_Iki_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Alola_Iki_EventScript_Pet1_Text::
	.string "Au! Au! (Esfrega as pedrinhas na sua\n"
	.string "perna.)$"

