Orange_Navel_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Orange_Navel_Center_OnTransition
	.byte 0

Orange_Navel_Center_OnTransition::
	setrespawn HEAL_LOCATION_ORANGE_NAVEL
	end

Orange_Navel_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Orange_Navel_Center_EventScript_Guest::
	msgbox Orange_Navel_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Orange_Navel_Center_EventScript_Guest_Text::
	.string "Pescar com paciência traz mais do que\n"
	.string "MAGIKARP. Às vezes.$"

Orange_Navel_Center_EventScript_Guest2::
	msgbox Orange_Navel_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Orange_Navel_Center_EventScript_Guest2_Text::
	.string "Tem gente que atravessa a grama alta\n"
	.string "correndo. Eu prefiro dar bom-dia.$"

