Kalos_Anistar_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Kalos_Anistar_Center_OnTransition
	.byte 0

Kalos_Anistar_Center_OnTransition::
	setrespawn HEAL_LOCATION_KALOS_ANISTAR
	end

Kalos_Anistar_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Kalos_Anistar_Center_EventScript_Guest::
	msgbox Kalos_Anistar_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Kalos_Anistar_Center_EventScript_Guest_Text::
	.string "Na minha terra, a gente cumprimenta\n"
	.string "batalhando. Vocês também?$"

Kalos_Anistar_Center_EventScript_Guest2::
	msgbox Kalos_Anistar_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Kalos_Anistar_Center_EventScript_Guest2_Text::
	.string "Tem gente que atravessa a grama alta\n"
	.string "correndo. Eu prefiro dar bom-dia.$"

