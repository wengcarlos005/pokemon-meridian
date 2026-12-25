BattleFrontier_BattlePyramidFloor_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, BattleFrontier_BattlePyramidFloor_OnResume
	map_script MAP_SCRIPT_ON_FRAME_TABLE, BattleFrontier_BattlePyramidFloor_OnFrame
	map_script MAP_SCRIPT_ON_TRANSITION, BattleFrontier_BattlePyramidFloor_OnTransition
	.byte 0

BattleFrontier_BattlePyramidFloor_OnFrame:
	map_script_2 VAR_TEMP_D, 1, BattleFrontier_BattlePyramidFloor_EventScript_UpdateLight
	map_script_2 VAR_TEMP_PLAYING_PYRAMID_MUSIC, 0, BattleFrontier_BattlePyramidFloor_EventScript_PlayPyramidMusic
	map_script_2 VAR_TEMP_F, 1, BattleFrontier_BattlePyramidFloor_EventScript_ShowMapName
	.2byte 0

BattleFrontier_BattlePyramidFloor_EventScript_UpdateLight::
	lockall
	@ pyramid_updatelight, cant use macro because it straddles the loop
	setvar VAR_0x8004, BATTLE_PYRAMID_FUNC_UPDATE_LIGHT
	setvar VAR_0x8005, 4
	setvar VAR_0x8006, PYRAMID_LIGHT_INCR_RADIUS
	setvar VAR_0x8007, SE_SAVE
	setvar VAR_RESULT, 0
BattleFrontier_BattlePyramidFloor_EventScript_UpdateLightLoop::
	special CallBattlePyramidFunction
	delay 2
	goto_if_ne VAR_RESULT, 2, BattleFrontier_BattlePyramidFloor_EventScript_UpdateLightLoop
	setvar VAR_TEMP_D, 0
	releaseall
	end

BattleFrontier_BattlePyramidFloor_EventScript_ShowMapName::
	special ShowMapNamePopup
	setvar VAR_TEMP_F, 0
	end

BattleFrontier_BattlePyramidFloor_EventScript_PlayPyramidMusic::
	playbgm MUS_B_PYRAMID, FALSE
	setvar VAR_TEMP_PLAYING_PYRAMID_MUSIC, 1
	end

BattleFrontier_BattlePyramidFloor_OnResume:
	pyramid_setfloorpal
	frontier_getstatus
	switch VAR_TEMP_CHALLENGE_STATUS
	case 0, BattleFrontier_BattlePyramidFloor_EventScript_ReadyChallenge
	case CHALLENGE_STATUS_SAVING, BattleFrontier_BattlePyramid_EventScript_WarpToLobby
	case CHALLENGE_STATUS_PAUSED, BattleFrontier_BattlePyramidFloor_EventScript_ReadyChallenge
	frontier_get FRONTIER_DATA_BATTLE_OUTCOME
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, BattleFrontier_BattlePyramidFloor_EventScript_ResetParty
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, BattleFrontier_BattlePyramidFloor_EventScript_ResetParty
	goto_if_eq VAR_RESULT, 0, BattleFrontier_BattlePyramidFloor_EventScript_ResetParty
	goto_if_eq VAR_RESULT, B_OUTCOME_LOST, BattleFrontier_BattlePyramid_EventScript_WarpToLobbyLost
	goto_if_eq VAR_RESULT, B_OUTCOME_DREW, BattleFrontier_BattlePyramid_EventScript_WarpToLobbyLost
	goto_if_eq VAR_RESULT, B_OUTCOME_FORFEITED, BattleFrontier_BattlePyramid_EventScript_WarpToLobbyLost
	frontier_isbattletype BATTLE_TYPE_TRAINER  @ VAR_RESULT seems to be ignored here
	setvar VAR_TEMP_D, 1
BattleFrontier_BattlePyramidFloor_EventScript_ResetParty::
	pyramid_resetparty
	end

BattleFrontier_BattlePyramid_EventScript_WarpToLobbyLost::
	frontier_set FRONTIER_DATA_CHALLENGE_STATUS, CHALLENGE_STATUS_LOST
	pyramid_set PYRAMID_DATA_TRAINER_FLAGS, 255
BattleFrontier_BattlePyramid_EventScript_WarpToLobby::
	pyramid_updatelight 0, PYRAMID_LIGHT_SET_RADIUS
	pyramid_clearhelditems
	special HealPlayerParty
	warpsilent MAP_BATTLE_FRONTIER_BATTLE_PYRAMID_LOBBY, 7, 13
	waitstate
	end

BattleFrontier_BattlePyramidFloor_EventScript_ReadyChallenge::
	pyramid_save CHALLENGE_STATUS_SAVING
	special SavePlayerParty
	frontier_set FRONTIER_DATA_CHALLENGE_STATUS, 0
	pyramid_settrainers
	frontier_setpartyorder FRONTIER_PARTY_SIZE
	setvar VAR_TEMP_F, 1
	end

BattleFrontier_BattlePyramidFloor_OnTransition:
	call BattleFrontier_BattlePyramidFloor_EventScript_SetLightRadius
	setvar VAR_TEMP_F, 1
	end

BattleFrontier_BattlePyramidFloor_EventScript_SetLightRadius::
	pyramid_updatelight 32, PYRAMID_LIGHT_SET_RADIUS
	return

BattlePyramid_WarpToNextFloor::
	call BattleFrontier_EventScript_IncrementWinStreak
	frontier_get FRONTIER_DATA_BATTLE_NUM  @ Floor number
	addvar VAR_RESULT, 1
	frontier_set FRONTIER_DATA_BATTLE_NUM, VAR_RESULT
	goto_if_eq VAR_RESULT, 7, BattlePyramid_WarpToTop
	pyramid_seedfloor
	frontier_set FRONTIER_DATA_CHALLENGE_STATUS, 0
	setvar VAR_RESULT, 0
	warp MAP_BATTLE_FRONTIER_BATTLE_PYRAMID_FLOOR, 1, 1
	waitstate
	end

BattlePyramid_WarpToTop::
	warp MAP_BATTLE_FRONTIER_BATTLE_PYRAMID_TOP, 17, 17
	waitstate
	end

BattlePyramid_TrainerBattle::
	facilitytrainerbattle FACILITY_BATTLE_PYRAMID
	pyramid_showhint
	waitmessage
	waitbuttonpress
	closemessage
	releaseall
	end

BattlePyramid_FindItemBall::
	pyramid_setitem
	callstd STD_FIND_ITEM
	goto_if_eq VAR_0x8007, 0, BattlePyramid_FindItemBallEnd
	pyramid_hideitem
BattlePyramid_FindItemBallEnd::
	end

BattlePyramid_Retire::
	goto BattleFrontier_BattlePyramid_EventScript_WarpToLobbyLost

@ Also used by Trainer Hill
BattleFacility_TrainerBattle_PlaceholderText:
	.string "Esta é uma mensagem de exemplo.$"

gText_BattlePyramidConfirmRest::
	.string "Sua aventura na PIRÂMIDE DE BATALHA\n"
	.string "será salva para você poder parar por\l"
	.string "agora. Tudo bem?$"

gText_BattlePyramidConfirmRetire::
	.string "Quer mesmo desistir da aventura na\n"
	.string "PIRÂMIDE?$"

BattlePyramid_Text_ExitHintUp1::
	.string "A saída deste andar fica naquela\n"
	.string "direção: {UP_ARROW}$"

BattlePyramid_Text_ExitHintLeft1::
	.string "A saída deste andar fica naquela\n"
	.string "direção: {LEFT_ARROW}$"

BattlePyramid_Text_ExitHintRight1::
	.string "A saída deste andar fica naquela\n"
	.string "direção: {RIGHT_ARROW}$"

BattlePyramid_Text_ExitHintDown1::
	.string "A saída deste andar fica naquela\n"
	.string "direção: {DOWN_ARROW}$"

BattlePyramid_Text_ExitHintUp2::
	.string "A saída deste andar fica na direção {UP_ARROW}.$"

BattlePyramid_Text_ExitHintLeft2::
	.string "A saída deste andar fica na direção {LEFT_ARROW}.$"

BattlePyramid_Text_ExitHintRight2::
	.string "A saída deste andar fica na direção {RIGHT_ARROW}.$"

BattlePyramid_Text_ExitHintDown2::
	.string "A saída deste andar fica na direção {DOWN_ARROW}.$"

BattlePyramid_Text_ExitHintUp3::
	.string "A saída é por ali, {UP_ARROW}.$"

BattlePyramid_Text_ExitHintLeft3::
	.string "A saída é por ali, {LEFT_ARROW}.$"

BattlePyramid_Text_ExitHintRight3::
	.string "A saída é por ali, {RIGHT_ARROW}.$"

BattlePyramid_Text_ExitHintDown3::
	.string "A saída é por ali, {DOWN_ARROW}.$"

BattlePyramid_Text_ExitHintUp4::
	.string "Neste andar, a saída fica em algum lugar\n"
	.string "na direção {UP_ARROW}.$"

BattlePyramid_Text_ExitHintLeft4::
	.string "Neste andar, a saída fica em algum lugar\n"
	.string "na direção {LEFT_ARROW}.$"

BattlePyramid_Text_ExitHintRight4::
	.string "Neste andar, a saída fica em algum lugar\n"
	.string "na direção {RIGHT_ARROW}.$"

BattlePyramid_Text_ExitHintDown4::
	.string "Neste andar, a saída fica em algum lugar\n"
	.string "na direção {DOWN_ARROW}.$"

BattlePyramid_Text_ExitHintUp5::
	.string "A saída? É por ali, {UP_ARROW}.$"

BattlePyramid_Text_ExitHintLeft5::
	.string "A saída? É por ali, {LEFT_ARROW}.$"

BattlePyramid_Text_ExitHintRight5::
	.string "A saída? É por ali, {RIGHT_ARROW}.$"

BattlePyramid_Text_ExitHintDown5::
	.string "A saída? É por ali, {DOWN_ARROW}.$"

BattlePyramid_Text_ExitHintUp6::
	.string "Acontece que a saída fica na direção {UP_ARROW}.$"

BattlePyramid_Text_ExitHintLeft6::
	.string "Acontece que a saída fica na direção {LEFT_ARROW}.$"

BattlePyramid_Text_ExitHintRight6::
	.string "Acontece que a saída fica na direção {RIGHT_ARROW}.$"

BattlePyramid_Text_ExitHintDown6::
	.string "Acontece que a saída fica na direção {DOWN_ARROW}.$"

BattlePyramid_Text_EightItemsRemaining1::
	.string "Está procurando itens?\p"
	.string "Ainda há oito itens para achar.$"

BattlePyramid_Text_SevenItemsRemaining1::
	.string "Está procurando itens?\p"
	.string "Ainda há sete itens para achar.$"

BattlePyramid_Text_SixItemsRemaining1::
	.string "Está procurando itens?\p"
	.string "Ainda há seis itens para achar.$"

BattlePyramid_Text_FiveItemsRemaining1::
	.string "Está procurando itens?\p"
	.string "Ainda há cinco itens para achar.$"

BattlePyramid_Text_FourItemsRemaining1::
	.string "Está procurando itens?\p"
	.string "Ainda há quatro itens para achar.$"

BattlePyramid_Text_ThreeItemsRemaining1::
	.string "Está procurando itens?\p"
	.string "Ainda há três itens para achar.$"

BattlePyramid_Text_TwoItemsRemaining1::
	.string "Está procurando itens?\p"
	.string "Ainda há dois itens para achar.$"

BattlePyramid_Text_OneItemRemaining1::
	.string "Está procurando itens?\p"
	.string "Ainda há um item para achar.$"

BattlePyramid_Text_ZeroItemsRemaining1::
	.string "Está procurando itens?\p"
	.string "Não há mais nada para achar!$"

BattlePyramid_Text_EightItemsRemaining2::
	.string "Como você venceu, vou contar um\n"
	.string "segredinho!\p"
	.string "Ainda há oito itens por aqui.$"

BattlePyramid_Text_SevenItemsRemaining2::
	.string "Como você venceu, vou contar um\n"
	.string "segredinho!\p"
	.string "Ainda há sete itens por aqui.$"

BattlePyramid_Text_SixItemsRemaining2::
	.string "Como você venceu, vou contar um\n"
	.string "segredinho!\p"
	.string "Ainda há seis itens por aqui.$"

BattlePyramid_Text_FiveItemsRemaining2::
	.string "Como você venceu, vou contar um\n"
	.string "segredinho!\p"
	.string "Ainda há cinco itens por aqui.$"

BattlePyramid_Text_FourItemsRemaining2::
	.string "Como você venceu, vou contar um\n"
	.string "segredinho!\p"
	.string "Ainda há quatro itens por aqui.$"

BattlePyramid_Text_ThreeItemsRemaining2::
	.string "Como você venceu, vou contar um\n"
	.string "segredinho!\p"
	.string "Ainda há três itens por aqui.$"

BattlePyramid_Text_TwoItemsRemaining2::
	.string "Como você venceu, vou contar um\n"
	.string "segredinho!\p"
	.string "Ainda há dois itens por aqui.$"

BattlePyramid_Text_OneItemRemaining2::
	.string "Como você venceu, vou contar um\n"
	.string "segredinho!\p"
	.string "Só há um item por aqui.$"

BattlePyramid_Text_ZeroItemsRemaining2::
	.string "Como você venceu, vou contar um\n"
	.string "segredinho!\p"
	.string "Não sobrou nenhum item por aqui.$"

BattlePyramid_Text_EightItemsRemaining3::
	.string "Como anda seu estoque de itens?\p"
	.string "Pelas minhas contas, ainda há oito\n"
	.string "itens esperando neste andar.$"

BattlePyramid_Text_SevenItemsRemaining3::
	.string "Como anda seu estoque de itens?\p"
	.string "Pelas minhas contas, ainda há sete\n"
	.string "itens esperando neste andar.$"

BattlePyramid_Text_SixItemsRemaining3::
	.string "Como anda seu estoque de itens?\p"
	.string "Pelas minhas contas, ainda há seis\n"
	.string "itens esperando neste andar.$"

BattlePyramid_Text_FiveItemsRemaining3::
	.string "Como anda seu estoque de itens?\p"
	.string "Pelas minhas contas, ainda há cinco\n"
	.string "itens esperando neste andar.$"

BattlePyramid_Text_FourItemsRemaining3::
	.string "Como anda seu estoque de itens?\p"
	.string "Pelas minhas contas, ainda há quatro\n"
	.string "itens esperando neste andar.$"

BattlePyramid_Text_ThreeItemsRemaining3::
	.string "Como anda seu estoque de itens?\p"
	.string "Pelas minhas contas, ainda há três\n"
	.string "itens esperando neste andar.$"

BattlePyramid_Text_TwoItemsRemaining3::
	.string "Como anda seu estoque de itens?\p"
	.string "Pelas minhas contas, ainda há dois\n"
	.string "itens esperando neste andar.$"

BattlePyramid_Text_OneItemRemaining3::
	.string "Como anda seu estoque de itens?\p"
	.string "Pelas minhas contas, só há mais um item\n"
	.string "esperando neste andar.$"

BattlePyramid_Text_ZeroItemsRemaining3::
	.string "Como anda seu estoque de itens?\p"
	.string "Pelas minhas contas, não há mais itens\n"
	.string "neste andar. Cuide-se bem!$"

BattlePyramid_Text_EightItemsRemaining4::
	.string "Você tem força, então merece uma dica!\p"
	.string "Parece que há mais oito itens no chão.$"

BattlePyramid_Text_SevenItemsRemaining4::
	.string "Você tem força, então merece uma dica!\p"
	.string "Parece que há mais sete itens no chão.$"

BattlePyramid_Text_SixItemsRemaining4::
	.string "Você tem força, então merece uma dica!\p"
	.string "Parece que há mais seis itens no chão.$"

BattlePyramid_Text_FiveItemsRemaining4::
	.string "Você tem força, então merece uma dica!\p"
	.string "Parece que há mais cinco itens no chão.$"

BattlePyramid_Text_FourItemsRemaining4::
	.string "Você tem força, então merece uma dica!\p"
	.string "Parece que há mais quatro itens no\n"
	.string "chão.$"

BattlePyramid_Text_ThreeItemsRemaining4::
	.string "Você tem força, então merece uma dica!\p"
	.string "Parece que há mais três itens no chão.$"

BattlePyramid_Text_TwoItemsRemaining4::
	.string "Você tem força, então merece uma dica!\p"
	.string "Parece que há mais dois itens no chão.$"

BattlePyramid_Text_OneItemRemaining4::
	.string "Você tem força, então merece uma dica!\p"
	.string "Parece que só há mais um item no chão.$"

BattlePyramid_Text_ZeroItemsRemaining4::
	.string "Você tem força, então merece uma dica!\p"
	.string "Parece que não há mais itens no chão.$"

BattlePyramid_Text_EightItemsRemaining5::
	.string "Neste andar da PIRÂMIDE, ouvi dizer que\n"
	.string "há oito itens…$"

BattlePyramid_Text_SevenItemsRemaining5::
	.string "Neste andar da PIRÂMIDE, ouvi dizer que\n"
	.string "há sete itens…$"

BattlePyramid_Text_SixItemsRemaining5::
	.string "Neste andar da PIRÂMIDE, ouvi dizer que\n"
	.string "há seis itens…$"

BattlePyramid_Text_FiveItemsRemaining5::
	.string "Neste andar da PIRÂMIDE, ouvi dizer que\n"
	.string "há cinco itens…$"

BattlePyramid_Text_FourItemsRemaining5::
	.string "Neste andar da PIRÂMIDE, ouvi dizer que\n"
	.string "há quatro itens…$"

BattlePyramid_Text_ThreeItemsRemaining5::
	.string "Neste andar da PIRÂMIDE, ouvi dizer que\n"
	.string "há três itens…$"

BattlePyramid_Text_TwoItemsRemaining5::
	.string "Neste andar da PIRÂMIDE, ouvi dizer que\n"
	.string "há dois itens…$"

BattlePyramid_Text_OneItemRemaining5::
	.string "Neste andar da PIRÂMIDE, ouvi dizer que\n"
	.string "há um item…$"

BattlePyramid_Text_ZeroItemsRemaining5::
	.string "Neste andar da PIRÂMIDE, ouvi dizer que\n"
	.string "não há itens…$"

BattlePyramid_Text_EightItemsRemaining6::
	.string "Já pegou algum item?\p"
	.string "Acho que há mais oito itens neste\n"
	.string "andar.$"

BattlePyramid_Text_SevenItemsRemaining6::
	.string "Já pegou algum item?\p"
	.string "Acho que há mais sete itens neste\n"
	.string "andar.$"

BattlePyramid_Text_SixItemsRemaining6::
	.string "Já pegou algum item?\p"
	.string "Acho que há mais seis itens neste\n"
	.string "andar.$"

BattlePyramid_Text_FiveItemsRemaining6::
	.string "Já pegou algum item?\p"
	.string "Acho que há mais cinco itens neste\n"
	.string "andar.$"

BattlePyramid_Text_FourItemsRemaining6::
	.string "Já pegou algum item?\p"
	.string "Acho que há mais quatro itens neste\n"
	.string "andar.$"

BattlePyramid_Text_ThreeItemsRemaining6::
	.string "Já pegou algum item?\p"
	.string "Acho que há mais três itens neste\n"
	.string "andar.$"

BattlePyramid_Text_TwoItemsRemaining6::
	.string "Já pegou algum item?\p"
	.string "Acho que há mais dois itens neste\n"
	.string "andar.$"

BattlePyramid_Text_OneItemRemaining6::
	.string "Já pegou algum item?\p"
	.string "Acho que há mais um item neste andar.$"

BattlePyramid_Text_ZeroItemsRemaining6::
	.string "Já pegou algum item?\p"
	.string "Acho que não há mais itens neste andar.$"

BattlePyramid_Text_SevenTrainersRemaining1::
	.string "Você foi incrível mesmo!\p"
	.string "Mas, fora eu, ainda há sete TREINADORES\n"
	.string "fortes!$"

BattlePyramid_Text_SixTrainersRemaining1::
	.string "Você foi incrível mesmo!\p"
	.string "Mas, fora eu, ainda há seis TREINADORES\n"
	.string "fortes!$"

BattlePyramid_Text_FiveTrainersRemaining1::
	.string "Você foi incrível mesmo!\p"
	.string "Mas, fora eu, ainda há cinco\n"
	.string "TREINADORES fortes!$"

BattlePyramid_Text_FourTrainersRemaining1::
	.string "Você foi incrível mesmo!\p"
	.string "Mas, fora eu, ainda há quatro\n"
	.string "TREINADORES fortes!$"

BattlePyramid_Text_ThreeTrainersRemaining1::
	.string "Você foi incrível mesmo!\p"
	.string "Mas, fora eu, ainda há três TREINADORES\n"
	.string "fortes!$"

BattlePyramid_Text_TwoTrainersRemaining1::
	.string "Você foi incrível mesmo!\p"
	.string "Mas, fora eu, ainda há dois TREINADORES\n"
	.string "fortes!$"

BattlePyramid_Text_OneTrainersRemaining1::
	.string "Você foi incrível mesmo!\p"
	.string "Mas, fora eu, ainda há alguém forte por\n"
	.string "aqui!$"

BattlePyramid_Text_ZeroTrainersRemaining1::
	.string "Você foi incrível mesmo!\p"
	.string "Não sobrou ninguém que possa vencer\n"
	.string "você!$"

BattlePyramid_Text_SevenTrainersRemaining2::
	.string "Que raiva!\p"
	.string "Mas ainda há sete TREINADORES! Alguém\n"
	.string "vai lhe dar uma lição!$"

BattlePyramid_Text_SixTrainersRemaining2::
	.string "Que raiva!\p"
	.string "Mas ainda há seis TREINADORES! Alguém\n"
	.string "vai lhe dar uma lição!$"

BattlePyramid_Text_FiveTrainersRemaining2::
	.string "Que raiva!\p"
	.string "Mas ainda há cinco TREINADORES! Alguém\n"
	.string "vai lhe dar uma lição!$"

BattlePyramid_Text_FourTrainersRemaining2::
	.string "Que raiva!\p"
	.string "Mas ainda há quatro TREINADORES!\n"
	.string "Alguém vai lhe dar uma lição!$"

BattlePyramid_Text_ThreeTrainersRemaining2::
	.string "Que raiva!\p"
	.string "Mas ainda há três TREINADORES! Alguém\n"
	.string "vai lhe dar uma lição!$"

BattlePyramid_Text_TwoTrainersRemaining2::
	.string "Que raiva!\p"
	.string "Mas ainda há dois TREINADORES! Alguém\n"
	.string "vai lhe dar uma lição!$"

BattlePyramid_Text_OneTrainersRemaining2::
	.string "Que raiva!\p"
	.string "Mas ainda falta alguém! Com certeza vai\n"
	.string "lhe dar uma lição!$"

BattlePyramid_Text_ZeroTrainersRemaining2::
	.string "Que raiva!\p"
	.string "Mas não há mais TREINADORES que possam\n"
	.string "enfrentar você!$"

BattlePyramid_Text_SevenTrainersRemaining3::
	.string "Impressionante!\p"
	.string "Mas há mais sete TREINADORES neste\n"
	.string "andar. Consegue vencer todos?$"

BattlePyramid_Text_SixTrainersRemaining3::
	.string "Impressionante!\p"
	.string "Mas há mais seis TREINADORES neste\n"
	.string "andar. Consegue vencer todos?$"

BattlePyramid_Text_FiveTrainersRemaining3::
	.string "Impressionante!\p"
	.string "Mas há mais cinco TREINADORES neste\n"
	.string "andar. Consegue vencer todos?$"

BattlePyramid_Text_FourTrainersRemaining3::
	.string "Impressionante!\p"
	.string "Mas há mais quatro TREINADORES neste\n"
	.string "andar. Consegue vencer todos?$"

BattlePyramid_Text_ThreeTrainersRemaining3::
	.string "Impressionante!\p"
	.string "Mas há mais três TREINADORES neste\n"
	.string "andar. Consegue vencer todos?$"

BattlePyramid_Text_TwoTrainersRemaining3::
	.string "Impressionante!\p"
	.string "Mas há mais dois TREINADORES neste\n"
	.string "andar. Consegue vencer os dois?$"

BattlePyramid_Text_OneTrainersRemaining3::
	.string "Impressionante!\p"
	.string "Mas ainda falta alguém neste andar.\n"
	.string "Consegue vencer?$"

BattlePyramid_Text_ZeroTrainersRemaining3::
	.string "Impressionante!\p"
	.string "Você passou por todos os TREINADORES\n"
	.string "deste andar.$"

BattlePyramid_Text_SevenTrainersRemaining4::
	.string "Talvez você consiga varrer os sete\n"
	.string "TREINADORES que restam neste andar.$"

BattlePyramid_Text_SixTrainersRemaining4::
	.string "Talvez você consiga varrer os seis\n"
	.string "TREINADORES que restam neste andar.$"

BattlePyramid_Text_FiveTrainersRemaining4::
	.string "Talvez você consiga varrer os cinco\n"
	.string "TREINADORES que restam neste andar.$"

BattlePyramid_Text_FourTrainersRemaining4::
	.string "Talvez você consiga varrer os quatro\n"
	.string "TREINADORES que restam neste andar.$"

BattlePyramid_Text_ThreeTrainersRemaining4::
	.string "Talvez você consiga varrer os três\n"
	.string "TREINADORES que restam neste andar.$"

BattlePyramid_Text_TwoTrainersRemaining4::
	.string "Talvez você consiga varrer os dois\n"
	.string "TREINADORES que restam neste andar.$"

BattlePyramid_Text_OneTrainersRemaining4::
	.string "Talvez você consiga vencer também quem\n"
	.string "ainda falta neste andar.$"

BattlePyramid_Text_ZeroTrainersRemaining4::
	.string "Não resta mais ninguém que possa\n"
	.string "derrotar você agora…$"

BattlePyramid_Text_SevenTrainersRemaining5::
	.string "Talvez você tenha o necessário para\n"
	.string "vencer os sete TREINADORES mestres\l"
	.string "que restam.$"

BattlePyramid_Text_SixTrainersRemaining5::
	.string "Talvez você tenha o necessário para\n"
	.string "vencer os seis TREINADORES mestres\l"
	.string "que restam.$"

BattlePyramid_Text_FiveTrainersRemaining5::
	.string "Talvez você tenha o necessário para\n"
	.string "vencer os cinco TREINADORES mestres\l"
	.string "que restam.$"

BattlePyramid_Text_FourTrainersRemaining5::
	.string "Talvez você tenha o necessário para\n"
	.string "vencer os quatro TREINADORES mestres\l"
	.string "que restam.$"

BattlePyramid_Text_ThreeTrainersRemaining5::
	.string "Talvez você tenha o necessário para\n"
	.string "vencer os três TREINADORES mestres\l"
	.string "que restam.$"

BattlePyramid_Text_TwoTrainersRemaining5::
	.string "Talvez você tenha o necessário para\n"
	.string "vencer os dois TREINADORES mestres\l"
	.string "que restam.$"

BattlePyramid_Text_OneTrainersRemaining5::
	.string "Talvez você tenha o necessário para\n"
	.string "vencer o último TREINADOR mestre que\l"
	.string "resta.$"

BattlePyramid_Text_ZeroTrainersRemaining5::
	.string "Sua técnica é impecável.\p"
	.string "Não há mais TREINADORES aqui com\n"
	.string "chance de vencer você.$"

BattlePyramid_Text_SevenTrainersRemaining6::
	.string "Consegue continuar vencendo os sete\n"
	.string "TREINADORES que restam?$"

BattlePyramid_Text_SixTrainersRemaining6::
	.string "Consegue continuar vencendo os seis\n"
	.string "TREINADORES que restam?$"

BattlePyramid_Text_FiveTrainersRemaining6::
	.string "Consegue continuar vencendo os cinco\n"
	.string "TREINADORES que restam?$"

BattlePyramid_Text_FourTrainersRemaining6::
	.string "Consegue continuar vencendo os quatro\n"
	.string "TREINADORES que restam?$"

BattlePyramid_Text_ThreeTrainersRemaining6::
	.string "Consegue continuar vencendo os três\n"
	.string "TREINADORES que restam?$"

BattlePyramid_Text_TwoTrainersRemaining6::
	.string "Consegue continuar vencendo os dois\n"
	.string "TREINADORES que restam?$"

BattlePyramid_Text_OneTrainersRemaining6::
	.string "Consegue continuar vencendo contra o\n"
	.string "último que resta?$"

BattlePyramid_Text_ZeroTrainersRemaining6::
	.string "Não sobrou nenhum TREINADOR que possa\n"
	.string "encarar você agora…$"
