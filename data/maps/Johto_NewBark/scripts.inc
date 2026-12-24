Johto_NewBark_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Johto_NewBark_OnTransition
	.byte 0

Johto_NewBark_EventScript_Sign1::
	msgbox Johto_NewBark_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Johto_NewBark_EventScript_Sign1_Text::
	.string "NEW BARK TOWN\n"
	.string "The town where winds begin.$"

Johto_NewBark_EventScript_GateE::
	msgbox Johto_NewBark_EventScript_GateE_Text, MSGBOX_NPC
	end

Johto_NewBark_EventScript_GateE_Text::
	.string "Sorry! The road ahead shook apart last\n"
	.string "night. The crew only lets strong\p"
	.string "TRAINERS through: 8 JOHTO BADGES.$"

Johto_NewBark_EventScript_Npc2::
	msgbox Johto_NewBark_EventScript_Npc2_Text, MSGBOX_NPC
	end

Johto_NewBark_EventScript_Npc2_Text::
	.string "The wind from the sea smells like\n"
	.string "another land. Did you bring it?$"

Johto_NewBark_EventScript_Npc3::
	msgbox Johto_NewBark_EventScript_Npc3_Text, MSGBOX_NPC
	end

Johto_NewBark_EventScript_Npc3_Text::
	.string "Three years of silence, then the\n"
	.string "MERIDIANS shook under JOHTO too.$"

Johto_NewBark_OnTransition::
	setflag FLAG_SAGA_JOHTO_STARTED
	setrespawn HEAL_LOCATION_JOHTO_NEW_BARK
	end

