CeruleanCity_PokemonCenter_1F_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CeruleanCity_PokemonCenter_1F_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	.byte 0

CeruleanCity_PokemonCenter_1F_OnTransition::
	setrespawn HEAL_LOCATION_CERULEAN_CITY
	end

CeruleanCity_PokemonCenter_1F_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

CeruleanCity_PokemonCenter_1F_EventScript_Gentleman::
	msgbox CeruleanCity_PokemonCenter_1F_Text_EveryoneCallsBillPokemaniac, MSGBOX_NPC
	end

CeruleanCity_PokemonCenter_1F_EventScript_Rocker::
	msgbox CeruleanCity_PokemonCenter_1F_Text_BillDoesWhateverForRareMons, MSGBOX_NPC
	end

CeruleanCity_PokemonCenter_1F_EventScript_Youngster::
	lock
	faceplayer
	famechecker FAMECHECKER_BILL, 1
	msgbox CeruleanCity_PokemonCenter_1F_Text_BillCollectsRareMons
	release
	end

CeruleanCity_PokemonCenter_1F_EventScript_Lass::
	msgbox CeruleanCity_PokemonCenter_1F_Text_TryTradingUpstairs, MSGBOX_NPC
	end

CeruleanCity_PokemonCenter_1F_Text_BillDoesWhateverForRareMons::
	.string "Ah, aquele BILL!\p"
	.string "Dizem que ele faz de tudo para\n"
	.string "conseguir POKéMON raros.\p"
	.string "De tudo mesmo, pelo que ouvi.$"

CeruleanCity_PokemonCenter_1F_Text_EveryoneCallsBillPokemaniac::
	.string "Já ouviu falar do BILL?\p"
	.string "Todo mundo o chama de POKéMANÍACO!\p"
	.string "Mas acho que é só inveja.\p"
	.string "Quem não gosta de se gabar dos seus\n"
	.string "POKéMON?$"

CeruleanCity_PokemonCenter_1F_Text_BillCollectsRareMons::
	.string "BILL tem um monte de POKéMON! E\n"
	.string "coleciona os raros também!$"

CeruleanCity_PokemonCenter_1F_Text_TryTradingUpstairs::
	.string "Que tal subir e trocar POKéMON com os\n"
	.string "amigos?\p"
	.string "Trocando, você consegue muito mais\n"
	.string "variedade.\p"
	.string "E os POKéMON que vêm de trocas crescem\n"
	.string "mais rápido.$"

