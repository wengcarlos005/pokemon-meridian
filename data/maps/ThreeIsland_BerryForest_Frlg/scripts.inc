ThreeIsland_BerryForest_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, ThreeIsland_BerryForest_OnTransition
	.byte 0

ThreeIsland_BerryForest_OnTransition::
	setworldmapflag FLAG_WORLD_MAP_THREE_ISLAND_BERRY_FOREST
	setescapewarp MAP_THREE_ISLAND_BOND_BRIDGE, 12, 6
	end

ThreeIsland_BerryForest_EventScript_Lostelle::
	lock
	faceplayer
	msgbox ThreeIsland_BerryForest_Text_HelpScaryPokemon
	playse SE_PIN
	applymovement LOCALID_BERRY_FOREST_LOSTELLE, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_BERRY_FOREST_LOSTELLE, ThreeIsland_BerryForest_Movement_LostelleLookAround
	waitmovement 0
	msgbox ThreeIsland_BerryForest_Text_HereItComesAgain
	waitse
	playmoncry SPECIES_HYPNO, CRY_MODE_ENCOUNTER
	waitmoncry
	setwildbattle SPECIES_HYPNO, 30
	dowildbattle
	applymovement LOCALID_BERRY_FOREST_LOSTELLE, Common_Movement_FacePlayer
	waitmovement 0
	msgbox ThreeIsland_BerryForest_Text_ThankYouHaveThis
	giveitem ITEM_IAPAPA_BERRY
	call_if_eq VAR_RESULT, FALSE, ThreeIsland_BerryForest_EventScript_NoRoomForBerry
	special GetPlayerBigGuyGirlString
	msgbox ThreeIsland_BerryForest_Text_LetsGoHome
	closemessage
	setflag FLAG_RESCUED_LOSTELLE
	setflag FLAG_HIDE_LOSTELLE_IN_BERRY_FOREST
	setvar VAR_MAP_SCENE_TWO_ISLAND_JOYFUL_GAME_CORNER, 2
	clearflag FLAG_HIDE_TWO_ISLAND_GAME_CORNER_LOSTELLE
	warp MAP_TWO_ISLAND_JOYFUL_GAME_CORNER, 6, 6
	waitstate
	release
	end

ThreeIsland_BerryForest_EventScript_NoRoomForBerry::
	msgbox ThreeIsland_BerryForest_Text_BerryPouchIsFull
	return

ThreeIsland_BerryForest_Movement_LostelleLookAround::
	walk_in_place_faster_left
	delay_16
	walk_in_place_faster_right
	delay_8
	walk_in_place_faster_left
	step_end

ThreeIsland_BerryForest_EventScript_WelcomeSign::
	msgbox ThreeIsland_BerryForest_Text_WelcomeToBerryForest, MSGBOX_SIGN
	end

ThreeIsland_BerryForest_EventScript_BewareSign::
	msgbox ThreeIsland_BerryForest_Text_BewareWildBerryLovingMons, MSGBOX_SIGN
	end

ThreeIsland_BerryForest_Text_HelpScaryPokemon::
	.string "LOSTELLE: Snif… Buá… Ah! Socorro, por\n"
	.string "favor!\p"
	.string "Um POKéMON assustador apareceu ali\n"
	.string "agora há pouco.\p"
	.string "Ele não parava de assustar. A LOSTELLE\n"
	.string "ficou com medo.\p"
	.string "Não consigo nem me mexer! Mas quero ir\n"
	.string "para casa…$"

ThreeIsland_BerryForest_Text_HereItComesAgain::
	.string "Ah! Lá vem ele de novo! Não! Vá embora!\n"
	.string "Que medo!\p"
	.string "Buááááá! Quero meu papai!$"

ThreeIsland_BerryForest_Text_ThankYouHaveThis::
	.string "Ahh! Que susto! Obrigada!\p"
	.string "A LOSTELLE veio colher umas FRUTAS.\p"
	.string "Pode ficar com isto!$"

ThreeIsland_BerryForest_Text_LetsGoHome::
	.string "Qual é o seu nome?\p"
	.string "A LOSTELLE está com medo. Posso ir com\n"
	.string "você até a casa do papai?\p"
	.string "Tá! Vamos para casa!$"

ThreeIsland_BerryForest_Text_BerryPouchIsFull::
	.string "Sua BERRY POUCH está cheia. Acho que\n"
	.string "você não quer isto.$"

ThreeIsland_BerryForest_Text_WelcomeToBerryForest::
	.string "Boas-vindas à BERRY FOREST\p"
	.string "Seja gentil e divida as FRUTAS com as\n"
	.string "pessoas e os POKéMON.$"

ThreeIsland_BerryForest_Text_BewareWildBerryLovingMons::
	.string "Cuidado com POKéMON selvagens que\n"
	.string "adoram FRUTAS!$"

