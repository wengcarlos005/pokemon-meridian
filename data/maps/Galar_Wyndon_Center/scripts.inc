Galar_Wyndon_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Galar_Wyndon_Center_OnTransition
	.byte 0

Galar_Wyndon_Center_OnTransition::
	setrespawn HEAL_LOCATION_GALAR_WYNDON
	end

Galar_Wyndon_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Galar_Wyndon_Center_EventScript_Guest::
	msgbox Galar_Wyndon_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Galar_Wyndon_Center_EventScript_Guest_Text::
	.string "Na minha terra, a gente cumprimenta\n"
	.string "batalhando. Vocês também?$"

Galar_Wyndon_Center_EventScript_Guest2::
	msgbox Galar_Wyndon_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Galar_Wyndon_Center_EventScript_Guest2_Text::
	.string "Os treinadores daqui gostam de POKéMON\n"
	.string "de fora. Cuidado com as surpresas!$"

