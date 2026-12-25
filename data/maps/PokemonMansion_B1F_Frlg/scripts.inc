PokemonMansion_B1F_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, PokemonMansion_B1F_OnLoad
	.byte 0

PokemonMansion_B1F_OnLoad::
	call_if_set FLAG_POKEMON_MANSION_SWITCH_STATE, PokemonMansion_EventScript_PressSwitch_B1F
	end

PokemonMansion_B1F_EventScript_Statue::
	lockall
	setvar VAR_0x8004, 3
	call PokemonMansion_EventScript_SecretSwitch
	playse SE_UNLOCK
	special DrawWholeMapView
	waitse
	releaseall
	end

PokemonMansion_B1F_EventScript_DiarySep1st::
	msgbox PokemonMansion_B1F_Text_MewtwoIsFarTooPowerful, MSGBOX_SIGN
	end

PokemonMansion_B1F_EventScript_Lewis::
	trainerbattle_single TRAINER_BURGLAR_LEWIS, PokemonMansion_B1F_Text_LewisIntro, PokemonMansion_B1F_Text_LewisDefeat
	msgbox PokemonMansion_B1F_Text_LewisPostBattle, MSGBOX_AUTOCLOSE
	end

PokemonMansion_B1F_EventScript_Ivan::
	trainerbattle_single TRAINER_SCIENTIST_IVAN, PokemonMansion_B1F_Text_IvanIntro, PokemonMansion_B1F_Text_IvanDefeat
	msgbox PokemonMansion_B1F_Text_IvanPostBattle, MSGBOX_AUTOCLOSE
	end

PokemonMansion_B1F_Text_LewisIntro::
	.string "Xi… Onde estou agora?$"

PokemonMansion_B1F_Text_LewisDefeat::
	.string "Auu!$"

PokemonMansion_B1F_Text_LewisPostBattle::
	.string "Há coisas largadas por aí. Os moradores\n"
	.string "devem ter deixado.$"

PokemonMansion_B1F_Text_IvanIntro::
	.string "Este lugar é ideal para um laboratório.\n"
	.string "Olhe quanto espaço.$"

PokemonMansion_B1F_Text_IvanDefeat::
	.string "Para que isso?$"

PokemonMansion_B1F_Text_IvanPostBattle::
	.string "Gosto daqui. É bom para os meus\n"
	.string "estudos.$"

PokemonMansion_B1F_Text_MewtwoIsFarTooPowerful::
	.string "Diário: 1º de set. MEWTWO é poderoso\n"
	.string "demais.\p"
	.string "Não conseguimos conter sua crueldade…$"

