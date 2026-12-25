RustboroCity_PokemonCenter_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, RustboroCity_PokemonCenter_1F_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	.byte 0

RustboroCity_PokemonCenter_1F_OnTransition:
	setrespawn HEAL_LOCATION_RUSTBORO_CITY
	call Common_EventScript_UpdateBrineyLocation
	end

RustboroCity_PokemonCenter_1F_EventScript_Nurse::
	setvar VAR_0x800B, LOCALID_RUSTBORO_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

RustboroCity_PokemonCenter_1F_EventScript_Man::
	msgbox RustboroCity_PokemonCenter_1F_Text_PokemonHavePersonalities, MSGBOX_NPC
	end

RustboroCity_PokemonCenter_1F_EventScript_Boy::
	msgbox RustboroCity_PokemonCenter_1F_Text_MaleAndFemalePokemon, MSGBOX_NPC
	end

RustboroCity_PokemonCenter_1F_EventScript_Girl::
	msgbox RustboroCity_PokemonCenter_1F_Text_HMCutNextDoor, MSGBOX_NPC
	end

RustboroCity_PokemonCenter_1F_Text_PokemonHavePersonalities:
	.string "Meu POKéMON tem natureza NAIVE, e o do\n"
	.string "meu amigo, JOLLY.\p"
	.string "É fascinante os POKéMON terem\n"
	.string "personalidade!$"

RustboroCity_PokemonCenter_1F_Text_MaleAndFemalePokemon:
	.string "Assim como as pessoas, há POKéMON\n"
	.string "machos e fêmeas.\p"
	.string "Mas ninguém parece saber qual é a\n"
	.string "diferença.$"

RustboroCity_PokemonCenter_1F_Text_HMCutNextDoor:
	.string "O vizinho me deu um HM!\p"
	.string "Usei para ensinar CUT ao meu POKéMON e\n"
	.string "derrubar árvores finas.$"

