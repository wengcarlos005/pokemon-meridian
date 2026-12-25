PokemonMansion_2F_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, PokemonMansion_2F_OnLoad
	.byte 0

PokemonMansion_2F_OnLoad::
	call_if_set FLAG_POKEMON_MANSION_SWITCH_STATE, PokemonMansion_EventScript_PressSwitch_2F
	end

PokemonMansion_2F_EventScript_Statue::
	lockall
	setvar VAR_0x8004, 1
	call PokemonMansion_EventScript_SecretSwitch
	playse SE_UNLOCK
	special DrawWholeMapView
	waitse
	releaseall
	end

PokemonMansion_2F_EventScript_DiaryJuly5th::
	msgbox PokemonMansion_1F_Text_NewMonDiscoveredInGuyanaJungle, MSGBOX_SIGN
	end

PokemonMansion_2F_EventScript_DiaryJuly10th::
	msgbox PokemonMansion_1F_Text_ChristenedDiscoveredMonMew, MSGBOX_SIGN
	end

PokemonMansion_2F_EventScript_Arnie::
	trainerbattle_single TRAINER_BURGLAR_ARNIE, PokemonMansion_1F_Text_ArnieIntro, PokemonMansion_1F_Text_ArnieDefeat
	msgbox PokemonMansion_1F_Text_ArniePostBattle, MSGBOX_AUTOCLOSE
	end

PokemonMansion_Text_PressSecretSwitch::
	.string "Um botão secreto!\p"
	.string "Apertar?$"

PokemonMansion_Text_WhoWouldnt::
	.string "Quem não apertaria?$"

PokemonMansion_Text_NotQuiteYet::
	.string "Ainda não!$"

PokemonMansion_1F_Text_ArnieIntro::
	.string "Não consigo sair! Este lugar velho é um\n"
	.string "enorme quebra-cabeça.$"

PokemonMansion_1F_Text_ArnieDefeat::
	.string "Ah, não! Meu saco de tralhas roubadas!$"

PokemonMansion_1F_Text_ArniePostBattle::
	.string "Os botões daqui abrem umas portas e\n"
	.string "fecham outras.$"

PokemonMansion_1F_Text_NewMonDiscoveredInGuyanaJungle::
	.string "Diário: 5 de julho Guiana, América do Sul\p"
	.string "Um novo POKéMON foi descoberto no\n"
	.string "fundo da selva.$"

PokemonMansion_1F_Text_ChristenedDiscoveredMonMew::
	.string "Diário: 10 de julho Batizamos o POKéMON\n"
	.string "recém-descoberto de MEW.$"

