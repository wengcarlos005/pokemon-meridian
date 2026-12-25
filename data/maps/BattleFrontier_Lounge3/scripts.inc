BattleFrontier_Lounge3_MapScripts::
	.byte 0

	.set BET_AMOUNT_5,  5
	.set BET_AMOUNT_10, 10
	.set BET_AMOUNT_15, 15

BattleFrontier_Lounge3_EventScript_Gambler::
	lock
	faceplayer
	goto_if_set FLAG_MET_BATTLE_FRONTIER_GAMBLER, BattleFrontier_Lounge3_EventScript_AlreadyMetGambler
	call BattleFrontier_Lounge3_EventScript_CountSilverSymbols
	goto_if_le VAR_0x8004, 2, BattleFrontier_Lounge3_EventScript_NotEnoughSilverSymbols
	setflag FLAG_MET_BATTLE_FRONTIER_GAMBLER
	msgbox BattleFrontier_Lounge3_Text_YouLookToughExplainGambling, MSGBOX_DEFAULT
	goto BattleFrontier_Lounge3_EventScript_AskToEnterChallenge
	end

BattleFrontier_Lounge3_EventScript_AskToEnterChallenge::
	special ShowFrontierGamblerLookingMessage
	waitmessage
	waitbuttonpress
	msgbox BattleFrontier_Lounge3_Text_HowAboutEnteringEventForMe, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, BattleFrontier_Lounge3_EventScript_DeclineChallenge
	msgbox BattleFrontier_Lounge3_Text_SpotMeSomeBattlePoints, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, BattleFrontier_Lounge3_EventScript_DeclineChallenge
	message BattleFrontier_Lounge3_Text_HowMuchCanYouSpot
	waitmessage
	special ShowBattlePointsWindow
	goto BattleFrontier_Lounge3_EventScript_ChooseBetAmount
	end

BattleFrontier_Lounge3_EventScript_ChooseBetAmount::
	multichoice 20, 4, MULTI_FRONTIER_GAMBLER_BET, FALSE
	copyvar VAR_FRONTIER_GAMBLER_AMOUNT_BET, VAR_RESULT
	switch VAR_RESULT
	case FRONTIER_GAMBLER_BET_5, BattleFrontier_Lounge3_EventScript_Bet5
	case FRONTIER_GAMBLER_BET_10, BattleFrontier_Lounge3_EventScript_Bet10
	case FRONTIER_GAMBLER_BET_15, BattleFrontier_Lounge3_EventScript_Bet15
	case FRONTIER_GAMBLER_BET_CANCEL, BattleFrontier_Lounge3_EventScript_CancelBet
	case MULTI_B_PRESSED, BattleFrontier_Lounge3_EventScript_CancelBet
	end

BattleFrontier_Lounge3_EventScript_Bet5::
	setvar VAR_0x8008, BET_AMOUNT_5
	goto BattleFrontier_Lounge3_EventScript_TryPlaceBet
	end

BattleFrontier_Lounge3_EventScript_Bet10::
	setvar VAR_0x8008, BET_AMOUNT_10
	goto BattleFrontier_Lounge3_EventScript_TryPlaceBet
	end

BattleFrontier_Lounge3_EventScript_Bet15::
	setvar VAR_0x8008, BET_AMOUNT_15
	goto BattleFrontier_Lounge3_EventScript_TryPlaceBet
	end

BattleFrontier_Lounge3_EventScript_TryPlaceBet::
	specialvar VAR_TEMP_1, GetFrontierBattlePoints
	goto_if_ge VAR_TEMP_1, VAR_0x8008, BattleFrontier_Lounge3_EventScript_PlaceBet
	msgbox BattleFrontier_Lounge3_Text_YouDontHaveEnoughPoints, MSGBOX_DEFAULT
	message BattleFrontier_Lounge3_Text_HowMuchCanYouSpot
	waitmessage
	goto BattleFrontier_Lounge3_EventScript_ChooseBetAmount
	end

BattleFrontier_Lounge3_EventScript_PlaceBet::
	copyvar VAR_0x8004, VAR_0x8008
	special TakeFrontierBattlePoints
	setvar VAR_FRONTIER_GAMBLER_STATE, FRONTIER_GAMBLER_PLACED_BET
	special UpdateBattlePointsWindow
	playse SE_SHOP
	msgbox BattleFrontier_Lounge3_Text_ThanksOffYouGo, MSGBOX_DEFAULT
	goto BattleFrontier_Lounge3_EventScript_FinishBet
	end

BattleFrontier_Lounge3_EventScript_FinishBet::
	special ShowFrontierGamblerGoMessage
	waitmessage
	waitbuttonpress
	special CloseBattlePointsWindow
	release
	end

BattleFrontier_Lounge3_EventScript_CountSilverSymbols::
	setvar VAR_0x8004, 0
	call_if_set FLAG_SYS_TOWER_SILVER, BattleFrontier_Lounge3_EventScript_AddSilverSymbolCount
	call_if_set FLAG_SYS_DOME_SILVER, BattleFrontier_Lounge3_EventScript_AddSilverSymbolCount
	call_if_set FLAG_SYS_PALACE_SILVER, BattleFrontier_Lounge3_EventScript_AddSilverSymbolCount
	call_if_set FLAG_SYS_ARENA_SILVER, BattleFrontier_Lounge3_EventScript_AddSilverSymbolCount
	call_if_set FLAG_SYS_FACTORY_SILVER, BattleFrontier_Lounge3_EventScript_AddSilverSymbolCount
	call_if_set FLAG_SYS_PIKE_SILVER, BattleFrontier_Lounge3_EventScript_AddSilverSymbolCount
	call_if_set FLAG_SYS_PYRAMID_SILVER, BattleFrontier_Lounge3_EventScript_AddSilverSymbolCount
	return

BattleFrontier_Lounge3_EventScript_AddSilverSymbolCount::
	addvar VAR_0x8004, 1
	return

BattleFrontier_Lounge3_EventScript_NotEnoughSilverSymbols::
	msgbox BattleFrontier_Lounge3_Text_CantYouSeeWereBusyHere, MSGBOX_DEFAULT
	goto BattleFrontier_Lounge3_EventScript_FaceOriginalDirection
	end

BattleFrontier_Lounge3_EventScript_AlreadyMetGambler::
	msgbox BattleFrontier_Lounge3_Text_Oh, MSGBOX_DEFAULT
	goto_if_ge VAR_FRONTIER_GAMBLER_STATE, FRONTIER_GAMBLER_PLACED_BET, BattleFrontier_Lounge3_EventScript_CheckBetResults
	goto BattleFrontier_Lounge3_EventScript_AskToEnterChallenge
	end

BattleFrontier_Lounge3_EventScript_CheckBetResults::
	goto_if_eq VAR_FRONTIER_GAMBLER_STATE, FRONTIER_GAMBLER_PLACED_BET, BattleFrontier_Lounge3_EventScript_ChallengeNotAttempted
	goto_if_eq VAR_FRONTIER_GAMBLER_STATE, FRONTIER_GAMBLER_WON, BattleFrontier_Lounge3_EventScript_WonChallenge
	goto BattleFrontier_Lounge3_EventScript_LostChallenge
	end

BattleFrontier_Lounge3_EventScript_WonChallenge::
	msgbox BattleFrontier_Lounge3_Text_HelloChampHeresYourPoints, MSGBOX_DEFAULT
	call_if_eq VAR_FRONTIER_GAMBLER_AMOUNT_BET, FRONTIER_GAMBLER_BET_5, BattleFrontier_Lounge3_EventScript_RewardBet5
	call_if_eq VAR_FRONTIER_GAMBLER_AMOUNT_BET, FRONTIER_GAMBLER_BET_10, BattleFrontier_Lounge3_EventScript_RewardBet10
	call_if_eq VAR_FRONTIER_GAMBLER_AMOUNT_BET, FRONTIER_GAMBLER_BET_15, BattleFrontier_Lounge3_EventScript_RewardBet15
	msgbox BattleFrontier_Lounge3_Text_ObtainedBattlePoints, MSGBOX_GETPOINTS
	special GiveFrontierBattlePoints
	msgbox BattleFrontier_Lounge3_Text_ThinkOfMeForAnotherChallenge, MSGBOX_DEFAULT
	setvar VAR_FRONTIER_GAMBLER_STATE, FRONTIER_GAMBLER_WAITING
	release
	end

BattleFrontier_Lounge3_EventScript_LostChallenge::
	msgbox BattleFrontier_Lounge3_Text_NiceTryCantReturnPoints, MSGBOX_DEFAULT
	setvar VAR_FRONTIER_GAMBLER_STATE, FRONTIER_GAMBLER_WAITING
	release
	end

BattleFrontier_Lounge3_EventScript_RewardBet5::
	buffernumberstring STR_VAR_1, (BET_AMOUNT_5 * 2)
	setvar VAR_0x8004, (BET_AMOUNT_5 * 2)
	return

BattleFrontier_Lounge3_EventScript_RewardBet10::
	buffernumberstring STR_VAR_1, (BET_AMOUNT_10 * 2)
	setvar VAR_0x8004, (BET_AMOUNT_10 * 2)
	return

BattleFrontier_Lounge3_EventScript_RewardBet15::
	buffernumberstring STR_VAR_1, (BET_AMOUNT_15 * 2)
	setvar VAR_0x8004, (BET_AMOUNT_15 * 2)
	return

BattleFrontier_Lounge3_EventScript_ChallengeNotAttempted::
	special ShowFrontierGamblerGoMessage
	waitmessage
	waitbuttonpress
	release
	end

BattleFrontier_Lounge3_EventScript_DeclineChallenge::
	msgbox BattleFrontier_Lounge3_Text_NotInterested, MSGBOX_DEFAULT
	release
	end

BattleFrontier_Lounge3_EventScript_CancelBet::
	special CloseBattlePointsWindow
	goto BattleFrontier_Lounge3_EventScript_DeclineChallenge
	end

BattleFrontier_Lounge3_EventScript_Man::
	msgbox BattleFrontier_Lounge3_Text_ShouldBeTakingChallenges, MSGBOX_NPC
	end

BattleFrontier_Lounge3_EventScript_Woman::
	lock
	faceplayer
	msgbox BattleFrontier_Lounge3_Text_BackedWrongTrainer, MSGBOX_DEFAULT
	goto BattleFrontier_Lounge3_EventScript_FaceOriginalDirection
	end

BattleFrontier_Lounge3_EventScript_PokefanF::
	lock
	faceplayer
	msgbox BattleFrontier_Lounge3_Text_KnowWinnerWhenISeeOne, MSGBOX_DEFAULT
	goto BattleFrontier_Lounge3_EventScript_FaceOriginalDirection
	end

BattleFrontier_Lounge3_EventScript_FatMan::
	lock
	faceplayer
	msgbox BattleFrontier_Lounge3_Text_TrainerGoodButRattled, MSGBOX_DEFAULT
	goto BattleFrontier_Lounge3_EventScript_FaceOriginalDirection
	end

BattleFrontier_Lounge3_EventScript_FaceOriginalDirection::
	closemessage
	applymovement VAR_LAST_TALKED, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

BattleFrontier_Lounge3_Text_CantYouSeeWereBusyHere::
	.string "…O que você quer?\p"
	.string "Não vê que estamos meio ocupados? Seu\n"
	.string "assunto não pode esperar?$"

BattleFrontier_Lounge3_Text_YouLookToughExplainGambling::
	.string "…Hã? Você tem cara de TREINADOR forte.\p"
	.string "Heheh… Escute, tenho uma proposta.\p"
	.string "Temos um grupinho aqui, e fazemos um\n"
	.string "joguinho com o que acontece na FRENTE\l"
	.string "DE BATALHA.\p"
	.string "As regras são bem simples.\p"
	.string "Primeiro, escolhemos uma instalação da\n"
	.string "FRENTE DE BATALHA.\p"
	.string "Depois, cada um escolhe um TREINADOR\n"
	.string "que vai fazer aquele desafio e aposta\l"
	.string "seus Pontos de Batalha.\p"
	.string "Quem apostou no TREINADOR com o melhor\n"
	.string "resultado leva todos os Pontos de\l"
	.string "Batalha.\p"
	.string "Simples, né? Então, enfim…$"

BattleFrontier_Lounge3_Text_ChallengeBattleTowerSingle::
	.string "O que procuro é um TREINADOR que vá\n"
	.string "desafiar as SALAS DE BATALHA SIMPLES\l"
	.string "da TORRE DE BATALHA.\p"
	.string "Mas, até agora, não vi ninguém com jeito\n"
	.string "de vencedor.$"

BattleFrontier_Lounge3_Text_ChallengeBattleTowerDouble::
	.string "O que procuro é um TREINADOR que vá\n"
	.string "desafiar as SALAS DE BATALHA EM DUPLA\l"
	.string "da TORRE DE BATALHA.\p"
	.string "Mas, até agora, não vi ninguém com jeito\n"
	.string "de vencedor.$"

BattleFrontier_Lounge3_Text_ChallengeBattleTowerMulti::
	.string "O que procuro é um TREINADOR que vá\n"
	.string "desafiar as SALAS DE BATALHA MULTI da\l"
	.string "TORRE DE BATALHA.\p"
	.string "Mas, até agora, não vi ninguém com jeito\n"
	.string "de vencedor.$"

BattleFrontier_Lounge3_Text_ChallengeBattleDomeSingle::
	.string "O que procuro é um TREINADOR que vá\n"
	.string "entrar no Torneio de BATALHAS SIMPLES\l"
	.string "do DOMO DE BATALHA.\p"
	.string "Mas, até agora, não vi ninguém com jeito\n"
	.string "de vencedor.$"

BattleFrontier_Lounge3_Text_ChallengeBattleDomeDouble::
	.string "O que procuro é um TREINADOR que vá\n"
	.string "entrar no Torneio de BATALHAS EM DUPLA\l"
	.string "do DOMO DE BATALHA.\p"
	.string "Mas, até agora, não vi ninguém com jeito\n"
	.string "de vencedor.$"

BattleFrontier_Lounge3_Text_ChallengeBattleFactorySingle::
	.string "O que procuro é um TREINADOR que vá\n"
	.string "entrar no Torneio de Trocas Simples da\l"
	.string "FÁBRICA DE BATALHA.\p"
	.string "Mas, até agora, não vi ninguém com jeito\n"
	.string "de vencedor.$"

BattleFrontier_Lounge3_Text_ChallengeBattleFactoryDouble::
	.string "O que procuro é um TREINADOR que vá\n"
	.string "entrar no Torneio de Trocas em Dupla da\l"
	.string "FÁBRICA DE BATALHA.\p"
	.string "Mas, até agora, não vi ninguém com jeito\n"
	.string "de vencedor.$"

BattleFrontier_Lounge3_Text_ChallengeBattlePalaceSingle::
	.string "O que procuro é um TREINADOR que vá\n"
	.string "desafiar os SALÕES DE BATALHA SIMPLES\l"
	.string "do PALÁCIO DE BATALHA.\p"
	.string "Mas, até agora, não vi ninguém com jeito\n"
	.string "de vencedor.$"

BattleFrontier_Lounge3_Text_ChallengeBattlePalaceDouble::
	.string "O que procuro é um TREINADOR que vá\n"
	.string "desafiar os SALÕES DE BATALHA EM DUPLA\l"
	.string "do PALÁCIO DE BATALHA.\p"
	.string "Mas, até agora, não vi ninguém com jeito\n"
	.string "de vencedor.$"

BattleFrontier_Lounge3_Text_ChallengeBattleArena::
	.string "O que procuro é um TREINADOR que vá\n"
	.string "entrar no Torneio de Nocautes da ARENA\l"
	.string "DE BATALHA.\p"
	.string "Mas, até agora, não vi ninguém com jeito\n"
	.string "de vencedor.$"

BattleFrontier_Lounge3_Text_ChallengeBattlePike::
	.string "O que procuro é um TREINADOR que vá\n"
	.string "entrar na Batalha das Escolhas da\l"
	.string "LANÇA DE BATALHA.\p"
	.string "Mas, até agora, não vi ninguém com jeito\n"
	.string "de vencedor.$"

BattleFrontier_Lounge3_Text_ChallengeBattlePyramid::
	.string "O que procuro é um TREINADOR que vá\n"
	.string "entrar na Expedição de Batalha da\l"
	.string "PIRÂMIDE DE BATALHA.\p"
	.string "Mas, até agora, não vi ninguém com jeito\n"
	.string "de vencedor.$"

BattleFrontier_Lounge3_Text_HowAboutEnteringEventForMe::
	.string "Garanto que você também sai ganhando.\n"
	.string "Então, que tal? Que tal entrar nesse\l"
	.string "evento por mim?$"

BattleFrontier_Lounge3_Text_SpotMeSomeBattlePoints::
	.string "Isso, perfeito. Então, hã… Que tal me\n"
	.string "adiantar uns Pontos de Batalha?\p"
	.string "Confie em mim, depois mostro minha\n"
	.string "gratidão.$"

BattleFrontier_Lounge3_Text_HowMuchCanYouSpot::
	.string "Ótimo, ótimo! Então, quanto pode me\n"
	.string "adiantar?$"

BattleFrontier_Lounge3_Text_YouDontHaveEnoughPoints::
	.string "Oh, não, não, não! Você não tem Pontos\n"
	.string "de Batalha suficientes!\p"
	.string "Eu gostaria que não fizesse gracinha e\n"
	.string "perdesse o tempo de todo mundo!$"

BattleFrontier_Lounge3_Text_ThanksOffYouGo::
	.string "Heheh! Muito obrigado! Então, pode ir!$"

BattleFrontier_Lounge3_Text_GetToBattleTowerSingle::
	.string "Vá já para as SALAS DE BATALHA SIMPLES\n"
	.string "da TORRE DE BATALHA!\p"
	.string "É vencer ou vencer! Não desperdice a\n"
	.string "chance! Nosso futuro depende de você!$"

BattleFrontier_Lounge3_Text_GetToBattleTowerDouble::
	.string "Vá já para as SALAS DE BATALHA EM DUPLA\n"
	.string "da TORRE DE BATALHA!\p"
	.string "É vencer ou vencer! Não desperdice a\n"
	.string "chance! Nosso futuro depende de você!$"

BattleFrontier_Lounge3_Text_GetToBattleTowerMulti::
	.string "Vá já para as SALAS DE BATALHA MULTI da\n"
	.string "TORRE DE BATALHA!\p"
	.string "É vencer ou vencer! Não desperdice a\n"
	.string "chance! Nosso futuro depende de você!$"

BattleFrontier_Lounge3_Text_GetToBattleDomeSingle::
	.string "Vá já para o Torneio de BATALHAS\n"
	.string "SIMPLES do DOMO DE BATALHA!\p"
	.string "É vencer ou vencer! Não desperdice a\n"
	.string "chance! Nosso futuro depende de você!$"

BattleFrontier_Lounge3_Text_GetToBattleDomeDouble::
	.string "Vá já para o Torneio de BATALHAS EM\n"
	.string "DUPLA do DOMO DE BATALHA!\p"
	.string "É vencer ou vencer! Não desperdice a\n"
	.string "chance! Nosso futuro depende de você!$"

BattleFrontier_Lounge3_Text_GetToBattleFactorySingle::
	.string "Vá já para o Torneio de Trocas Simples\n"
	.string "da FÁBRICA DE BATALHA!\p"
	.string "É vencer ou vencer! Não desperdice a\n"
	.string "chance! Nosso futuro depende de você!$"

BattleFrontier_Lounge3_Text_GetToBattleFactoryDouble::
	.string "Vá já para o Torneio de Trocas em Dupla\n"
	.string "da FÁBRICA DE BATALHA!\p"
	.string "É vencer ou vencer! Não desperdice a\n"
	.string "chance! Nosso futuro depende de você!$"

BattleFrontier_Lounge3_Text_GetToBattlePalaceSingle::
	.string "Vá já para os SALÕES DE BATALHA\n"
	.string "SIMPLES do PALÁCIO DE BATALHA!\p"
	.string "É vencer ou vencer! Não desperdice a\n"
	.string "chance! Nosso futuro depende de você!$"

BattleFrontier_Lounge3_Text_GetToBattlePalaceDouble::
	.string "Vá já para os SALÕES DE BATALHA EM\n"
	.string "DUPLA do PALÁCIO DE BATALHA!\p"
	.string "É vencer ou vencer! Não desperdice a\n"
	.string "chance! Nosso futuro depende de você!$"

BattleFrontier_Lounge3_Text_GetToBattleArena::
	.string "Vá já para o Torneio de Nocautes da\n"
	.string "ARENA DE BATALHA!\p"
	.string "É vencer ou vencer! Não desperdice a\n"
	.string "chance! Nosso futuro depende de você!$"

BattleFrontier_Lounge3_Text_GetToBattlePike::
	.string "Vá já para a Batalha das Escolhas da\n"
	.string "LANÇA DE BATALHA!\p"
	.string "É vencer ou vencer! Não desperdice a\n"
	.string "chance! Nosso futuro depende de você!$"

BattleFrontier_Lounge3_Text_GetToBattlePyramid::
	.string "Vá já para a Expedição de Batalha da\n"
	.string "PIRÂMIDE DE BATALHA!\p"
	.string "É vencer ou vencer! Não desperdice a\n"
	.string "chance! Nosso futuro depende de você!$"

BattleFrontier_Lounge3_Text_NiceTryCantReturnPoints::
	.string "Oh, é você… Bela tentativa…\p"
	.string "Odeio dizer isso, mas não posso\n"
	.string "devolver seus Pontos de Batalha…\p"
	.string "Que isso sirva de motivação para nos\n"
	.string "esforçarmos mais da próxima vez!$"

BattleFrontier_Lounge3_Text_HelloChampHeresYourPoints::
	.string "Oh, sim! Olá, meu grande talento!\p"
	.string "Eu sabia que você podia! Sabia que ia\n"
	.string "conseguir! Nós dois ganhamos bonito!\p"
	.string "Vou devolver seus Pontos de Batalha e,\n"
	.string "claro, um extra da minha parte!$"

BattleFrontier_Lounge3_Text_ObtainedBattlePoints::
	.string "{PLAYER} obteve {STR_VAR_1} Pontos de\n"
	.string "Batalha.$"

BattleFrontier_Lounge3_Text_ThinkOfMeForAnotherChallenge::
	.string "Se topar outro desafio, lembre-se de\n"
	.string "mim!$"

BattleFrontier_Lounge3_Text_NotInterested::
	.string "Não tem interesse?! Não devia ter tanto\n"
	.string "medo de arriscar!$"

BattleFrontier_Lounge3_Text_Oh::
	.string "Oh…$"

BattleFrontier_Lounge3_Text_BackedWrongTrainer::
	.string "Apostei no TREINADOR errado de novo!\p"
	.string "Talvez eu devesse batalhar\n"
	.string "normalmente, como todo mundo…$"

BattleFrontier_Lounge3_Text_TrainerGoodButRattled::
	.string "Aquele TREINADOR…\p"
	.string "Ele é bom, mas se abala fácil demais para\n"
	.string "sobreviver ao DOMO DE BATALHA…$"

BattleFrontier_Lounge3_Text_KnowWinnerWhenISeeOne::
	.string "Hihi! Eu reconheço quem vence quando\n"
	.string "vejo!$"

BattleFrontier_Lounge3_Text_ShouldBeTakingChallenges::
	.string "Esses TREINADORES… O que estão\n"
	.string "fazendo? Deviam estar encarando\l"
	.string "desafios.$"
