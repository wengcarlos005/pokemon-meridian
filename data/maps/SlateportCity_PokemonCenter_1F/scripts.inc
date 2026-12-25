SlateportCity_PokemonCenter_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SlateportCity_PokemonCenter_1F_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	.byte 0

SlateportCity_PokemonCenter_1F_OnTransition:
	setrespawn HEAL_LOCATION_SLATEPORT_CITY
	call Common_EventScript_UpdateBrineyLocation
	end

SlateportCity_PokemonCenter_1F_EventScript_Nurse::
	setvar VAR_0x800B, LOCALID_SLATEPORT_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

SlateportCity_PokemonCenter_1F_EventScript_Sailor::
	msgbox SlateportCity_PokemonCenter_1F_Text_RaiseDifferentTypesOfPokemon, MSGBOX_NPC
	end

SlateportCity_PokemonCenter_1F_EventScript_Woman::
	msgbox SlateportCity_PokemonCenter_1F_Text_TradedMonWithFriend, MSGBOX_NPC
	end

SlateportCity_PokemonCenter_1F_Text_RaiseDifferentTypesOfPokemon:
	.string "Quer uma dica para batalhar?\p"
	.string "Crie vários tipos de POKéMON de forma\n"
	.string "equilibrada.\p"
	.string "Não adianta fortalecer só um.\p"
	.string "Se ele estiver em desvantagem de tipo,\n"
	.string "pode não ter chance.$"

SlateportCity_PokemonCenter_1F_Text_TradedMonWithFriend:
	.string "Troco POKéMON com meus amigos.\p"
	.string "Se o POKéMON trocado vem segurando um\n"
	.string "item, fico duas vezes mais feliz!$"

