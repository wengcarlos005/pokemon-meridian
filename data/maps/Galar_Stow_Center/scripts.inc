Galar_Stow_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Galar_Stow_Center_OnTransition
	.byte 0

Galar_Stow_Center_OnTransition::
	setrespawn HEAL_LOCATION_GALAR_STOW
	end

Galar_Stow_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Galar_Stow_Center_EventScript_Guest::
	msgbox Galar_Stow_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Galar_Stow_Center_EventScript_Guest_Text::
	.string "Eu quero ver o mundo todo antes de\n"
	.string "escolher onde morar.$"

Galar_Stow_Center_EventScript_Guest2::
	msgbox Galar_Stow_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Galar_Stow_Center_EventScript_Guest2_Text::
	.string "Descansar também é treinar. Foi o que a\n"
	.string "enfermeira me disse.$"

