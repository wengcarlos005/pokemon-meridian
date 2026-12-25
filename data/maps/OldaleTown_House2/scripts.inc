OldaleTown_House2_MapScripts::
	.byte 0

OldaleTown_House2_EventScript_Woman::
	msgbox OldaleTown_House2_Text_PokemonLevelUp, MSGBOX_NPC
	end

OldaleTown_House2_EventScript_Man::
	msgbox OldaleTown_House2_Text_YoullGoFurtherWithStrongPokemon, MSGBOX_NPC
	end

OldaleTown_House2_Text_PokemonLevelUp:
	.string "Batalhando, os POKéMON sobem de nível\n"
	.string "e ficam mais fortes.$"

OldaleTown_House2_Text_YoullGoFurtherWithStrongPokemon:
	.string "Se os seus POKéMON ficarem mais fortes,\n"
	.string "você poderá ir mais longe daqui.$"

