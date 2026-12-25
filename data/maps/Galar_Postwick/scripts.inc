Galar_Postwick_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Galar_Postwick_OnTransition
	.byte 0

Galar_Postwick_EventScript_Sign1::
	msgbox Galar_Postwick_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Galar_Postwick_EventScript_Sign1_Text::
	.string "POSTWICK\p"
	.string "Pastos, neblina e sonhos grandes.$"

Galar_Postwick_OnTransition::
	setflag FLAG_GALAR_STARTED
	setrespawn HEAL_LOCATION_GALAR_POSTWICK
	end

Galar_Postwick_EventScript_Npc1::
	msgbox Galar_Postwick_EventScript_Npc1_Text, MSGBOX_NPC
	end

Galar_Postwick_EventScript_Npc1_Text::
	.string "O campeão LEON nasceu aqui. Ele se\n"
	.string "perdeu até no quintal.$"

Galar_Postwick_EventScript_Npc2::
	msgbox Galar_Postwick_EventScript_Npc2_Text, MSGBOX_NPC
	end

Galar_Postwick_EventScript_Npc2_Text::
	.string "Não entre no BOSQUE DORMENTE! A\n"
	.string "neblina devolve a pessoa trocada.$"

Galar_Postwick_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_WOOLOO, CRY_MODE_NORMAL
	msgbox Galar_Postwick_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Galar_Postwick_EventScript_Pet1_Text::
	.string "Bééé! (Rola em vez de andar.)$"

