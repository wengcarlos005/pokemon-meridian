PokemonMansion_3F_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, PokemonMansion_3F_OnLoad
	.byte 0

PokemonMansion_3F_OnLoad::
	call_if_set FLAG_POKEMON_MANSION_SWITCH_STATE, PokemonMansion_EventScript_PressSwitch_3F
	end

PokemonMansion_3F_EventScript_Statue::
	lockall
	setvar VAR_0x8004, 2
	call PokemonMansion_EventScript_SecretSwitch
	playse SE_UNLOCK
	special DrawWholeMapView
	waitse
	releaseall
	end

PokemonMansion_3F_EventScript_DiaryFeb6th::
	msgbox PokemonMansion_1F_Text_MewGaveBirthToMewtwo, MSGBOX_SIGN
	end

PokemonMansion_3F_EventScript_Simon::
	trainerbattle_single TRAINER_BURGLAR_SIMON, PokemonMansion_1F_Text_SimonIntro, PokemonMansion_1F_Text_SimonDefeat
	msgbox PokemonMansion_1F_Text_SimonPostBattle, MSGBOX_AUTOCLOSE
	end

PokemonMansion_3F_EventScript_Braydon::
	trainerbattle_single TRAINER_SCIENTIST_BRAYDON, PokemonMansion_1F_Text_BraydonIntro, PokemonMansion_1F_Text_BraydonDefeat
	msgbox PokemonMansion_1F_Text_BraydonPostBattle, MSGBOX_AUTOCLOSE
	end

PokemonMansion_1F_Text_SimonIntro::
	.string "Este lugar é, tipo, enorme!$"

PokemonMansion_1F_Text_SimonDefeat::
	.string "Aiá!$"

PokemonMansion_1F_Text_SimonPostBattle::
	.string "Aonde será que meu parceiro foi?$"

PokemonMansion_1F_Text_BraydonIntro::
	.string "Meu mentor já morou aqui.$"

PokemonMansion_1F_Text_BraydonDefeat::
	.string "Ufa! Avassalador!$"

PokemonMansion_1F_Text_BraydonPostBattle::
	.string "Está sem saída? Tente pular ali daquele\n"
	.string "lado!$"

PokemonMansion_1F_Text_MewGaveBirthToMewtwo::
	.string "Diário: 6 de fev. MEW deu à luz.\p"
	.string "Demos ao recém-nascido o nome de\n"
	.string "MEWTWO.$"

