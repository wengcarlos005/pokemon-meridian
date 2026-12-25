Alola_Hauoli_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Alola_Hauoli_Center_OnTransition
	.byte 0

Alola_Hauoli_Center_OnTransition::
	setrespawn HEAL_LOCATION_ALOLA_HAUOLI
	end

Alola_Hauoli_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Alola_Hauoli_Center_EventScript_Guest::
	msgbox Alola_Hauoli_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Alola_Hauoli_Center_EventScript_Guest_Text::
	.string "Um forasteiro venceu todos os líderes\n"
	.string "ano passado. Usava um boné vermelho.$"

Alola_Hauoli_Center_EventScript_Guest2::
	msgbox Alola_Hauoli_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Alola_Hauoli_Center_EventScript_Guest2_Text::
	.string "Pescar com paciência traz mais do que\n"
	.string "MAGIKARP. Às vezes.$"

