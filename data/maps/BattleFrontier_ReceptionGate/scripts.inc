BattleFrontier_ReceptionGate_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, BattleFrontier_ReceptionGate_OnFrame
	map_script MAP_SCRIPT_ON_TRANSITION, BattleFrontier_ReceptionGate_OnTransition
	.byte 0

BattleFrontier_ReceptionGate_OnTransition:
	setflag FLAG_LANDMARK_BATTLE_FRONTIER
	end

BattleFrontier_ReceptionGate_OnFrame:
	map_script_2 VAR_HAS_ENTERED_BATTLE_FRONTIER, 0, BattleFrontier_ReceptionGate_EventScript_FirstTimeEntering
	.2byte 0

BattleFrontier_ReceptionGate_EventScript_FirstTimeEntering::
	lockall
	setvar VAR_HAS_ENTERED_BATTLE_FRONTIER, 1
	playse SE_PIN
	applymovement LOCALID_FRONTIER_RECEPTION_GREETER, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_FRONTIER_RECEPTION_GREETER, Common_Movement_Delay48
	waitmovement 0
	msgbox BattleFrontier_ReceptionGate_Text_FirstTimeHereThisWay, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, BattleFrontier_ReceptionGate_Movement_PlayerApproachCounter
	waitmovement 0
	goto BattleFrontier_ReceptionGate_EventScript_ScottScene
	end

BattleFrontier_ReceptionGate_EventScript_ScottScene::
	msgbox BattleFrontier_ReceptionGate_Text_WelcomeToBattleFrontier, MSGBOX_DEFAULT
	msgbox BattleFrontier_ReceptionGate_Text_IssueFrontierPass, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message BattleFrontier_ReceptionGate_Text_ObtainedFrontierPass
	waitfanfare
	waitmessage
	msgbox BattleFrontier_ReceptionGate_Text_PlacedTrainerCardInFrontierPass, MSGBOX_DEFAULT
	setflag FLAG_SYS_FRONTIER_PASS
	msgbox BattleFrontier_ReceptionGate_Text_EnjoyBattleFrontier, MSGBOX_DEFAULT
	msgbox BattleFrontier_ReceptionGate_Text_IfItIsntPlayerYouCame, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_FRONTIER_RECEPTION_GREETER, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_FRONTIER_RECEPTION_GUIDE, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_FRONTIER_RECEPTION_GREETER, Common_Movement_ExclamationMark
	applymovement LOCALID_FRONTIER_RECEPTION_GUIDE, Common_Movement_ExclamationMark
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox BattleFrontier_ReceptionGate_Text_OhMrScottGoodDay, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_FRONTIER_RECEPTION_GREETER, BattleFrontier_ReceptionGate_Movement_GreeterFaceScott
	applymovement LOCALID_FRONTIER_RECEPTION_GUIDE, BattleFrontier_ReceptionGate_Movement_FacilityGuideFaceScott
	applymovement LOCALID_PLAYER, BattleFrontier_ReceptionGate_Movement_PlayerFaceScott
	applymovement LOCALID_FRONTIER_RECEPTION_SCOTT, BattleFrontier_ReceptionGate_Movement_ScottEnter
	waitmovement 0
	msgbox BattleFrontier_ReceptionGate_Text_ScottGreatToSeeYouHere, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_FRONTIER_RECEPTION_SCOTT, BattleFrontier_ReceptionGate_Movement_ScottExit
	waitmovement 0
	removeobject LOCALID_FRONTIER_RECEPTION_SCOTT
	releaseall
	end

BattleFrontier_ReceptionGate_Movement_PlayerApproachCounter:
	walk_up
	walk_up
	walk_left
	walk_left
	step_end

BattleFrontier_ReceptionGate_Movement_PlayerFaceScott:
	delay_16
	delay_16
	delay_16
	delay_8
	walk_in_place_faster_right
	step_end

@ Unused
BattleFrontier_ReceptionGate_Movement_WalkDown:
	walk_down
	walk_down
	step_end

BattleFrontier_ReceptionGate_Movement_ScottEnter:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_left
	step_end

BattleFrontier_ReceptionGate_Movement_ScottExit:
	walk_right
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

BattleFrontier_ReceptionGate_Movement_GreeterFaceScott:
	delay_16
	delay_16
	delay_16
	delay_8
	walk_in_place_faster_right
	step_end

BattleFrontier_ReceptionGate_Movement_FacilityGuideFaceScott:
	delay_16
	delay_16
	delay_16
	delay_8
	walk_in_place_faster_left
	step_end

BattleFrontier_ReceptionGate_EventScript_Greeter::
	lock
	faceplayer
	msgbox BattleFrontier_ReceptionGate_Text_WelcomeToBattleFrontier, MSGBOX_DEFAULT
	msgbox BattleFrontier_ReceptionGate_Text_EnjoyBattleFrontier, MSGBOX_DEFAULT
	release
	end

BattleFrontier_ReceptionGate_EventScript_FacilityGuide::
	lock
	faceplayer
	msgbox BattleFrontier_ReceptionGate_Text_YourGuideToFacilities, MSGBOX_DEFAULT
	goto BattleFrontier_ReceptionGate_EventScript_ChooseFacilityToLearnAbout
	end

BattleFrontier_ReceptionGate_EventScript_ChooseFacilityToLearnAbout::
	message BattleFrontier_ReceptionGate_Text_LearnAboutWhich2
	waitmessage
	setvar VAR_0x8004, SCROLL_MULTI_BF_RECEPTIONIST
	special ShowScrollableMultichoice
	switch VAR_RESULT
	case 0, BattleFrontier_ReceptionGate_EventScript_BattleTower
	case 1, BattleFrontier_ReceptionGate_EventScript_BattleDome
	case 2, BattleFrontier_ReceptionGate_EventScript_BattlePalace
	case 3, BattleFrontier_ReceptionGate_EventScript_BattleArena
	case 4, BattleFrontier_ReceptionGate_EventScript_BattleFactory
	case 5, BattleFrontier_ReceptionGate_EventScript_BattlePike
	case 6, BattleFrontier_ReceptionGate_EventScript_BattlePyramid
	case 7, BattleFrontier_ReceptionGate_EventScript_RankingHall
	case 8, BattleFrontier_ReceptionGate_EventScript_ExchangeCorner
	case 9, BattleFrontier_ReceptionGate_EventScript_ExitFacilityGuide
	case MULTI_B_PRESSED, BattleFrontier_ReceptionGate_EventScript_ExitFacilityGuide
	end

BattleFrontier_ReceptionGate_EventScript_BattleTower::
	msgbox BattleFrontier_ReceptionGate_Text_BattleTowerInfo, MSGBOX_DEFAULT
	goto BattleFrontier_ReceptionGate_EventScript_ChooseFacilityToLearnAbout
	end

BattleFrontier_ReceptionGate_EventScript_BattleDome::
	msgbox BattleFrontier_ReceptionGate_Text_BattleDomeInfo, MSGBOX_DEFAULT
	goto BattleFrontier_ReceptionGate_EventScript_ChooseFacilityToLearnAbout
	end

BattleFrontier_ReceptionGate_EventScript_BattlePalace::
	msgbox BattleFrontier_ReceptionGate_Text_BattlePalaceInfo, MSGBOX_DEFAULT
	goto BattleFrontier_ReceptionGate_EventScript_ChooseFacilityToLearnAbout
	end

BattleFrontier_ReceptionGate_EventScript_BattleArena::
	msgbox BattleFrontier_ReceptionGate_Text_BattleArenaInfo, MSGBOX_DEFAULT
	goto BattleFrontier_ReceptionGate_EventScript_ChooseFacilityToLearnAbout
	end

BattleFrontier_ReceptionGate_EventScript_BattleFactory::
	msgbox BattleFrontier_ReceptionGate_Text_BattleFactoryInfo, MSGBOX_DEFAULT
	goto BattleFrontier_ReceptionGate_EventScript_ChooseFacilityToLearnAbout
	end

BattleFrontier_ReceptionGate_EventScript_BattlePike::
	msgbox BattleFrontier_ReceptionGate_Text_BattlePikeInfo, MSGBOX_DEFAULT
	goto BattleFrontier_ReceptionGate_EventScript_ChooseFacilityToLearnAbout
	end

BattleFrontier_ReceptionGate_EventScript_BattlePyramid::
	msgbox BattleFrontier_ReceptionGate_Text_BattlePyramidInfo, MSGBOX_DEFAULT
	goto BattleFrontier_ReceptionGate_EventScript_ChooseFacilityToLearnAbout
	end

BattleFrontier_ReceptionGate_EventScript_RankingHall::
	msgbox BattleFrontier_ReceptionGate_Text_RankingHallInfo, MSGBOX_DEFAULT
	goto BattleFrontier_ReceptionGate_EventScript_ChooseFacilityToLearnAbout
	end

BattleFrontier_ReceptionGate_EventScript_ExchangeCorner::
	msgbox BattleFrontier_ReceptionGate_Text_ExchangeCornerInfo, MSGBOX_DEFAULT
	goto BattleFrontier_ReceptionGate_EventScript_ChooseFacilityToLearnAbout
	end

BattleFrontier_ReceptionGate_EventScript_ExitFacilityGuide::
	msgbox BattleFrontier_ReceptionGate_Text_EnjoyBattleFrontier, MSGBOX_DEFAULT
	release
	end

BattleFrontier_ReceptionGate_EventScript_RulesGuide::
	lock
	faceplayer
	msgbox BattleFrontier_ReceptionGate_Text_YourGuideToRules, MSGBOX_DEFAULT
	goto BattleFrontier_ReceptionGate_EventScript_ChooseRuleToLearnAbout
	end

BattleFrontier_ReceptionGate_EventScript_ChooseRuleToLearnAbout::
	message BattleFrontier_ReceptionGate_Text_LearnAboutWhat
	waitmessage
	multichoice 15, 0, MULTI_FRONTIER_RULES, FALSE
	switch VAR_RESULT
	case 0, BattleFrontier_ReceptionGate_EventScript_LevelMode
	case 1, BattleFrontier_ReceptionGate_EventScript_Level50
	case 2, BattleFrontier_ReceptionGate_EventScript_OpenLevel
	case 3, BattleFrontier_ReceptionGate_EventScript_MonEntry
	case 4, BattleFrontier_ReceptionGate_EventScript_HoldItems
	case 5, BattleFrontier_ReceptionGate_EventScript_ExitRulesGuide
	case MULTI_B_PRESSED, BattleFrontier_ReceptionGate_EventScript_ExitRulesGuide
	end

BattleFrontier_ReceptionGate_EventScript_LevelMode::
	msgbox BattleFrontier_ReceptionGate_Text_LevelModeInfo, MSGBOX_DEFAULT
	goto BattleFrontier_ReceptionGate_EventScript_ChooseRuleToLearnAbout
	end

BattleFrontier_ReceptionGate_EventScript_Level50::
	msgbox BattleFrontier_ReceptionGate_Text_Level50Info, MSGBOX_DEFAULT
	goto BattleFrontier_ReceptionGate_EventScript_ChooseRuleToLearnAbout
	end

BattleFrontier_ReceptionGate_EventScript_OpenLevel::
	msgbox BattleFrontier_ReceptionGate_Text_OpenLevelInfo, MSGBOX_DEFAULT
	goto BattleFrontier_ReceptionGate_EventScript_ChooseRuleToLearnAbout
	end

BattleFrontier_ReceptionGate_EventScript_MonEntry::
	msgbox BattleFrontier_ReceptionGate_Text_MonEntryInfo, MSGBOX_DEFAULT
	goto BattleFrontier_ReceptionGate_EventScript_ChooseRuleToLearnAbout
	end

BattleFrontier_ReceptionGate_EventScript_HoldItems::
	msgbox BattleFrontier_ReceptionGate_Text_HoldItemsInfo, MSGBOX_DEFAULT
	goto BattleFrontier_ReceptionGate_EventScript_ChooseRuleToLearnAbout
	end

BattleFrontier_ReceptionGate_EventScript_ExitRulesGuide::
	msgbox BattleFrontier_ReceptionGate_Text_EnjoyBattleFrontier, MSGBOX_DEFAULT
	release
	end

BattleFrontier_ReceptionGate_EventScript_FrontierPassGuide::
	lock
	faceplayer
	msgbox BattleFrontier_ReceptionGate_Text_YourGuideToFrontierPass, MSGBOX_DEFAULT
	goto BattleFrontier_ReceptionGate_EventScript_ChooseFrontierPassInfoToLearnAbout
	end

BattleFrontier_ReceptionGate_EventScript_ChooseFrontierPassInfoToLearnAbout::
	message BattleFrontier_ReceptionGate_Text_LearnAboutWhich1
	waitmessage
	multichoice 16, 4, MULTI_FRONTIER_PASS_INFO, FALSE
	switch VAR_RESULT
	case 0, BattleFrontier_ReceptionGate_EventScript_Symbols
	case 1, BattleFrontier_ReceptionGate_EventScript_RecordBattle
	case 2, BattleFrontier_ReceptionGate_EventScript_BattlePoints
	case 3, BattleFrontier_ReceptionGate_EventScript_ExitFrontierPassGuide
	case MULTI_B_PRESSED, BattleFrontier_ReceptionGate_EventScript_ExitFrontierPassGuide
	end

BattleFrontier_ReceptionGate_EventScript_Symbols::
	msgbox BattleFrontier_ReceptionGate_Text_SymbolsInfo, MSGBOX_DEFAULT
	goto BattleFrontier_ReceptionGate_EventScript_ChooseFrontierPassInfoToLearnAbout
	end

BattleFrontier_ReceptionGate_EventScript_RecordBattle::
	msgbox BattleFrontier_ReceptionGate_Text_RecordedBattleInfo, MSGBOX_DEFAULT
	goto BattleFrontier_ReceptionGate_EventScript_ChooseFrontierPassInfoToLearnAbout
	end

BattleFrontier_ReceptionGate_EventScript_BattlePoints::
	msgbox BattleFrontier_ReceptionGate_Text_BattlePointsInfo, MSGBOX_DEFAULT
	goto BattleFrontier_ReceptionGate_EventScript_ChooseFrontierPassInfoToLearnAbout
	end

BattleFrontier_ReceptionGate_EventScript_ExitFrontierPassGuide::
	msgbox BattleFrontier_ReceptionGate_Text_EnjoyBattleFrontier, MSGBOX_DEFAULT
	release
	end

BattleFrontier_ReceptionGate_Text_FirstTimeHereThisWay:
	.string "É sua primeira vez aqui? Venha por aqui,\n"
	.string "por favor!$"

BattleFrontier_ReceptionGate_Text_WelcomeToBattleFrontier:
	.string "A linha de frente das batalhas POKéMON!\n"
	.string "Boas-vindas à FRENTE DE BATALHA!$"

BattleFrontier_ReceptionGate_Text_IssueFrontierPass:
	.string "A quem vem pela primeira vez,\n"
	.string "entregamos o PASSE DA FRENTE.\p"
	.string "Ele serve em todas as instalações da\n"
	.string "FRENTE DE BATALHA.\p"
	.string "Aqui está!$"

BattleFrontier_ReceptionGate_Text_ObtainedFrontierPass:
	.string "{PLAYER} obteve o PASSE DA FRENTE.$"

BattleFrontier_ReceptionGate_Text_PlacedTrainerCardInFrontierPass:
	.string "{PLAYER} pôs o CARTÃO DE TREINADOR no\n"
	.string "PASSE DA FRENTE.$"

BattleFrontier_ReceptionGate_Text_EnjoyBattleFrontier:
	.string "Esperamos que aproveite tudo o que a\n"
	.string "FRENTE DE BATALHA oferece!$"

BattleFrontier_ReceptionGate_Text_IfItIsntPlayerYouCame:
	.string "???: Ora, se não é {PLAYER}! Você veio!$"

BattleFrontier_ReceptionGate_Text_OhMrScottGoodDay:
	.string "GUIA: Oh! SR. SCOTT! Bom dia, senhor!$"

BattleFrontier_ReceptionGate_Text_ScottGreatToSeeYouHere:
	.string "SCOTT: Que bom ver você aqui, de\n"
	.string "verdade!\p"
	.string "Espero que explore tudo com calma.\p"
	.string "Claro, espero também que viva a pura\n"
	.string "essência das batalhas.\p"
	.string "Meus aposentos também ficam aqui,\n"
	.string "então apareça quando tiver tempo.$"

BattleFrontier_ReceptionGate_Text_YourGuideToFacilities:
	.string "Sou seu guia das várias instalações da\n"
	.string "FRENTE DE BATALHA.$"

BattleFrontier_ReceptionGate_Text_LearnAboutWhich2:
	.string "Sobre qual gostaria de saber?$"

BattleFrontier_ReceptionGate_Text_BattleTowerInfo:
	.string "É a torre gigantesca considerada o\n"
	.string "símbolo da FRENTE DE BATALHA.\p"
	.string "Na torre, há quatro tipos de SALAS DE\n"
	.string "BATALHA: SIMPLES, EM DUPLA, MULTI e\l"
	.string "MULTI CONECTADA.$"

BattleFrontier_ReceptionGate_Text_BattleDomeInfo:
	.string "O DOMO DE BATALHA é o prédio grande em\n"
	.string "forma de um ovo enorme.\p"
	.string "Nele acontecem os Torneios de Batalha.\p"
	.string "Os torneios têm duas modalidades:\n"
	.string "BATALHAS SIMPLES e EM DUPLA.$"

BattleFrontier_ReceptionGate_Text_BattlePalaceInfo:
	.string "O PALÁCIO DE BATALHA é o prédio\n"
	.string "vermelho à direita da FRENTE DE\l"
	.string "BATALHA.\p"
	.string "Há dois tipos de SALÕES DE BATALHA:\n"
	.string "para BATALHAS SIMPLES e EM DUPLA.$"

BattleFrontier_ReceptionGate_Text_BattleArenaInfo:
	.string "A ARENA DE BATALHA é o prédio que\n"
	.string "parece um dojô, no centro-direita da\l"
	.string "FRENTE DE BATALHA.\p"
	.string "Nela acontece o Torneio de Nocautes.$"

BattleFrontier_ReceptionGate_Text_BattleFactoryInfo:
	.string "A FÁBRICA DE BATALHA é o prédio grande\n"
	.string "mais perto de nós.\p"
	.string "Nela acontece o Torneio de Trocas.\p"
	.string "Ele tem duas modalidades: BATALHAS\n"
	.string "SIMPLES e EM DUPLA.$"

BattleFrontier_ReceptionGate_Text_BattlePikeInfo:
	.string "A LANÇA DE BATALHA é o prédio em forma\n"
	.string "de POKéMON, no centro-esquerda da\l"
	.string "FRENTE DE BATALHA.\p"
	.string "Nela acontece a Batalha das Escolhas.$"

BattleFrontier_ReceptionGate_Text_BattlePyramidInfo:
	.string "A PIRÂMIDE DE BATALHA é a pirâmide\n"
	.string "enorme.\p"
	.string "Nela acontece a Expedição de Batalha.$"

BattleFrontier_ReceptionGate_Text_RankingHallInfo:
	.string "O HALL DE CLASSIFICAÇÃO fica perto da\n"
	.string "TORRE DE BATALHA.\p"
	.string "Lá você vê os recordes mais\n"
	.string "fantásticos deixados pelos\l"
	.string "TREINADORES que encararam os muitos\l"
	.string "desafios da FRENTE DE BATALHA.$"

BattleFrontier_ReceptionGate_Text_ExchangeCornerInfo:
	.string "O CANTO DE TROCA DE PONTOS fica perto\n"
	.string "da TORRE DE BATALHA.\p"
	.string "Lá, os Pontos de Batalha que você\n"
	.string "ganhou podem ser trocados por prêmios\l"
	.string "fabulosos.$"

BattleFrontier_ReceptionGate_Text_YourGuideToRules:
	.string "Sou seu guia das regras básicas, comuns\n"
	.string "a todos os desafios das instalações da\l"
	.string "FRENTE DE BATALHA.$"

BattleFrontier_ReceptionGate_Text_LearnAboutWhat:
	.string "Sobre o que gostaria de saber?$"

BattleFrontier_ReceptionGate_Text_LevelModeInfo:
	.string "Todos os desafios da FRENTE DE BATALHA\n"
	.string "têm duas modalidades: Nível 50 e Nível\l"
	.string "Livre.$"

BattleFrontier_ReceptionGate_Text_Level50Info:
	.string "A modalidade Nível 50 é para POKéMON\n"
	.string "até o Nível 50.\p"
	.string "Mas lembre-se: nenhum TREINADOR terá\n"
	.string "POKéMON abaixo do Nível 50.\p"
	.string "Esta é a modalidade de entrada nas\n"
	.string "batalhas da FRENTE DE BATALHA.\p"
	.string "Para começar, sugerimos que a desafie.$"

BattleFrontier_ReceptionGate_Text_OpenLevelInfo:
	.string "A modalidade Nível Livre não limita o\n"
	.string "nível dos POKéMON.\p"
	.string "O nível dos oponentes se ajusta ao\n"
	.string "nível dos seus POKéMON.\p"
	.string "Porém, nenhum TREINADOR terá POKéMON\n"
	.string "abaixo do Nível 60.$"

BattleFrontier_ReceptionGate_Text_MonEntryInfo:
	.string "Quase toda espécie de POKéMON pode\n"
	.string "participar dos desafios.\p"
	.string "Mas OVOS e certas espécies de POKéMON\n"
	.string "não são permitidos.\p"
	.string "O número de POKéMON exigido depende da\n"
	.string "instalação.\p"
	.string "Em todas elas, porém, não se pode levar\n"
	.string "dois ou mais POKéMON da mesma espécie.$"

BattleFrontier_ReceptionGate_Text_HoldItemsInfo:
	.string "Ao entrar num desafio da FRENTE DE\n"
	.string "BATALHA, os POKéMON não podem segurar\l"
	.string "itens iguais.\p"
	.string "Confira se todos os POKéMON do desafio\n"
	.string "seguram itens diferentes.$"

BattleFrontier_ReceptionGate_Text_YourGuideToFrontierPass:
	.string "Sou seu guia do PASSE DA FRENTE.$"

BattleFrontier_ReceptionGate_Text_LearnAboutWhich1:
	.string "Sobre qual gostaria de saber?$"

BattleFrontier_ReceptionGate_Text_SymbolsInfo:
	.string "Há sete instalações na FRENTE DE\n"
	.string "BATALHA.\p"
	.string "Quem tem seu talento reconhecido pode\n"
	.string "receber o símbolo de cada uma.\p"
	.string "Para ganhar um símbolo, pode ser\n"
	.string "preciso vencer vários TREINADORES\l"
	.string "seguidos, ou vencer eventos muitas\l"
	.string "vezes.\p"
	.string "Com certeza, não é fácil ganhar\n"
	.string "símbolos. Desejo-lhe a melhor das\l"
	.string "sortes!$"

BattleFrontier_ReceptionGate_Text_RecordedBattleInfo:
	.string "É possível gravar uma batalha no seu\n"
	.string "PASSE DA FRENTE.\p"
	.string "Pode ser uma batalha com um ou mais\n"
	.string "amigos.\p"
	.string "Ou uma batalha da FRENTE DE BATALHA,\n"
	.string "exceto as da LANÇA e da PIRÂMIDE DE\l"
	.string "BATALHA.\p"
	.string "Você escolhe se quer gravar no fim da\n"
	.string "batalha.$"

BattleFrontier_ReceptionGate_Text_BattlePointsInfo:
	.string "Os Pontos de Batalha são prêmios para\n"
	.string "quem batalha muito bem na FRENTE DE\l"
	.string "BATALHA.\p"
	.string "Você pode trocá-los por prêmios no\n"
	.string "CANTO DE TROCA DE PONTOS.$"

