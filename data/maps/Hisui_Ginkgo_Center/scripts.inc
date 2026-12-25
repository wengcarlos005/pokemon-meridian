Hisui_Ginkgo_Center_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Hisui_Ginkgo_Center_OnTransition
	.byte 0

Hisui_Ginkgo_Center_OnTransition::
	setrespawn HEAL_LOCATION_HISUI_GINKGO
	end

Hisui_Ginkgo_Center_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Hisui_Ginkgo_Center_EventScript_Guest::
	msgbox Hisui_Ginkgo_Center_EventScript_Guest_Text, MSGBOX_NPC
	end

Hisui_Ginkgo_Center_EventScript_Guest_Text::
	.string "Pescar com paciência traz mais do que\n"
	.string "MAGIKARP. Às vezes.$"

Hisui_Ginkgo_Center_EventScript_Guest2::
	msgbox Hisui_Ginkgo_Center_EventScript_Guest2_Text, MSGBOX_NPC
	end

Hisui_Ginkgo_Center_EventScript_Guest2_Text::
	.string "Os treinadores daqui gostam de POKéMON\n"
	.string "de fora. Cuidado com as surpresas!$"

