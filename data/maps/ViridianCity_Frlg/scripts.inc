ViridianCity_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, ViridianCity_OnTransition
	.byte 0

ViridianCity_OnTransition::
	setworldmapflag FLAG_WORLD_MAP_VIRIDIAN_CITY
	call_if_eq VAR_MAP_SCENE_VIRIDIAN_CITY_OLD_MAN, 0, ViridianCity_EventScript_SetOldManBlockingRoad
	call_if_eq VAR_MAP_SCENE_VIRIDIAN_CITY_OLD_MAN, 1, ViridianCity_EventScript_SetOldManStandingByRoad
	call_if_ge VAR_MAP_SCENE_VIRIDIAN_CITY_OLD_MAN, 2, ViridianCity_EventScript_SetOldManNormal
	call_if_eq VAR_MAP_SCENE_VIRIDIAN_CITY_GYM_DOOR, 0, ViridianCity_EventScript_TryUnlockGym
	end

ViridianCity_EventScript_SetOldManNormal::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_OLD_MAN_1
	return

ViridianCity_EventScript_SetOldManStandingByRoad::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_OLD_MAN_1
	setobjectxyperm LOCALID_TUTORIAL_MAN, 21, 8
	setobjectmovementtype LOCALID_TUTORIAL_MAN, MOVEMENT_TYPE_LOOK_AROUND
	return

ViridianCity_EventScript_SetOldManBlockingRoad::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_OLD_MAN_LYING_DOWN
	setobjectxyperm LOCALID_TUTORIAL_MAN, 21, 11
	setobjectmovementtype LOCALID_TUTORIAL_MAN, MOVEMENT_TYPE_FACE_DOWN
	return

ViridianCity_EventScript_TryUnlockGym::
	goto_if_unset FLAG_BADGE02_GET, Common_EventScript_NopReturn
	goto_if_unset FLAG_BADGE03_GET, Common_EventScript_NopReturn
	goto_if_unset FLAG_BADGE04_GET, Common_EventScript_NopReturn
	goto_if_unset FLAG_BADGE05_GET, Common_EventScript_NopReturn
	goto_if_unset FLAG_BADGE06_GET, Common_EventScript_NopReturn
	goto_if_unset FLAG_BADGE07_GET, Common_EventScript_NopReturn
	setvar VAR_MAP_SCENE_VIRIDIAN_CITY_GYM_DOOR, 1
	return

ViridianCity_EventScript_GymDoorLocked::
	lockall
	textcolor NPC_TEXT_COLOR_NEUTRAL
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	delay 20
	msgbox ViridianCity_Text_GymDoorsAreLocked
	closemessage
	applymovement LOCALID_PLAYER, ViridianCity_Movement_JumpDownLedge
	waitmovement 0
	releaseall
	end

ViridianCity_Movement_JumpDownLedge::
	jump_2_down
	step_end

ViridianCity_EventScript_CitySign::
	msgbox ViridianCity_Text_CitySign, MSGBOX_SIGN
	end

ViridianCity_EventScript_TrainerTips1::
	msgbox ViridianCity_Text_CatchMonsForEasierBattles, MSGBOX_SIGN
	end

ViridianCity_EventScript_TrainerTips2::
	msgbox ViridianCity_Text_MovesLimitedByPP, MSGBOX_SIGN
	end

ViridianCity_EventScript_GymSign::
	msgbox ViridianCity_Text_GymSign, MSGBOX_SIGN
	end

ViridianCity_EventScript_GymDoor::
	msgbox ViridianCity_Text_GymDoorsAreLocked, MSGBOX_SIGN
	end

ViridianCity_EventScript_Boy::
	msgbox ViridianCity_Text_CanCarryMonsAnywhere, MSGBOX_NPC
	end

@ Other old man, not the tutorial old man
ViridianCity_EventScript_OldMan::
	lock
	faceplayer
	goto_if_eq VAR_MAP_SCENE_VIRIDIAN_CITY_GYM_DOOR, 1, ViridianCity_EventScript_OldManGymLeaderReturned
	msgbox ViridianCity_Text_GymClosedWonderWhoLeaderIs
	closemessage
	applymovement LOCALID_VIRIDIAN_OLD_MAN, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

ViridianCity_EventScript_OldManGymLeaderReturned::
	msgbox ViridianCity_Text_ViridiansGymLeaderReturned
	release
	end

ViridianCity_EventScript_TutorialOldMan::
	lock
	faceplayer
	goto_if_set FLAG_BADGE01_GET, ViridianCity_EventScript_AskIfTeachyTVHelpful
	goto_if_ge VAR_MAP_SCENE_VIRIDIAN_CITY_OLD_MAN, 2, ViridianCity_EventScript_TutorialCompleted
	goto_if_eq VAR_MAP_SCENE_VIRIDIAN_CITY_OLD_MAN, 1, ViridianCity_EventScript_TutorialStart
	goto_if_eq VAR_MAP_SCENE_VIRIDIAN_CITY_OLD_MAN, 0, ViridianCity_EventScript_TutorialNotReady
	end

ViridianCity_EventScript_AskIfTeachyTVHelpful::
	msgbox ViridianCity_Text_HowsTeachyTVHelping, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ViridianCity_EventScript_TeachyTVNotHelpful
	msgbox ViridianCity_Text_MyGrandsonOnTheShow
	release
	end

ViridianCity_EventScript_TeachyTVNotHelpful::
	msgbox ViridianCity_Text_TooBusyForTeachyTV
	release
	end

ViridianCity_EventScript_TutorialCompleted::
	msgbox ViridianCity_Text_WeakenMonsFirstToCatch
	release
	end

ViridianCity_EventScript_TutorialStart::
	call ViridianCity_EventScript_DoTutorialBattle
	release
	end

@ Unused
ViridianCity_EventScript_WatchToLearnBasics::
	msgbox ViridianCity_Text_WatchThatToLearnBasics
	release
	end

@ Unused. Starts battle after the post battle text, which is odd.
ViridianCity_EventScript_TutorialUnused::
	msgbox ViridianCity_Text_ThatWasEducationalTakeThis
	special StartOldManTutorialBattle
	waitstate
	release
	end

ViridianCity_EventScript_TutorialNotReady::
	msgbox ViridianCity_Text_ThisIsPrivateProperty
	closemessage
	release
	end

ViridianCity_EventScript_Youngster::
	lock
	faceplayer
	msgbox ViridianCity_Text_WantToKnowAboutCaterpillarMons, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, ViridianCity_EventScript_YoungsterExplainCaterpillars
	goto_if_eq VAR_RESULT, NO, ViridianCity_EventScript_YoungsterDeclineExplanation
	end

ViridianCity_EventScript_YoungsterExplainCaterpillars::
	msgbox ViridianCity_Text_ExplainCaterpieWeedle
	release
	end

ViridianCity_EventScript_YoungsterDeclineExplanation::
	msgbox ViridianCity_Text_OhOkayThen
	release
	end

ViridianCity_EventScript_Woman::
	lock
	faceplayer
	goto_if_eq VAR_MAP_SCENE_VIRIDIAN_CITY_OLD_MAN, 0, ViridianCity_EventScript_WomanRoadBlocked
	msgbox ViridianCity_Text_GoShoppingInPewterOccasionally
	release
	end

ViridianCity_EventScript_WomanRoadBlocked::
	msgbox ViridianCity_Text_GrandpaHasntHadCoffeeYet
	closemessage
	applymovement LOCALID_VIRIDIAN_WOMAN, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

ViridianCity_EventScript_DreamEaterTutor::
	goto EventScript_DreamEaterTutor
	end

ViridianCity_EventScript_RoadBlocked::
	lockall
	textcolor NPC_TEXT_COLOR_MALE
	msgbox ViridianCity_Text_ThisIsPrivateProperty
	closemessage
	applymovement LOCALID_PLAYER, ViridianCity_Movement_WalkDown
	waitmovement 0
	releaseall
	end

ViridianCity_Movement_WalkDown::
	walk_down
	step_end

ViridianCity_EventScript_TutorialTriggerLeft::
	lockall
	textcolor NPC_TEXT_COLOR_MALE
	applymovement LOCALID_TUTORIAL_MAN, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	call ViridianCity_EventScript_DoTutorialBattle
	release
	end

ViridianCity_EventScript_TutorialTriggerRight::
	lockall
	textcolor NPC_TEXT_COLOR_MALE
	applymovement LOCALID_TUTORIAL_MAN, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	call ViridianCity_EventScript_DoTutorialBattle
	release
	end

ViridianCity_EventScript_DoTutorialBattle::
	msgbox ViridianCity_Text_ShowYouHowToCatchMons
	closemessage
	special StartOldManTutorialBattle
	waitstate
	lock
	faceplayer
	msgbox ViridianCity_Text_ThatWasEducationalTakeThis
	setvar VAR_MAP_SCENE_VIRIDIAN_CITY_OLD_MAN, 2
	giveitem ITEM_TEACHY_TV
	msgbox ViridianCity_Text_WatchThatToLearnBasics
	return

ViridianCity_Text_CanCarryMonsAnywhere::
	.string "Essas POKé BALLS na sua cintura! Você\n"
	.string "tem POKéMON, não tem?\p"
	.string "É ótimo poder levar e usar POKéMON a\n"
	.string "qualquer hora, em qualquer lugar.$"

ViridianCity_Text_GymClosedWonderWhoLeaderIs::
	.string "Este GINÁSIO POKéMON está sempre\n"
	.string "fechado.\p"
	.string "Quem será o LÍDER?$"

ViridianCity_Text_ViridiansGymLeaderReturned::
	.string "O LÍDER do GINÁSIO de VIRIDIAN voltou!$"

ViridianCity_Text_WantToKnowAboutCaterpillarMons::
	.string "Quer saber sobre os dois tipos de\n"
	.string "POKéMON lagarta?$"

ViridianCity_Text_OhOkayThen::
	.string "Ah, tudo bem, então!$"

ViridianCity_Text_ExplainCaterpieWeedle::
	.string "CATERPIE não tem veneno, mas WEEDLE\n"
	.string "tem.\p"
	.string "Cuidado para ele não acertar seus\n"
	.string "POKéMON com POISON STING.$"

ViridianCity_Text_GrandpaHasntHadCoffeeYet::
	.string "Ai, vovô! Não seja tão malvado!\p"
	.string "Me desculpe. É que ele ainda não tomou\n"
	.string "café.$"

ViridianCity_Text_GoShoppingInPewterOccasionally::
	.string "De vez em quando faço compras em\n"
	.string "PEWTER CITY.\p"
	.string "Para chegar lá, preciso passar pela\n"
	.string "trilha da VIRIDIAN FOREST.$"

ViridianCity_Text_ThisIsPrivateProperty::
	.string "Você está terminantemente proibido de\n"
	.string "passar por aqui!\p"
	.string "É propriedade particular!$"

ViridianCity_Text_ShowYouHowToCatchMons::
	.string "Pronto, tomei meu café. Era disso que eu\n"
	.string "precisava!\p"
	.string "Hum? O que é essa caixa vermelha?\p"
	.string "Ah, então você está completando a\n"
	.string "POKéDEX.\p"
	.string "Pois ouça um conselho.\p"
	.string "Sempre que você captura um POKéMON, a\n"
	.string "POKéDEX se atualiza sozinha.\p"
	.string "…O quê? Você não sabe capturar um\n"
	.string "POKéMON?\p"
	.string "Então é melhor eu mostrar!$"

ViridianCity_Text_ThatWasEducationalTakeThis::
	.string "Pronto! Diga lá: foi instrutivo, não foi?\p"
	.string "E tome, leve isto também.$"

ViridianCity_Text_WatchThatToLearnBasics::
	.string "Se houver algo que você não entenda,\n"
	.string "assista a isso.\p"
	.string "Ensina o básico para ser um TREINADOR\n"
	.string "POKéMON.$"

ViridianCity_Text_WeakenMonsFirstToCatch::
	.string "Pronto, tomei meu café. Era disso que eu\n"
	.string "precisava!\p"
	.string "Mas fiz forte demais. Fiquei com dor de\n"
	.string "cabeça…\p"
	.string "Aliás, está completando a POKéDEX?\p"
	.string "No começo, enfraqueça o POKéMON antes\n"
	.string "de tentar capturá-lo.$"

ViridianCity_Text_HowsTeachyTVHelping::
	.string "Pronto, tomei meu café. Era disso que eu\n"
	.string "precisava!\p"
	.string "Mas fiz forte demais. Fiquei com dor de\n"
	.string "cabeça…\p"
	.string "Aliás, a minha velha TEACHY TV está\n"
	.string "ajudando?$"

ViridianCity_Text_MyGrandsonOnTheShow::
	.string "Hahaha! É o meu neto que aparece no\n"
	.string "programa!\p"
	.string "Com ele ensinando, você vai aprender\n"
	.string "com certeza.$"

ViridianCity_Text_TooBusyForTeachyTV::
	.string "Hum… Não tem tempo nem para a TEACHY\n"
	.string "TV…\p"
	.string "Tempo é dinheiro, e nenhum dos dois\n"
	.string "deve ser desperdiçado…$"

ViridianCity_Text_CitySign::
	.string "VIRIDIAN CITY O Paraíso Sempre Verde$"

ViridianCity_Text_CatchMonsForEasierBattles::
	.string "DICAS DE TREINADOR\p"
	.string "Capture POKéMON e aumente a sua\n"
	.string "coleção.\p"
	.string "Quanto mais você tiver, mais fácil será\n"
	.string "batalhar.$"

ViridianCity_Text_MovesLimitedByPP::
	.string "DICAS DE TREINADOR\p"
	.string "O uso dos golpes é limitado pelos\n"
	.string "PONTOS DE PODER, os PP.\p"
	.string "Para recuperar os PP, descanse seus\n"
	.string "POKéMON num CENTRO POKéMON.$"

ViridianCity_Text_GymSign::
	.string "GINÁSIO POKéMON DE VIRIDIAN CITY$"

ViridianCity_Text_GymDoorsAreLocked::
	.string "As portas do GINÁSIO de VIRIDIAN\n"
	.string "estão trancadas…$"

