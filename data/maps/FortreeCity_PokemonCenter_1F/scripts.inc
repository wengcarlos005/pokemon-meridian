FortreeCity_PokemonCenter_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FortreeCity_PokemonCenter_1F_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	.byte 0

FortreeCity_PokemonCenter_1F_OnTransition:
	setrespawn HEAL_LOCATION_FORTREE_CITY
	end

FortreeCity_PokemonCenter_1F_EventScript_Nurse::
	setvar VAR_0x800B, LOCALID_FORTREE_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

FortreeCity_PokemonCenter_1F_EventScript_Gentleman::
	msgbox FortreeCity_PokemonCenter_1F_Text_GoToSafariZone, MSGBOX_NPC
	end

FortreeCity_PokemonCenter_1F_EventScript_Man::
	msgbox FortreeCity_PokemonCenter_1F_Text_RecordCornerIsNeat, MSGBOX_NPC
	end

FortreeCity_PokemonCenter_1F_EventScript_Boy::
	msgbox FortreeCity_PokemonCenter_1F_Text_DoYouKnowAboutPokenav, MSGBOX_NPC
	end

FortreeCity_PokemonCenter_1F_Text_GoToSafariZone:
	.string "Escute, está completando uma POKéDEX?\p"
	.string "Hmm… Vá à SAFARI ZONE. É a minha\n"
	.string "sugestão.$"

FortreeCity_PokemonCenter_1F_Text_RecordCornerIsNeat:
	.string "Já fez algo no CANTO DOS RECORDES?\p"
	.string "É bem legal. Ele mistura os registros\n"
	.string "dos TREINADORES.\p"
	.string "Não sei bem como funciona, mas é legal.\n"
	.string "Até empolga!$"

FortreeCity_PokemonCenter_1F_Text_DoYouKnowAboutPokenav:
	.string "Uau, você tem um POKéNAV! E é igualzinho\n"
	.string "ao meu!\p"
	.string "Conhece o sistema MATCH CALL do\n"
	.string "POKéNAV?\p"
	.string "Com ele, dá para conversar com\n"
	.string "TREINADORES registrados a qualquer\l"
	.string "hora.\p"
	.string "Também mostra quem quer uma revanche.\p"
	.string "É muito prático! O pessoal da DEVON\n"
	.string "sabe o que faz!$"

