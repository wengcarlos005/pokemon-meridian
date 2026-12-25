CeruleanCity_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CeruleanCity_OnTransition
	.byte 0

CeruleanCity_OnTransition::
	setworldmapflag FLAG_WORLD_MAP_CERULEAN_CITY
	call_if_unset FLAG_GOT_SS_TICKET, CeruleanCity_EventScript_BlockExits
	end

CeruleanCity_EventScript_BlockExits::
	setobjectxyperm LOCALID_CERULEAN_POLICEMAN, 30, 12
	setobjectxyperm LOCALID_CERULEAN_SLOWBRO, 26, 31
	setobjectxyperm LOCALID_CERULEAN_LASS, 27, 31
	return

CeruleanCity_EventScript_RivalTriggerLeft::
	lockall
	setvar VAR_TEMP_1, 0
	goto CeruleanCity_EventScript_Rival
	end

CeruleanCity_EventScript_RivalTriggerMid::
	lockall
	setvar VAR_TEMP_1, 1
	setobjectxyperm LOCALID_CERULEAN_RIVAL, 23, 0
	goto CeruleanCity_EventScript_Rival
	end

CeruleanCity_EventScript_RivalTriggerRight::
	lockall
	setvar VAR_TEMP_1, 2
	setobjectxyperm LOCALID_CERULEAN_RIVAL, 24, 0
	goto CeruleanCity_EventScript_Rival
	end

CeruleanCity_EventScript_Rival::
	textcolor NPC_TEXT_COLOR_MALE
	setvar VAR_MAP_SCENE_ROUTE22, 2
	playbgm MUS_RG_ENCOUNTER_RIVAL, 0
	addobject LOCALID_CERULEAN_RIVAL
	applymovement LOCALID_CERULEAN_RIVAL, CeruleanCity_Movement_RivalEnter
	waitmovement 0
	msgbox CeruleanCity_Text_RivalIntro
	setvar VAR_LAST_TALKED, LOCALID_CERULEAN_RIVAL
	call_if_eq VAR_STARTER_MON, 2, CeruleanCity_EventScript_RivalSquirtle
	call_if_eq VAR_STARTER_MON, 1, CeruleanCity_EventScript_RivalBulbasaur
	call_if_eq VAR_STARTER_MON, 0, CeruleanCity_EventScript_RivalCharmander
	famechecker FAMECHECKER_BILL, 0
	msgbox CeruleanCity_Text_RivalPostBattle
	closemessage
	playbgm MUS_RG_RIVAL_EXIT, 0
	call_if_eq VAR_TEMP_1, 0, CeruleanCity_EventScript_RivalStartExit
	call_if_eq VAR_TEMP_1, 1, CeruleanCity_EventScript_RivalStartExit
	call_if_eq VAR_TEMP_1, 2, CeruleanCity_EventScript_RivalStartExitRight
	msgbox CeruleanCity_Text_OhRightLittlePresentAsFavor
	setvar VAR_MAP_SCENE_CERULEAN_CITY_RIVAL, 1
	setflag FLAG_GOT_FAME_CHECKER
	giveitem ITEM_FAME_CHECKER
	msgbox CeruleanCity_Text_ExplainFameCheckerSmellYa
	closemessage
	applymovement LOCALID_CERULEAN_RIVAL, CeruleanCity_Movement_RivalExit
	waitmovement 0
	fadedefaultbgm
	removeobject LOCALID_CERULEAN_RIVAL
	releaseall
	end

CeruleanCity_EventScript_RivalSquirtle::
	trainerbattle_no_intro TRAINER_RIVAL_CERULEAN_SQUIRTLE, CeruleanCity_Text_RivalDefeat
	return

CeruleanCity_EventScript_RivalBulbasaur::
	trainerbattle_no_intro TRAINER_RIVAL_CERULEAN_BULBASAUR, CeruleanCity_Text_RivalDefeat
	return

CeruleanCity_EventScript_RivalCharmander::
	trainerbattle_no_intro TRAINER_RIVAL_CERULEAN_CHARMANDER, CeruleanCity_Text_RivalDefeat
	return

CeruleanCity_EventScript_RivalStartExit::
	applymovement LOCALID_PLAYER, CeruleanCity_Movement_PlayerWatchRivalExit
	applymovement LOCALID_CERULEAN_RIVAL, CeruleanCity_Movement_RivalStartExit
	waitmovement 0
	return

CeruleanCity_EventScript_RivalStartExitRight::
	applymovement LOCALID_PLAYER, CeruleanCity_Movement_PlayerWatchRivalExitRight
	applymovement LOCALID_CERULEAN_RIVAL, CeruleanCity_Movement_RivalStartExitRight
	waitmovement 0
	return

CeruleanCity_Movement_PlayerWatchRivalExit::
	delay_16
	delay_8
	walk_in_place_faster_right
	delay_16
	walk_in_place_faster_down
	step_end

CeruleanCity_Movement_PlayerWatchRivalExitRight::
	delay_16
	delay_8
	walk_in_place_faster_left
	delay_16
	walk_in_place_faster_down
	step_end

CeruleanCity_Movement_RivalEnter::
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

CeruleanCity_Movement_RivalStartExit::
	walk_right
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	delay_16
	delay_16
	walk_left
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

CeruleanCity_Movement_RivalStartExitRight::
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	delay_16
	delay_16
	walk_right
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

CeruleanCity_Movement_RivalExit::
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

CeruleanCity_EventScript_Grunt::
	lock
	faceplayer
	goto_if_defeated TRAINER_TEAM_ROCKET_GRUNT_5, CeruleanCity_EventScript_GruntDefeated
	message CeruleanCity_Text_GruntIntro
	waitmessage
	playbgm MUS_RG_ENCOUNTER_ROCKET, 0
	waitbuttonpress
	trainerbattle_no_intro TRAINER_TEAM_ROCKET_GRUNT_5, CeruleanCity_Text_GruntDefeat
	setvar VAR_MAP_SCENE_CERULEAN_CITY_ROCKET, 1
	goto CeruleanCity_EventScript_GruntDefeated
	end

CeruleanCity_EventScript_GruntDefeated::
	msgbox CeruleanCity_Text_OkayIllReturnStolenTM
	checkitemspace ITEM_TM28
	goto_if_eq VAR_RESULT, FALSE, CeruleanCity_EventScript_NoRoomForTM28
	giveitem_msg CeruleanCity_Text_RecoveredTM28FromGrunt, ITEM_TM28
	msgbox CeruleanCity_Text_BetterGetMovingBye
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_CERULEAN_GRUNT
	fadescreenswapbuffers FADE_FROM_BLACK
	setflag FLAG_GOT_TM28_FROM_ROCKET
	release
	end

CeruleanCity_EventScript_NoRoomForTM28::
	textcolor NPC_TEXT_COLOR_MALE
	msgbox CeruleanCity_Text_MakeRoomForThisCantRun
	release
	end

CeruleanCity_EventScript_GruntTriggerTop::
	lockall
	setvar VAR_TEMP_1, 0
	applymovement LOCALID_CERULEAN_GRUNT, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	goto CeruleanCity_EventScript_GruntTrigger
	end

CeruleanCity_EventScript_GruntTriggerBottom::
	lockall
	setvar VAR_TEMP_1, 1
	applymovement LOCALID_CERULEAN_GRUNT, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	goto CeruleanCity_EventScript_GruntTrigger
	end

CeruleanCity_EventScript_GruntTrigger::
	textcolor NPC_TEXT_COLOR_MALE
	msgbox CeruleanCity_Text_GruntIntro
	setvar VAR_LAST_TALKED, LOCALID_CERULEAN_GRUNT
	trainerbattle_no_intro TRAINER_TEAM_ROCKET_GRUNT_5, CeruleanCity_Text_GruntDefeat
	setvar VAR_MAP_SCENE_CERULEAN_CITY_ROCKET, 1
	goto CeruleanCity_EventScript_GruntDefeated
	end

CeruleanCity_EventScript_Policeman::
	lock
	faceplayer
	msgbox CeruleanCity_Text_PeopleHereWereRobbed
	closemessage
	applymovement LOCALID_CERULEAN_POLICEMAN, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

CeruleanCity_EventScript_LittleBoy::
	lock
	faceplayer
	goto_if_set FLAG_GOT_SS_TICKET, CeruleanCity_EventScript_LittleBoySlowbroMoved
	msgbox CeruleanCity_Text_IfSlowbroWasntThereCouldCutTree
	release
	end

CeruleanCity_EventScript_LittleBoySlowbroMoved::
	msgbox CeruleanCity_Text_YouCanCutDownSmallTrees
	release
	end

CeruleanCity_EventScript_BaldingMan::
	msgbox CeruleanCity_Text_PokemonEncyclopediaAmusing, MSGBOX_NPC
	end

CeruleanCity_EventScript_Youngster::
	msgbox CeruleanCity_Text_TrainerLifeIsToughIsntIt, MSGBOX_NPC
	end

CeruleanCity_EventScript_CeruleanCaveGuard::
	msgbox CeruleanCity_Text_ThisIsCeruleanCave, MSGBOX_NPC
	end

CeruleanCity_EventScript_Woman::
	lock
	faceplayer
	msgbox CeruleanCity_Text_WantBrightRedBicycle
	closemessage
	applymovement LOCALID_CERULEAN_WOMAN, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

CeruleanCity_EventScript_Lass::
	lock
	random 3
	copyvar VAR_0x8008, VAR_RESULT
	call_if_eq VAR_0x8008, 0, CeruleanCity_EventScript_SlowbroCommand1
	call_if_eq VAR_0x8008, 1, CeruleanCity_EventScript_SlowbroCommand2
	call_if_eq VAR_0x8008, 2, CeruleanCity_EventScript_SlowbroCommand3
	waitmessage
	delay 40
	playse SE_PIN
	applymovement LOCALID_CERULEAN_SLOWBRO, Common_Movement_QuestionMark
	waitmovement 0
	delay 30
	call_if_eq VAR_0x8008, 0, CeruleanCity_EventScript_SlowbroFailed1
	call_if_eq VAR_0x8008, 1, CeruleanCity_EventScript_SlowbroFailed2
	call_if_eq VAR_0x8008, 2, CeruleanCity_EventScript_SlowbroFailed3
	release
	end

CeruleanCity_EventScript_SlowbroCommand1::
	message CeruleanCity_Text_SlowbroUseSonicboom
	return

CeruleanCity_EventScript_SlowbroCommand2::
	message CeruleanCity_Text_SlowbroPunch
	return

CeruleanCity_EventScript_SlowbroCommand3::
	message CeruleanCity_Text_SlowbroWithdraw
	return

CeruleanCity_EventScript_SlowbroFailed1::
	msgbox CeruleanCity_Text_SlowbroPayAttention
	return

CeruleanCity_EventScript_SlowbroFailed2::
	msgbox CeruleanCity_Text_NoYouBlewItAgain
	return

CeruleanCity_EventScript_SlowbroFailed3::
	msgbox CeruleanCity_Text_HardToControlMonsObedience
	return

CeruleanCity_EventScript_Slowbro::
	lock
	random 4
	copyvar VAR_0x8008, VAR_RESULT
	call_if_eq VAR_0x8008, 0, CeruleanCity_EventScript_SlowbroText1
	call_if_eq VAR_0x8008, 1, CeruleanCity_EventScript_SlowbroText2
	call_if_eq VAR_0x8008, 2, CeruleanCity_EventScript_SlowbroText3
	call_if_eq VAR_0x8008, 3, CeruleanCity_EventScript_SlowbroText4
	release
	end

CeruleanCity_EventScript_SlowbroText1::
	msgbox CeruleanCity_Text_SlowbroTookSnooze
	return

CeruleanCity_EventScript_SlowbroText2::
	msgbox CeruleanCity_Text_SlowbroLoafingAround
	return

CeruleanCity_EventScript_SlowbroText3::
	msgbox CeruleanCity_Text_SlowbroTurnedAway
	return

CeruleanCity_EventScript_SlowbroText4::
	msgbox CeruleanCity_Text_SlowbroIgnoredOrders
	return

CeruleanCity_EventScript_CitySign::
	msgbox CeruleanCity_Text_CitySign, MSGBOX_SIGN
	end

CeruleanCity_EventScript_TrainerTips::
	msgbox CeruleanCity_Text_TrainerTipsHeldItems, MSGBOX_SIGN
	end

CeruleanCity_EventScript_BikeShopSign::
	msgbox CeruleanCity_Text_BikeShopSign, MSGBOX_SIGN
	end

CeruleanCity_EventScript_GymSign::
	lockall
	famechecker FAMECHECKER_MISTY, 0
	msgbox CeruleanCity_Text_GymSign
	releaseall
	end

CeruleanCity_Text_RivalIntro::
	.string "{RIVAL}: E aí, {PLAYER}!\p"
	.string "Você ainda está penando por aqui?\p"
	.string "Eu estou arrasando! Capturei um monte\n"
	.string "de POKéMON fortes e espertos!\p"
	.string "Deixe eu ver o que você capturou,\n"
	.string "{PLAYER}!$"

CeruleanCity_Text_RivalDefeat::
	.string "Ei! Calma aí! Você já venceu!$"

CeruleanCity_Text_RivalPostBattle::
	.string "{RIVAL}: Ei, adivinhe só!\p"
	.string "Fui à casa do BILL, e ele me mostrou os\n"
	.string "POKéMON raros dele.\p"
	.string "Enchi várias páginas da minha POKéDEX!\p"
	.string "Afinal, BILL é famoso no mundo todo\n"
	.string "como POKéMANÍACO.\p"
	.string "Foi ele quem inventou o Sistema de\n"
	.string "Armazenamento de POKéMON do PC.\p"
	.string "Já que você usa o sistema, devia ir lá\n"
	.string "agradecer.\p"
	.string "Bom, é hora de eu ir! Fui!$"

CeruleanCity_Text_OhRightLittlePresentAsFavor::
	.string "Ah, é mesmo.\p"
	.string "Tenho pena de você. Sério. Vive ficando\n"
	.string "para trás.\p"
	.string "Então vou lhe dar um presentinho, de\n"
	.string "favor.$"

CeruleanCity_Text_ExplainFameCheckerSmellYa::
	.string "Para quem gosta de fofoca, como você…\n"
	.string "é perfeito.\p"
	.string "Eu não preciso, porque não ligo para os\n"
	.string "outros.\p"
	.string "Pronto, agora fui mesmo. Até!$"

CeruleanCity_Text_GruntIntro::
	.string "Ei! Saia daí! O quintal não é seu!\p"
	.string "…Hã? Eu?\p"
	.string "Só estou de passagem! Não acredita em\n"
	.string "mim?{PLAY_BGM}{MUS_RG_ENCOUNTER_ROCKET}$"

CeruleanCity_Text_GruntDefeat::
	.string "RECRUTA: Pare! Eu me rendo! Vou embora\n"
	.string "quietinho!$"

CeruleanCity_Text_OkayIllReturnStolenTM::
	.string "…Tá. Eu devolvo a TM que roubei.$"

CeruleanCity_Text_RecoveredTM28FromGrunt::
	.string "{PLAYER} recuperou a TM28 do RECRUTA DA\n"
	.string "EQUIPE ROCKET.$"

CeruleanCity_Text_BetterGetMovingBye::
	.string "Melhor eu dar no pé! Tchau!$"

CeruleanCity_Text_MakeRoomForThisCantRun::
	.string "Abra espaço para isto! Só posso fugir\n"
	.string "depois de devolver!$"

CeruleanCity_Text_TrainerLifeIsToughIsntIt::
	.string "Você também é TREINADOR?\p"
	.string "Colecionar, batalhar… É uma vida dura,\n"
	.string "não é?$"

CeruleanCity_Text_YouCanCutDownSmallTrees::
	.string "Sabia que dá para cortar árvores\n"
	.string "pequenas com CUT?\p"
	.string "Até aquela arvorezinha em frente à\n"
	.string "loja.\p"
	.string "Mas acho que há um jeito de dar a volta.$"

CeruleanCity_Text_IfSlowbroWasntThereCouldCutTree::
	.string "Se aquele SLOWBRO não estivesse ali,\n"
	.string "você poderia usar CUT na arvorezinha.\p"
	.string "Assim, chegaria ao outro lado.\p"
	.string "Mas acho que há um jeito de dar a volta.$"

CeruleanCity_Text_PokemonEncyclopediaAmusing::
	.string "Você está fazendo uma enciclopédia de\n"
	.string "POKéMON? Parece divertido.$"

CeruleanCity_Text_PeopleHereWereRobbed::
	.string "As pessoas daqui foram roubadas.\p"
	.string "É óbvio que a EQUIPE ROCKET está por\n"
	.string "trás deste crime terrível!\p"
	.string "Até a nossa POLÍCIA tem dificuldade\n"
	.string "com os ROCKETS!$"

CeruleanCity_Text_SlowbroUseSonicboom::
	.string "Certo! SLOWBRO! Use SONICBOOM!$"

CeruleanCity_Text_SlowbroPayAttention::
	.string "Vamos, SLOWBRO, preste atenção!$"

CeruleanCity_Text_SlowbroPunch::
	.string "SLOWBRO, soco!$"

CeruleanCity_Text_NoYouBlewItAgain::
	.string "Não! Errou de novo!$"

CeruleanCity_Text_SlowbroWithdraw::
	.string "SLOWBRO, WITHDRAW!$"

CeruleanCity_Text_HardToControlMonsObedience::
	.string "Não! Está errado! É tão difícil\n"
	.string "controlar POKéMON!\p"
	.string "A obediência deles depende da sua\n"
	.string "habilidade como TREINADOR.$"

CeruleanCity_Text_SlowbroTookSnooze::
	.string "SLOWBRO tirou um cochilo…$"

CeruleanCity_Text_SlowbroLoafingAround::
	.string "SLOWBRO está de bobeira…$"

CeruleanCity_Text_SlowbroTurnedAway::
	.string "SLOWBRO virou as costas…$"

CeruleanCity_Text_SlowbroIgnoredOrders::
	.string "SLOWBRO ignorou a ordem…$"

CeruleanCity_Text_WantBrightRedBicycle::
	.string "Quero uma bicicleta bem vermelha.\p"
	.string "Vou deixá-la em casa, para não sujar.$"

CeruleanCity_Text_ThisIsCeruleanCave::
	.string "Esta é a CERULEAN CAVE.\p"
	.string "POKéMON terrivelmente fortes vivem aí\n"
	.string "dentro.\p"
	.string "Só um TREINADOR muito especial pode\n"
	.string "entrar.\p"
	.string "Para começar, você teria que ser\n"
	.string "CAMPEÃO da LIGA POKéMON.\p"
	.string "E, além disso, ter realizado um grande\n"
	.string "feito.$"

CeruleanCity_Text_CitySign::
	.string "CERULEAN CITY Uma aura azul e\n"
	.string "misteriosa a envolve$"

CeruleanCity_Text_TrainerTipsHeldItems::
	.string "DICAS DE TREINADOR\p"
	.string "Um POKéMON pode segurar um item.\p"
	.string "Alguns itens podem até ser usados por\n"
	.string "ele durante a batalha.$"

CeruleanCity_Text_BikeShopSign::
	.string "Grama e cavernas sem dificuldade! LOJA\n"
	.string "DE BICICLETAS$"

CeruleanCity_Text_GymSign::
	.string "GINÁSIO POKéMON DE CERULEAN CITY\n"
	.string "LÍDER: MISTY A sereia travessa!$"

