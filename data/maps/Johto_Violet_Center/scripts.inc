Johto_Violet_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Johto_Violet_Center_OnTransition
	.byte 0

Johto_Violet_Center_OnTransition::
	setrespawn HEAL_LOCATION_JOHTO_VIOLET
	end

Johto_Violet_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

