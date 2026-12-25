Sinnoh_Sunyshore_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Sinnoh_Sunyshore_Center_OnTransition
	.byte 0

Sinnoh_Sunyshore_Center_OnTransition::
	setrespawn HEAL_LOCATION_SINNOH_SUNYSHORE
	end

Sinnoh_Sunyshore_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Sinnoh_Sunyshore_Center_EventScript_Guest::
	msgbox Sinnoh_Sunyshore_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Sinnoh_Sunyshore_Center_EventScript_Guest_Text::
	.string "Se a estrada estiver fechada, procure o\n"
	.string "GINÁSIO mais próximo. Sempre funciona.$"

Sinnoh_Sunyshore_Center_EventScript_Guest2::
	msgbox Sinnoh_Sunyshore_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Sinnoh_Sunyshore_Center_EventScript_Guest2_Text::
	.string "Um forasteiro venceu todos os líderes\n"
	.string "ano passado. Usava um boné vermelho.$"

