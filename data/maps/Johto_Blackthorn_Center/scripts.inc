Johto_Blackthorn_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Johto_Blackthorn_Center_OnTransition
	.byte 0

Johto_Blackthorn_Center_OnTransition::
	setrespawn HEAL_LOCATION_JOHTO_BLACKTHORN
	end

Johto_Blackthorn_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

