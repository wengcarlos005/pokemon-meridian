Sinnoh_Eterna_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Sinnoh_Eterna_Center_OnTransition
	.byte 0

Sinnoh_Eterna_Center_OnTransition::
	setrespawn HEAL_LOCATION_SINNOH_ETERNA
	end

Sinnoh_Eterna_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Sinnoh_Eterna_Center_EventScript_Guest::
	msgbox Sinnoh_Eterna_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Sinnoh_Eterna_Center_EventScript_Guest_Text::
	.string "Dizem que as lendas só aparecem para\n"
	.string "quem já provou o seu valor.$"

Sinnoh_Eterna_Center_EventScript_Guest2::
	msgbox Sinnoh_Eterna_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Sinnoh_Eterna_Center_EventScript_Guest2_Text::
	.string "Os treinadores daqui gostam de POKéMON\n"
	.string "de fora. Cuidado com as surpresas!$"

