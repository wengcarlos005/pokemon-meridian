ViridianCity_PokemonCenter_1F_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, ViridianCity_PokemonCenter_1F_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	.byte 0

ViridianCity_PokemonCenter_1F_OnTransition::
	setrespawn HEAL_LOCATION_VIRIDIAN_CITY
	end

ViridianCity_PokemonCenter_1F_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

ViridianCity_PokemonCenter_1F_EventScript_Boy::
	msgbox ViridianCity_PokemonCenter_1F_Text_PokeCenterInEveryTown, MSGBOX_NPC
	end

ViridianCity_PokemonCenter_1F_EventScript_Gentleman::
	msgbox ViridianCity_PokemonCenter_1F_Text_FeelFreeToUsePC, MSGBOX_NPC
	end

ViridianCity_PokemonCenter_1F_EventScript_Youngster::
	msgbox ViridianCity_PokemonCenter_1F_Text_PokeCentersHealMons, MSGBOX_NPC
	end

ViridianCity_PokemonCenter_1F_Text_FeelFreeToUsePC::
	.string "Fique à vontade para usar o PC ali no\n"
	.string "canto.\p"
	.string "Foi a recepcionista que me disse. Que\n"
	.string "gentil!$"

ViridianCity_PokemonCenter_1F_Text_PokeCenterInEveryTown::
	.string "Há um CENTRO POKéMON em cada cidade\n"
	.string "daqui para a frente.\p"
	.string "Eles não cobram nada, então não tenha\n"
	.string "vergonha de curar seus POKéMON.$"

ViridianCity_PokemonCenter_1F_Text_PokeCentersHealMons::
	.string "Os CENTROS POKéMON curam POKéMON\n"
	.string "cansados, feridos ou desmaiados.\p"
	.string "Eles saem de lá novinhos em folha.$"

