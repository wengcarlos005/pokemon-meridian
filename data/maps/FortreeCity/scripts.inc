FortreeCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FortreeCity_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, FortreeCity_OnResume
	.byte 0

FortreeCity_OnTransition:
	setflag FLAG_VISITED_FORTREE_CITY
	end

FortreeCity_OnResume:
	setstepcallback STEP_CB_FORTREE_BRIDGE
	end

FortreeCity_EventScript_Man::
	msgbox FortreeCity_Text_SawGiganticPokemonInSky, MSGBOX_NPC
	end

FortreeCity_EventScript_Woman::
	lock
	faceplayer
	goto_if_set FLAG_KECLEON_FLED_FORTREE, FortreeCity_EventScript_WomanGymAccessible
	msgbox FortreeCity_Text_SomethingBlockingGym, MSGBOX_DEFAULT
	release
	end

FortreeCity_EventScript_WomanGymAccessible::
	msgbox FortreeCity_Text_ThisTimeIllBeatWinona, MSGBOX_DEFAULT
	release
	end

FortreeCity_EventScript_Girl::
	msgbox FortreeCity_Text_TreesGrowByDrinkingRainwater, MSGBOX_NPC
	end

FortreeCity_EventScript_OldMan::
	msgbox FortreeCity_Text_EveryoneHealthyAndLively, MSGBOX_NPC
	end

FortreeCity_EventScript_Boy::
	msgbox FortreeCity_Text_BugPokemonComeThroughWindow, MSGBOX_NPC
	end

FortreeCity_EventScript_GameboyKid::
	msgbox FortreeCity_Text_PokemonThatEvolveWhenTraded, MSGBOX_NPC
	end

FortreeCity_EventScript_CitySign::
	msgbox FortreeCity_Text_CitySign, MSGBOX_SIGN
	end

FortreeCity_EventScript_GymSign::
	msgbox FortreeCity_Text_GymSign, MSGBOX_SIGN
	end

FortreeCity_EventScript_Kecleon::
	lock
	faceplayer
	checkitem ITEM_DEVON_SCOPE
	goto_if_eq VAR_RESULT, TRUE, FortreeCity_EventScript_AskUseDevonScope
	msgbox FortreeCity_Text_SomethingUnseeable, MSGBOX_DEFAULT
	release
	end

FortreeCity_EventScript_AskUseDevonScope::
	msgbox FortreeCity_Text_UnseeableUseDevonScope, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, FortreeCity_EventScript_UseDevonScope
	release
	end

FortreeCity_EventScript_UseDevonScope::
	msgbox FortreeCity_Text_UsedDevonScopePokemonFled, MSGBOX_DEFAULT
	closemessage
	applymovement VAR_LAST_TALKED, Movement_KecleonAppears
	waitmovement 0
	waitse
	playmoncry SPECIES_KECLEON, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	applymovement VAR_LAST_TALKED, FortreeCity_Movement_KecleonFlee
	waitmovement 0
	removeobject VAR_LAST_TALKED
	setflag FLAG_KECLEON_FLED_FORTREE
	release
	end

FortreeCity_Movement_KecleonFlee:
	walk_right
	step_end

FortreeCity_Text_SawGiganticPokemonInSky:
	.string "Ninguém acredita, mas vi um POKéMON\n"
	.string "gigantesco no céu.\p"
	.string "Ele parecia serpentear, voando para a\n"
	.string "ROTA 131.\p"
	.string "Aliás… Snif… Hã… Você está com cheiro\n"
	.string "de queimado.\p"
	.string "Esteve num vulcão, por acaso?$"

FortreeCity_Text_SomethingBlockingGym:
	.string "Quero ir ao GINÁSIO POKéMON, mas algo\n"
	.string "bloqueia o caminho.\p"
	.string "Depois de todo aquele treino na ROTA\n"
	.string "120…$"

FortreeCity_Text_ThisTimeIllBeatWinona:
	.string "Trouxe meu POKéMON, meu orgulho e\n"
	.string "alegria. Desta vez, vou vencer a WINONA.$"

FortreeCity_Text_TreesGrowByDrinkingRainwater:
	.string "O chão absorve a chuva, e as árvores\n"
	.string "crescem bebendo essa água…\p"
	.string "Nossa FORTREE CITY existe porque há\n"
	.string "água e terra.$"

FortreeCity_Text_EveryoneHealthyAndLively:
	.string "A CIDADE é feita de casas nas árvores.\p"
	.string "Talvez por isso todos aqui sejam\n"
	.string "saudáveis e animados.\p"
	.string "Até eu me sinto trinta anos mais jovem.$"

FortreeCity_Text_BugPokemonComeThroughWindow:
	.string "Viver no alto das árvores é bom.\p"
	.string "Mas às vezes POKéMON INSETO entram\n"
	.string "pela janela. Que susto!$"

FortreeCity_Text_PokemonThatEvolveWhenTraded:
	.string "Alguns POKéMON evoluem quando são\n"
	.string "trocados! Foi o que me disseram.$"

FortreeCity_Text_SomethingUnseeable:
	.string "Algo invisível está no caminho.$"

FortreeCity_Text_UnseeableUseDevonScope:
	.string "Algo invisível está no caminho.\p"
	.string "Quer usar o DEVON SCOPE?$"

FortreeCity_Text_UsedDevonScopePokemonFled:
	.string "{PLAYER} usou o DEVON SCOPE.\p"
	.string "Um POKéMON invisível ficou totalmente\n"
	.string "visível!\p"
	.string "Assustado, o POKéMON fugiu!$"

FortreeCity_Text_CitySign:
	.string "FORTREE CITY “A cidade nas árvores que\n"
	.string "brinca com a natureza.”$"

FortreeCity_Text_GymSign:
	.string "GINÁSIO POKéMON DE FORTREE CITY\n"
	.string "LÍDER: WINONA\p"
	.string "“A usuária de pássaros que voa pelo\n"
	.string "mundo.”$"

