LavenderTown_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, LavenderTown_OnTransition
	.byte 0

LavenderTown_OnTransition::
	setworldmapflag FLAG_WORLD_MAP_LAVENDER_TOWN
	setvar VAR_MAP_SCENE_S_S_ANNE_2F_CORRIDOR, 1
	setflag FLAG_HIDE_SS_ANNE_RIVAL
	end

LavenderTown_EventScript_LittleGirl::
	lock
	faceplayer
	msgbox LavenderTown_Text_DoYouBelieveInGhosts, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, LavenderTown_EventScript_LittleGirlBelieve
	msgbox LavenderTown_Text_JustImaginingWhiteHand
	release
	end

LavenderTown_EventScript_LittleGirlBelieve::
	msgbox LavenderTown_Text_SoThereAreBelievers
	release
	end

LavenderTown_EventScript_WorkerM::
	msgbox LavenderTown_Text_TownKnownAsMonGraveSite, MSGBOX_NPC
	end

LavenderTown_EventScript_Boy::
	msgbox LavenderTown_Text_GhostsAppearedInTower, MSGBOX_NPC
	end

LavenderTown_EventScript_TownSign::
	msgbox LavenderTown_Text_TownSign, MSGBOX_SIGN
	end

LavenderTown_EventScript_SilphScopeNotice::
	msgbox LavenderTown_Text_SilphScopeNotice, MSGBOX_SIGN
	end

LavenderTown_EventScript_VolunteerHouseSign::
	msgbox LavenderTown_Text_VolunteerPokemonHouse, MSGBOX_SIGN
	end

LavenderTown_EventScript_PokemonTowerSign::
	msgbox LavenderTown_Text_PokemonTowerSign, MSGBOX_SIGN
	end

LavenderTown_Text_DoYouBelieveInGhosts::
	.string "Você acredita em fantasmas?$"

LavenderTown_Text_SoThereAreBelievers::
	.string "É mesmo? Então há quem acredite…$"

LavenderTown_Text_JustImaginingWhiteHand::
	.string "Hahaha, é, acho que não.\p"
	.string "Essa mão branca no seu ombro… deve ser\n"
	.string "imaginação minha.$"

LavenderTown_Text_TownKnownAsMonGraveSite::
	.string "Esta cidade é conhecida como o\n"
	.string "cemitério dos POKéMON.\p"
	.string "As homenagens acontecem na TORRE\n"
	.string "POKéMON.$"

LavenderTown_Text_GhostsAppearedInTower::
	.string "Apareceram fantasmas na TORRE\n"
	.string "POKéMON.\p"
	.string "Acho que são os espíritos dos POKéMON\n"
	.string "que a EQUIPE ROCKET matou.$"

LavenderTown_Text_TownSign::
	.string "LAVENDER TOWN A Nobre Cidade Púrpura$"

LavenderTown_Text_SilphScopeNotice::
	.string "Novo SILPH SCOPE! Torne Visível o\n"
	.string "Invisível!\p"
	.string "SILPH CO.$"

LavenderTown_Text_VolunteerPokemonHouse::
	.string "CASA POKéMON VOLUNTÁRIA DE LAVENDER$"

LavenderTown_Text_PokemonTowerSign::
	.string "TORRE POKéMON Que os Espíritos dos\n"
	.string "POKéMON Descansem$"

