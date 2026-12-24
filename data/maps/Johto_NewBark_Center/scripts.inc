Johto_NewBark_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Johto_NewBark_Center_OnTransition
	.byte 0

Johto_NewBark_Center_OnTransition::
	setrespawn HEAL_LOCATION_JOHTO_NEW_BARK
	end

Johto_NewBark_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

