Johto_SilverPath_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Johto_SilverPath_Center_OnTransition
	.byte 0

Johto_SilverPath_Center_OnTransition::
	setrespawn HEAL_LOCATION_JOHTO_SILVER_PATH
	end

Johto_SilverPath_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

