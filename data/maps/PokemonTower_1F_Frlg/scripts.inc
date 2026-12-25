PokemonTower_1F_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, PokemonTower_1F_OnTransition
	.byte 0

PokemonTower_1F_OnTransition::
	setworldmapflag FLAG_WORLD_MAP_POKEMON_TOWER_1F
	end

PokemonTower_1F_EventScript_Channeler::
	msgbox PokemonTower_1F_Text_SenseSpiritsUpToMischief, MSGBOX_NPC
	end

PokemonTower_1F_EventScript_Woman1::
	msgbox PokemonTower_1F_Text_GrowlitheWhyDidYouDie, MSGBOX_NPC
	end

PokemonTower_1F_EventScript_BaldingMan::
	msgbox PokemonTower_1F_Text_CameToPrayForDepartedClefairy, MSGBOX_NPC
	end

PokemonTower_1F_EventScript_Woman2::
	lock
	faceplayer
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, PokemonTower_1F_EventScript_Woman2MalePlayer
	msgbox PokemonTower_1F_Text_ComeToPayRespectsGirl
	release
	end

PokemonTower_1F_EventScript_Woman2MalePlayer::
	msgbox PokemonTower_1F_Text_ComeToPayRespectsSon
	release
	end

PokemonTower_1F_EventScript_WorkerF::
	msgbox PokemonTower_1F_Text_ErectedInMemoryOfDeadMons, MSGBOX_NPC
	end

PokemonTower_1F_Text_ErectedInMemoryOfDeadMons::
	.string "A TORRE POKéMON foi erguida em memória\n"
	.string "dos POKéMON que morreram.$"

PokemonTower_1F_Text_ComeToPayRespectsSon::
	.string "Veio prestar homenagem?\p"
	.string "Bendito seja seu coração, que ama os\n"
	.string "POKéMON.$"

PokemonTower_1F_Text_ComeToPayRespectsGirl::
	.string "Veio prestar homenagem?\p"
	.string "Bendito seja seu coração, que ama os\n"
	.string "POKéMON.$"

PokemonTower_1F_Text_CameToPrayForDepartedClefairy::
	.string "Vim rezar pela minha querida CLEFAIRY,\n"
	.string "que se foi.\p"
	.string "Snif! Não paro de chorar…$"

PokemonTower_1F_Text_GrowlitheWhyDidYouDie::
	.string "Meu GROWLITHE… Por que você morreu?$"

PokemonTower_1F_Text_SenseSpiritsUpToMischief::
	.string "Sou uma MÉDIUM.\p"
	.string "Há espíritos travessos por aqui.\n"
	.string "Sinto-os no alto da TORRE.$"

