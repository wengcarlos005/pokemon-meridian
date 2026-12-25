TrainerTower_Lobby_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, TrainerTower_Lobby_OnResume
	map_script MAP_SCRIPT_ON_RETURN_TO_FIELD, TrainerTower_Lobby_OnReturnToField
	map_script MAP_SCRIPT_ON_TRANSITION, TrainerTower_Lobby_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, TrainerTower_Lobby_OnLoad
	map_script MAP_SCRIPT_ON_FRAME_TABLE, TrainerTower_Lobby_OnFrame
	.byte 0

TrainerTower_Lobby_OnResume::
	setvar VAR_TEMP_2, 0
	ttower_resumetimer
	ttower_shouldexit
	goto_if_eq VAR_RESULT, FALSE, TrainerTower_Lobby_OnResumeEnd
	@ Never reached, above always FALSE
	setvar VAR_TEMP_0, 0
	setobjectxy LOCALID_PLAYER, 9, 7
	applymovement LOCALID_PLAYER, TrainerTower_Lobby_Movement_FaceReceptionist
TrainerTower_Lobby_OnResumeEnd::
	end

TrainerTower_Lobby_OnReturnToField::
	addobject LOCALID_TOWER_NURSE
	addobject LOCALID_TOWER_MART_CLERK
	addobject LOCALID_TOWER_RECEPTIONIST
	addobject LOCALID_TOWER_COOLTRAINER_F
	addobject LOCALID_TOWER_BALDING_MAN
	end

TrainerTower_Lobby_OnLoad::
	call_if_eq VAR_TEMP_D, 17, TrainerTower_Lobby_OpenCounterBarrier
	end

TrainerTower_Lobby_OpenCounterBarrier::
	setmetatile 17, 10, METATILE_TrainerTower_Floor_ShadeBottomLeft, 0
	return

TrainerTower_Lobby_OnTransition::
	setworldmapflag FLAG_WORLD_MAP_TRAINER_TOWER_LOBBY
	getplayerxy VAR_TEMP_D, VAR_RESULT
	end

TrainerTower_Lobby_OnFrame::
	map_script_2 VAR_TEMP_0, 0, TrainerTower_Lobby_EventScript_Enter
	map_script_2 VAR_TEMP_D, 17, TrainerTower_Lobby_EventScript_ExitElevator
	.2byte 0

TrainerTower_Lobby_EventScript_ExitElevator::
	lockall
	applymovement LOCALID_PLAYER, TrainerTower_Lobby_Movement_ExitElevator
	waitmovement 0
	setmetatile 17, 10, METATILE_TrainerTower_CounterBarrier, 1
	special DrawWholeMapView
	playse SE_CLICK
	waitse
	setvar VAR_TEMP_D, 0
	releaseall
	end

TrainerTower_Lobby_Movement_ExitElevator::
	walk_down
	walk_down
	step_end

TrainerTower_Lobby_EventScript_Enter::
	setvar VAR_TEMP_0, 1
	ttower_getchallengestatus
	switch VAR_RESULT
	case TT_CHALLENGE_STATUS_LOST, TrainerTower_Lobby_EventScript_LostChallenge
	case TT_CHALLENGE_STATUS_UNK, TrainerTower_Lobby_EventScript_ExitChallengeSpeakToReceptionist
	case TT_CHALLENGE_STATUS_NORMAL, TrainerTower_Lobby_EventScript_EnterEnd

TrainerTower_Lobby_EventScript_LostChallenge::
	lock
	faceplayer
	applymovement LOCALID_PLAYER, TrainerTower_Lobby_Movement_FaceReceptionist
	textcolor NPC_TEXT_COLOR_FEMALE
	msgbox TrainerTower_Lobby_Text_TooBadComeBackTryAgain
	goto TrainerTower_Lobby_EventScript_ExitChallenge

@ Presumably E-Reader related
TrainerTower_Lobby_EventScript_ExitChallengeSpeakToReceptionist::
	lock
	faceplayer
	applymovement LOCALID_PLAYER, TrainerTower_Lobby_Movement_FaceReceptionist
	textcolor NPC_TEXT_COLOR_FEMALE
	msgbox TrainerTower_Lobby_Text_MoveCounterHereWhenTrainersSwitch
TrainerTower_Lobby_EventScript_ExitChallenge::
	closemessage
	applymovement LOCALID_PLAYER, TrainerTower_Lobby_Movement_WalkDown
	waitmovement 0
	setvar VAR_MAP_SCENE_TRAINER_TOWER, 0
	release
TrainerTower_Lobby_EventScript_EnterEnd::
	end

TrainerTower_Lobby_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

TrainerTower_Lobby_EventScript_Receptionist::
	lock
	faceplayer
	ttower_getbeatchallenge
	goto_if_eq VAR_RESULT, TRUE, TrainerTower_Lobby_EventScript_ThanksForCompeting
	msgbox TrainerTower_Lobby_Text_GiveItYourBest
	goto TrainerTower_Lobby_EventScript_ReceptionistEnd

TrainerTower_Lobby_EventScript_ThanksForCompeting::
	msgbox TrainerTower_Lobby_Text_ThanksForCompeting
TrainerTower_Lobby_EventScript_ReceptionistEnd::
	release
	end

TrainerTower_Lobby_EventScript_MartClerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart TrainerTower_Lobby_Mart_Items
	msgbox gText_PleaseComeAgain
	release
	end

	.align 2
TrainerTower_Lobby_Mart_Items::
	.2byte ITEM_ULTRA_BALL
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_FULL_RESTORE
	.2byte ITEM_MAX_POTION
	.2byte ITEM_HYPER_POTION
	.2byte ITEM_REVIVE
	.2byte ITEM_FULL_HEAL
	.2byte ITEM_ESCAPE_ROPE
	.2byte ITEM_MAX_REPEL
	.2byte ITEM_NONE
	release
	end

TrainerTower_Lobby_EventScript_EntryTrigger::
	lockall
	applymovement LOCALID_PLAYER, TrainerTower_Lobby_Movement_FaceReceptionist
	textcolor NPC_TEXT_COLOR_FEMALE
	msgbox TrainerTower_Lobby_Text_WelcomeToTrainerTower
	ttower_getnumfloors
	goto_if_eq VAR_RESULT, FALSE, TrainerTower_Lobby_EventScript_AllFloorsUsed
	msgbox TrainerTower_Lobby_Text_TrainersUpToFloorNum
	goto TrainerTower_Lobby_EventScript_AskEnterChallenge

TrainerTower_Lobby_EventScript_AllFloorsUsed::
	msgbox TrainerTower_Lobby_Text_TrainersUpEighthFloor
TrainerTower_Lobby_EventScript_AskEnterChallenge::
	message TrainerTower_Lobby_Text_LikeToChallengeTrainers
	waitmessage
	multichoice 18, 6, MULTI_YESNOINFO, FALSE
	switch VAR_RESULT
	case 0, TrainerTower_Lobby_EventScript_ChooseChallenge
	case 1, TrainerTower_Lobby_EventScript_DeclineChallenge
	case 2, TrainerTower_Lobby_EventScript_ChallengeInfo
	case MULTI_B_PRESSED, TrainerTower_Lobby_EventScript_DeclineChallenge
	end

TrainerTower_Lobby_EventScript_ChallengeInfo::
	msgbox TrainerTower_Lobby_Text_ExplainTrainerTower
	goto TrainerTower_Lobby_EventScript_AskEnterChallenge
	end

TrainerTower_Lobby_EventScript_ChooseChallenge::
	multichoice 13, 3, MULTI_TRAINER_TOWER_MODE, FALSE
	switch VAR_RESULT
	case 0, TrainerTower_Lobby_EventScript_BeginChallenge
	case 1, TrainerTower_Lobby_EventScript_BeginChallenge
	case 2, TrainerTower_Lobby_EventScript_BeginChallenge
	case 3, TrainerTower_Lobby_EventScript_BeginChallenge
	case 4, TrainerTower_Lobby_EventScript_DeclineChallenge
	case MULTI_B_PRESSED, TrainerTower_Lobby_EventScript_DeclineChallenge
	end

TrainerTower_Lobby_EventScript_BeginChallenge::
	copyvar VAR_0x8005, VAR_RESULT
	setvar VAR_MAP_SCENE_TRAINER_TOWER, 1
	special HealPlayerParty
	msgbox TrainerTower_Lobby_Text_StartClockGetSetGo
	ttower_startchallenge
	releaseall
	end

TrainerTower_Lobby_EventScript_DeclineChallenge::
	msgbox TrainerTower_Lobby_Text_PleaseVisitUsAgain
	closemessage
	applymovement LOCALID_PLAYER, TrainerTower_Lobby_Movement_WalkDown
	waitmovement 0
	releaseall
	end

TrainerTower_Lobby_Movement_FaceReceptionist::
	face_right
	step_end

TrainerTower_Lobby_Movement_WalkDown::
	walk_down
	step_end

TrainerTower_Lobby_EventScript_ShowRecords::
	lockall
	fadescreen FADE_TO_BLACK
	setvar VAR_0x8004, 1
	special ShowTrainerHillRecords
	releaseall
	end

TrainerTower_Lobby_EventScript_CooltrainerF::
	msgbox TrainerTower_Lobby_Text_WonderWhatKindsOfTrainers, MSGBOX_NPC
	end

TrainerTower_Lobby_EventScript_BaldingMan::
	msgbox TrainerTower_Lobby_Text_StairsTougherThanAnyBattle, MSGBOX_NPC
	end

@ All Trainer Tower text (Lobby and Roof) is interleaved here

TrainerTower_Lobby_Text_WelcomeToTrainerTower::
	.string "Olá!\p"
	.string "Boas-vindas à TORRE DOS TREINADORES,\n"
	.string "onde se reúne gente de todo lugar!$"

TrainerTower_Lobby_Text_TrainersUpToFloorNum::
	.string "TREINADORES do mundo todo vêm\n"
	.string "batalhar aqui.\p"
	.string "Deixe eu ver…\p"
	.string "No momento, só há TREINADORES até o\n"
	.string "Andar {STR_VAR_1}.$"

TrainerTower_Lobby_Text_TrainersUpEighthFloor::
	.string "Há TREINADORES à sua espera até o\n"
	.string "oitavo andar.$"

TrainerTower_Lobby_Text_LikeToChallengeTrainers::
	.string "Quer desafiar os TREINADORES que\n"
	.string "esperam?$"

TrainerTower_Lobby_Text_StartClockGetSetGo::
	.string "Certo, vou ligar o cronômetro. Dê tudo\n"
	.string "de si.\p"
	.string "Em suas marcas…\p"
	.string "Preparar…\p"
	.string "Já!$"

TrainerTower_Lobby_Text_PleaseVisitUsAgain::
	.string "Volte sempre!$"

TrainerTower_Lobby_Text_TooBadComeBackTryAgain::
	.string "Que pena.\p"
	.string "Acho que você se esforçou demais nas\n"
	.string "batalhas.\p"
	.string "Volte e tente de novo!$"

TrainerTower_Lobby_Text_GiveItYourBest::
	.string "Espero que dê o seu melhor.$"

TrainerTower_Lobby_Text_MoveCounterHereWhenTrainersSwitch::
	.string "Quando os TREINADORES trocam de lugar,\n"
	.string "é uma correria.\p"
	.string "Para evitar o tumulto, trouxemos o\n"
	.string "balcão para cá.\p"
	.string "Desculpe o transtorno.$"

TrainerTower_Roof_Text_ImOwnerBattledPerfectly::
	.string "Olá…\p"
	.string "Sou o dono desta TORRE…\p"
	.string "Como o céu se estende sobre este\n"
	.string "terraço…\p"
	.string "A carícia dos ventos aqui em cima…\p"
	.string "Tudo é tão perfeito…\p"
	.string "E o seu jeito de batalhar… também foi a\n"
	.string "perfeição…$"

TrainerTower_Roof_Text_ThisIsForYou::
	.string "Isto é para você…$"

TrainerTower_Roof_Text_DoneItInRecordTime::
	.string "Oh! Estupendo!\p"
	.string "É maravilhoso ter chegado aqui tão\n"
	.string "rápido.\p"
	.string "Aliás, foi em tempo recorde…\p"
	.string "Vou mandar anotar seu recorde no\n"
	.string "balcão.$"

TrainerTower_Roof_Text_TookSweetTimeGettingHere::
	.string "Parece que você veio sem pressa\n"
	.string "nenhuma…$"

TrainerTower_Roof_Text_IdLikeToSeeBetterTime::
	.string "Gostaria de ver um tempo melhor…\p"
	.string "Conto com você.\p"
	.string "Até lá, adeus…$"

TrainerTower_Text_XMinYZSec::
	.string "{STR_VAR_1} min {STR_VAR_2},{STR_VAR_3}\n"
	.string "s$"

TrainerTower_Lobby_Text_HereAreTheResults::
	.string "せいせきひょうです$"

TrainerTower_Lobby_Text_NeedTwoMonsForDouble::
	.string "Esta é uma batalha de dois contra dois.\p"
	.string "Só pode batalhar quem tiver pelo menos\n"
	.string "dois POKéMON.$"

TrainerTower_Lobby_Text_ExplainTrainerTower::
	.string "Na TORRE DOS TREINADORES, há uma prova\n"
	.string "chamada CONTRA O TEMPO.\p"
	.string "Marcamos o tempo que você leva do\n"
	.string "balcão até o DONO, no terraço.\p"
	.string "Os melhores tempos ficam no Quadro de\n"
	.string "Tempos.\p"
	.string "Dispute com os amigos para ver quem é\n"
	.string "mais rápido.\p"
	.string "Aqui não se ganha EXP. nem dinheiro ao\n"
	.string "vencer TREINADORES.$"

TrainerTower_Lobby_Text_ThanksForCompeting::
	.string "Obrigado por participar!$"

TrainerTower_Lobby_Text_WonderWhatKindsOfTrainers::
	.string "Vim descobrir se sou bom mesmo.\p"
	.string "Que TREINADORES será que me esperam?\p"
	.string "Que nervoso!$"

TrainerTower_Lobby_Text_StairsTougherThanAnyBattle::
	.string "Arf, arf… Arf…\p"
	.string "Esqueça as batalhas! Estas escadas…\n"
	.string "São piores que qualquer batalha…$"

