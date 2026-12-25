Johto_NewBark_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Johto_NewBark_OnTransition
	.byte 0

Johto_NewBark_EventScript_Sign1::
	msgbox Johto_NewBark_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Johto_NewBark_EventScript_Sign1_Text::
	.string "NEW BARK TOWN A cidade onde os ventos\n"
	.string "começam.$"

Johto_NewBark_EventScript_GateE::
	msgbox Johto_NewBark_EventScript_GateE_Text, MSGBOX_NPC
	end

Johto_NewBark_EventScript_GateE_Text::
	.string "Desculpe! A estrada se partiu com o\n"
	.string "tremor de ontem.\p"
	.string "Só passam TREINADORES fortes: 8\n"
	.string "INSÍGNIAS DE JOHTO.$"

Johto_NewBark_EventScript_Npc2::
	msgbox Johto_NewBark_EventScript_Npc2_Text, MSGBOX_NPC
	end

Johto_NewBark_EventScript_Npc2_Text::
	.string "O vento do mar tem cheiro de outra\n"
	.string "terra. Foi você que trouxe?$"

Johto_NewBark_EventScript_Npc3::
	msgbox Johto_NewBark_EventScript_Npc3_Text, MSGBOX_NPC
	end

Johto_NewBark_EventScript_Npc3_Text::
	.string "Três anos de silêncio, e então os\n"
	.string "MERIDIANOS tremeram sob JOHTO também.$"

Johto_NewBark_OnTransition::
	setflag FLAG_SAGA_JOHTO_STARTED
	setrespawn HEAL_LOCATION_JOHTO_NEW_BARK
	end

