Paldea_Porto_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Paldea_Porto_Center_OnTransition
	.byte 0

Paldea_Porto_Center_OnTransition::
	setrespawn HEAL_LOCATION_PALDEA_PORTO
	end

Paldea_Porto_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Paldea_Porto_Center_EventScript_Guest::
	msgbox Paldea_Porto_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Paldea_Porto_Center_EventScript_Guest_Text::
	.string "Tem gente que atravessa a grama alta\n"
	.string "correndo. Eu prefiro dar bom-dia.$"

Paldea_Porto_Center_EventScript_Guest2::
	msgbox Paldea_Porto_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Paldea_Porto_Center_EventScript_Guest2_Text::
	.string "Um forasteiro venceu todos os líderes\n"
	.string "ano passado. Usava um boné vermelho.$"

