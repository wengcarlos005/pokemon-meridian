Unova_Undella_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Unova_Undella_Center_OnTransition
	.byte 0

Unova_Undella_Center_OnTransition::
	setrespawn HEAL_LOCATION_UNOVA_UNDELLA
	end

Unova_Undella_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Unova_Undella_Center_EventScript_Guest::
	msgbox Unova_Undella_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Unova_Undella_Center_EventScript_Guest_Text::
	.string "Eu quero ver o mundo todo antes de\n"
	.string "escolher onde morar.$"

Unova_Undella_Center_EventScript_Guest2::
	msgbox Unova_Undella_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Unova_Undella_Center_EventScript_Guest2_Text::
	.string "Um forasteiro venceu todos os líderes\n"
	.string "ano passado. Usava um boné vermelho.$"

