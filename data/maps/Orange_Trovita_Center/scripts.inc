Orange_Trovita_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Orange_Trovita_Center_OnTransition
	.byte 0

Orange_Trovita_Center_OnTransition::
	setrespawn HEAL_LOCATION_ORANGE_TROVITA
	end

Orange_Trovita_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Orange_Trovita_Center_EventScript_Guest::
	msgbox Orange_Trovita_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Orange_Trovita_Center_EventScript_Guest_Text::
	.string "Um forasteiro venceu todos os líderes\n"
	.string "ano passado. Usava um boné vermelho.$"

Orange_Trovita_Center_EventScript_Guest2::
	msgbox Orange_Trovita_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Orange_Trovita_Center_EventScript_Guest2_Text::
	.string "Na minha terra, a gente cumprimenta\n"
	.string "batalhando. Vocês também?$"

