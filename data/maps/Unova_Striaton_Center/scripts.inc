Unova_Striaton_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Unova_Striaton_Center_OnTransition
	.byte 0

Unova_Striaton_Center_OnTransition::
	setrespawn HEAL_LOCATION_UNOVA_STRIATON
	end

Unova_Striaton_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Unova_Striaton_Center_EventScript_Guest::
	msgbox Unova_Striaton_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Unova_Striaton_Center_EventScript_Guest_Text::
	.string "Tem gente que atravessa a grama alta\n"
	.string "correndo. Eu prefiro dar bom-dia.$"

Unova_Striaton_Center_EventScript_Guest2::
	msgbox Unova_Striaton_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Unova_Striaton_Center_EventScript_Guest2_Text::
	.string "Um POKéMON de outra região sempre\n"
	.string "estranha o clima. Mas eles se adaptam\l"
	.string "rápido.$"

