Unova_Mistralton_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Unova_Mistralton_Center_OnTransition
	.byte 0

Unova_Mistralton_Center_OnTransition::
	setrespawn HEAL_LOCATION_UNOVA_MISTRALTON
	end

Unova_Mistralton_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Unova_Mistralton_Center_EventScript_Guest::
	msgbox Unova_Mistralton_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Unova_Mistralton_Center_EventScript_Guest_Text::
	.string "O S.S. MERIDIAN para no cais da primeira\n"
	.string "cidade. De lá se vai a qualquer porto.$"

Unova_Mistralton_Center_EventScript_Guest2::
	msgbox Unova_Mistralton_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Unova_Mistralton_Center_EventScript_Guest2_Text::
	.string "Na MOCHILA, os TM nunca acabam. Pode\n"
	.string "ensinar o mesmo golpe para o time\l"
	.string "inteiro!$"

