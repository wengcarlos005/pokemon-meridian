BattleFrontier_BattleTowerMultiPartnerRoom_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, BattleFrontier_BattleTowerMultiPartnerRoom_OnResume
	map_script MAP_SCRIPT_ON_TRANSITION, BattleFrontier_BattleTowerMultiPartnerRoom_OnTransition
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, BattleFrontier_BattleTowerMultiPartnerRoom_OnWarp
	map_script MAP_SCRIPT_ON_FRAME_TABLE, BattleFrontier_BattleTowerMultiPartnerRoom_OnFrame
	.byte 0

BattleFrontier_BattleTowerMultiPartnerRoom_OnResume:
	pyramid_resetparty
	end

BattleFrontier_BattleTowerMultiPartnerRoom_OnTransition:
	goto_if_set FLAG_CHOSEN_MULTI_BATTLE_NPC_PARTNER, BattleFrontier_BattleTowerMultiPartnerRoom_EventScript_ChosePartner
	clearflag FLAG_HIDE_BATTLE_TOWER_MULTI_BATTLE_PARTNER_1
	clearflag FLAG_HIDE_BATTLE_TOWER_MULTI_BATTLE_PARTNER_2
	clearflag FLAG_HIDE_BATTLE_TOWER_MULTI_BATTLE_PARTNER_3
	clearflag FLAG_HIDE_BATTLE_TOWER_MULTI_BATTLE_PARTNER_4
	clearflag FLAG_HIDE_BATTLE_TOWER_MULTI_BATTLE_PARTNER_5
	clearflag FLAG_HIDE_BATTLE_TOWER_MULTI_BATTLE_PARTNER_6
	setflag FLAG_HIDE_BATTLE_TOWER_MULTI_BATTLE_PARTNER_ALT_1
	setflag FLAG_HIDE_BATTLE_TOWER_MULTI_BATTLE_PARTNER_ALT_2
	tower_loadpartners
	end

BattleFrontier_BattleTowerMultiPartnerRoom_EventScript_ChosePartner::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_BOY_1
	setvar VAR_OBJ_GFX_ID_1, OBJ_EVENT_GFX_BOY_1
	setvar VAR_OBJ_GFX_ID_2, OBJ_EVENT_GFX_BOY_1
	setvar VAR_OBJ_GFX_ID_3, OBJ_EVENT_GFX_BOY_1
	setvar VAR_OBJ_GFX_ID_4, OBJ_EVENT_GFX_BOY_1
	setvar VAR_OBJ_GFX_ID_5, OBJ_EVENT_GFX_BOY_1
	setvar VAR_OBJ_GFX_ID_6, OBJ_EVENT_GFX_BOY_1
	setvar VAR_OBJ_GFX_ID_7, OBJ_EVENT_GFX_BOY_1
	setvar VAR_TEMP_1, 1
	setvar VAR_TEMP_3, 1
	setobjectxyperm LOCALID_TOWER_PARTNER_ROOM_ATTENDANT, 10, 2
	end

BattleFrontier_BattleTowerMultiPartnerRoom_OnWarp:
	map_script_2 VAR_TEMP_3, 1, BattleFrontier_BattleTowerMultiPartnerRoom_EventScript_TurnPlayerNorth
	.2byte 0

BattleFrontier_BattleTowerMultiPartnerRoom_EventScript_TurnPlayerNorth::
	turnobject LOCALID_PLAYER, DIR_NORTH
	end

BattleFrontier_BattleTowerMultiPartnerRoom_OnFrame:
	map_script_2 VAR_TEMP_1, 0, BattleFrontier_BattleTowerMultiPartnerRoom_EventScript_EnterRoom
	map_script_2 VAR_TEMP_3, 1, BattleFrontier_BattleTowerMultiPartnerRoom_EventScript_ExitRoom
	.2byte 0

BattleFrontier_BattleTowerMultiPartnerRoom_EventScript_ExitRoom::
	lockall
	setvar VAR_TEMP_3, 0
	goto BattleFrontier_BattleTowerMultiPartnerRoom_EventScript_EnterElevator
	end

BattleFrontier_BattleTowerMultiPartnerRoom_EventScript_EnterRoom::
	lockall
	applymovement LOCALID_PLAYER, BattleFrontier_BattleTowerMultiPartnerRoom_Movement_PlayerEnterRoom
	waitmovement 0
	applymovement LOCALID_TOWER_PARTNER_ROOM_ATTENDANT, BattleFrontier_BattleTowerMultiPartnerRoom_Movement_AttendantBlockExit
	waitmovement 0
	copyobjectxytoperm LOCALID_TOWER_PARTNER_ROOM_ATTENDANT
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox BattleFrontier_BattleTowerMultiPartnerRoom_Text_PleaseFindPartner, MSGBOX_DEFAULT
	special HealPlayerParty
	setvar VAR_TEMP_1, 1
	releaseall
	end

BattleFrontier_BattleTowerMultiPartnerRoom_Movement_PlayerEnterRoom:
	walk_down
	step_end

BattleFrontier_BattleTowerMultiPartnerRoom_Movement_AttendantBlockExit:
	walk_left
	walk_in_place_faster_down
	step_end

BattleFrontier_BattleTowerMultiPartnerRoom_EventScript_Attendant::
	lock
	faceplayer
	message BattleFrontier_BattleTowerMultiPartnerRoom_Text_QuitLookingForPartner
	waitmessage
	multichoicedefault 20, 8, MULTI_YESNO, 1, FALSE
	goto_if_eq VAR_RESULT, 0, BattleFrontier_BattleTowerMultiPartnerRoom_EventScript_QuitChallenge
	msgbox BattleFrontier_BattleTowerMultiPartnerRoom_Text_PleaseFindPartner2, MSGBOX_DEFAULT
	release
	end

BattleFrontier_BattleTowerMultiPartnerRoom_EventScript_QuitChallenge::
	frontier_set FRONTIER_DATA_RECORD_DISABLED, TRUE
	goto BattleFrontier_BattleTower_EventScript_WarpToLobbyLost
	end

BattleFrontier_BattleTowerMultiPartnerRoom_EventScript_EnterElevator::
	msgbox BattleFrontier_BattleTowerMultiPartnerRoom_Text_ThankYouForChoosingPartner, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_TOWER_PARTNER_ROOM_ATTENDANT, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	opendoor 10, 1
	waitdooranim
	call BattleFrontier_BattleTowerMultiPartnerRoom_EventScript_MoveToElevator
	closedoor 10, 1
	waitdooranim
	warp MAP_BATTLE_FRONTIER_BATTLE_TOWER_ELEVATOR, 1, 6
	waitstate
	releaseall
	end

BattleFrontier_BattleTowerMultiPartnerRoom_EventScript_MoveToElevator::
	applymovement LOCALID_TOWER_PARTNER_ROOM_ATTENDANT, BattleFrontier_BattleTowerMultiPartnerRoom_Movement_AttendantEnterElevator
	applymovement LOCALID_PLAYER, BattleFrontier_BattleTowerMultiPartnerRoom_Movement_PlayerEnterElevator
	waitmovement 0
	return

@ Unused
BattleFrontier_BattleTowerMultiPartnerRoom_EventScript_MoveToElevatorEast:
	applymovement LOCALID_TOWER_PARTNER_ROOM_ATTENDANT, BattleFrontier_BattleTowerMultiPartnerRoom_Movement_AttendantEnterElevator
	applymovement LOCALID_PLAYER, BattleFrontier_BattleTowerMultiPartnerRoom_Movement_PlayerEnterElevatorEast
	waitmovement 0
	return

@ Unused
BattleFrontier_BattleTowerMultiPartnerRoom_EventScript_MoveToElevatorWest:
	applymovement LOCALID_TOWER_PARTNER_ROOM_ATTENDANT, BattleFrontier_BattleTowerMultiPartnerRoom_Movement_AttendantEnterElevator
	applymovement LOCALID_PLAYER, BattleFrontier_BattleTowerMultiPartnerRoom_Movement_PlayerEnterElevatorWest
	waitmovement 0
	return

BattleFrontier_BattleTowerMultiPartnerRoom_Movement_PlayerEnterElevator:
	walk_up
	walk_up
	set_invisible
	step_end

@ Functionally unused
BattleFrontier_BattleTowerMultiPartnerRoom_Movement_PlayerEnterElevatorEast:
	walk_right
	walk_up
	set_invisible
	step_end

@ Functionally unused
BattleFrontier_BattleTowerMultiPartnerRoom_Movement_PlayerEnterElevatorWest:
	walk_left
	walk_up
	set_invisible
	step_end

BattleFrontier_BattleTowerMultiPartnerRoom_Movement_AttendantEnterElevator:
	walk_up
	set_invisible
	step_end

BattleFrontier_BattleTowerMultiPartnerRoom_EventScript_Partner1::
	lock
	faceplayer
	setvar VAR_TEMP_2, 0
	goto BattleFrontier_BattleTowerMultiPartnerRoom_EventScript_TalkToPotentialPartner
	end

BattleFrontier_BattleTowerMultiPartnerRoom_EventScript_TalkToPotentialPartner::
	goto_if_set FLAG_CHOSEN_MULTI_BATTLE_NPC_PARTNER, BattleFrontier_BattleTowerMultiPartnerRoom_EventScript_RejectPartner
	tower_dopartnermsg PARTNER_MSGID_INTRO
	waitmessage
	waitbuttonpress
	tower_dopartnermsg PARTNER_MSGID_MON1
	waitmessage
	waitbuttonpress
	tower_dopartnermsg PARTNER_MSGID_MON2_ASK
	waitmessage
	multichoicedefault 20, 8, MULTI_YESNO, 1, FALSE
	switch VAR_RESULT
	case 1, BattleFrontier_BattleTowerMultiPartnerRoom_EventScript_RejectPartner
	case MULTI_B_PRESSED, BattleFrontier_BattleTowerMultiPartnerRoom_EventScript_RejectPartner
	tower_dopartnermsg PARTNER_MSGID_ACCEPT
	waitmessage
	waitbuttonpress
	closemessage
	call_if_ne VAR_FACING, DIR_SOUTH, BattleFrontier_BattleTowerMultiPartnerRoom_EventScript_PartnerExit
	call_if_eq VAR_FACING, DIR_SOUTH, BattleFrontier_BattleTowerMultiPartnerRoom_EventScript_PartnerExitSouth
	removeobject VAR_LAST_TALKED
	setflag FLAG_CHOSEN_MULTI_BATTLE_NPC_PARTNER
	warpsilent MAP_BATTLE_FRONTIER_BATTLE_TOWER_MULTI_PARTNER_ROOM, 10, 3
	waitstate
	release
	end

BattleFrontier_BattleTowerMultiPartnerRoom_EventScript_RejectPartner::
	tower_dopartnermsg PARTNER_MSGID_REJECT
	waitmessage
	waitbuttonpress
	release
	end

BattleFrontier_BattleTowerMultiPartnerRoom_EventScript_PartnerExit::
	applymovement VAR_LAST_TALKED, BattleFrontier_BattleTowerMultiPartnerRoom_Movement_PartnerExit
	waitmovement 0
	return

BattleFrontier_BattleTowerMultiPartnerRoom_EventScript_PartnerExitSouth::
	applymovement VAR_LAST_TALKED, BattleFrontier_BattleTowerMultiPartnerRoom_Movement_PartnerExitSouth
	waitmovement 0
	return

BattleFrontier_BattleTowerMultiPartnerRoom_Movement_PartnerExit:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

BattleFrontier_BattleTowerMultiPartnerRoom_Movement_PartnerExitSouth:
	walk_fast_left
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

BattleFrontier_BattleTowerMultiPartnerRoom_EventScript_Partner2::
	lock
	faceplayer
	setvar VAR_TEMP_2, 1
	goto BattleFrontier_BattleTowerMultiPartnerRoom_EventScript_TalkToPotentialPartner
	end

BattleFrontier_BattleTowerMultiPartnerRoom_EventScript_Partner3::
	lock
	faceplayer
	setvar VAR_TEMP_2, 2
	goto BattleFrontier_BattleTowerMultiPartnerRoom_EventScript_TalkToPotentialPartner
	end

BattleFrontier_BattleTowerMultiPartnerRoom_EventScript_Partner4::
	lock
	faceplayer
	setvar VAR_TEMP_2, 3
	goto BattleFrontier_BattleTowerMultiPartnerRoom_EventScript_TalkToPotentialPartner
	end

BattleFrontier_BattleTowerMultiPartnerRoom_EventScript_Partner5::
	lock
	faceplayer
	setvar VAR_TEMP_2, 4
	goto BattleFrontier_BattleTowerMultiPartnerRoom_EventScript_TalkToPotentialPartner
	end

BattleFrontier_BattleTowerMultiPartnerRoom_EventScript_Partner6::
	lock
	faceplayer
	setvar VAR_TEMP_2, 5
	goto BattleFrontier_BattleTowerMultiPartnerRoom_EventScript_TalkToPotentialPartner
	end

BattleFrontier_BattleTowerMultiPartnerRoom_EventScript_Partner7::
	lock
	faceplayer
	setvar VAR_TEMP_2, 6
	goto BattleFrontier_BattleTowerMultiPartnerRoom_EventScript_TalkToPotentialPartner
	end

BattleFrontier_BattleTowerMultiPartnerRoom_EventScript_Partner8::
	lock
	faceplayer
	setvar VAR_TEMP_2, 7
	goto BattleFrontier_BattleTowerMultiPartnerRoom_EventScript_TalkToPotentialPartner
	end

BattleFrontier_BattleTowerMultiPartnerRoom_Text_PleaseFindPartner:
	.string "Por favor, encontre um parceiro entre\n"
	.string "os TREINADORES aqui reunidos.$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_QuitLookingForPartner:
	.string "{PLAYER}, você ainda não encontrou um\n"
	.string "parceiro para a dupla.\p"
	.string "Quer desistir da procura e voltar ao\n"
	.string "balcão da recepção?$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_PleaseFindPartner2:
	.string "Então, por favor, encontre um parceiro\n"
	.string "entre os TREINADORES aqui reunidos.$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_ThankYouForChoosingPartner::
	.string "Obrigada por escolher um parceiro.\p"
	.string "Agora vou levar vocês à SALA DE\n"
	.string "BATALHA MULTI.$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_UnusedApprentice1Intro::
	.string "Sou aprendiz n.o {STR_VAR_2} de\n"
	.string "{STR_VAR_1}! Pode me chamar de\l"
	.string "{STR_VAR_3}!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_UnusedApprentice1Mon1::
	.string "Seguindo o conselho de {STR_VAR_1},\n"
	.string "trouxe um {STR_VAR_3} com {STR_VAR_2} e$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_UnusedApprentice1Mon2Ask::
	.string "um {STR_VAR_2} com {STR_VAR_1}.\p"
	.string "Por favor, me deixe formar dupla com\n"
	.string "você.$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_UnusedApprentice1Accept::
	.string "Obrigado! Vou já fazer a inscrição.$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_UnusedApprentice1Reject::
	.string "Eu queria muito formar dupla com você,\n"
	.string "{PLAYER}…$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_UnusedApprentice2Intro::
	.string "Sou aprendiz n.o {STR_VAR_2} de\n"
	.string "{STR_VAR_1}. Meu nome é {STR_VAR_3}.$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_UnusedApprentice2Mon1::
	.string "{STR_VAR_1} me aconselhou, e escolhi um\n"
	.string "{STR_VAR_3} com {STR_VAR_2} e$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_UnusedApprentice2Mon2Ask::
	.string "um {STR_VAR_2} com {STR_VAR_1}.\p"
	.string "Por favor, vamos formar uma dupla!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_UnusedApprentice2Accept::
	.string "Muito obrigado! Termino a inscrição\n"
	.string "rapidinho!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_UnusedApprentice2Reject::
	.string "{PLAYER}, eu tinha esperança de fazer\n"
	.string "dupla com você…$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice1Intro::
	.string "Hã, meu nome é {STR_VAR_3}, e sou\n"
	.string "aprendiz n.o {STR_VAR_2} de {STR_VAR_1}.\p"
	.string "Snif…\p"
	.string "Desculpe! Esta tensão está me fazendo\n"
	.string "chorar…$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice1Mon1::
	.string "{STR_VAR_3} me aconselhou, então tenho\n"
	.string "um {STR_VAR_2} com {STR_VAR_1} e$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice1Mon2Ask::
	.string "um {STR_VAR_2} com {STR_VAR_1}.\p"
	.string "Snif… Por favor, por favor, faça dupla\n"
	.string "comigo!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice1Accept::
	.string "Oh, sério? Aceita? Demais! Incrível!\n"
	.string "Auuuuu!\p"
	.string "Oh… Desculpe… Estou chorando de\n"
	.string "alegria…\p"
	.string "Vou já me inscrever. Por favor, não vá\n"
	.string "embora!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice1Reject::
	.string "Oh, m-mas… Snif… Buáááááá!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice2Intro::
	.string "Oi, você aí! Sou {STR_VAR_3}! Sou\n"
	.string "aprendiz n.o {STR_VAR_2} de {STR_VAR_1}!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice2Mon1::
	.string "{STR_VAR_3} recomendou minha turma. Um\n"
	.string "{STR_VAR_2} com {STR_VAR_1} e$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice2Mon2Ask::
	.string "um {STR_VAR_2} com {STR_VAR_1}, é o que\n"
	.string "tenho! Legal, né?\p"
	.string "Então vamos! Vamos formar uma dupla!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice2Accept::
	.string "Oba! Que ótimo! Vou me inscrever, tá?$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice2Reject::
	.string "Ahh, por quê? Eu queria fazer dupla com\n"
	.string "você, {PLAYER}!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice3Intro::
	.string "Sou {STR_VAR_3}, aprendiz n.o\n"
	.string "{STR_VAR_2} do nome famoso que é\l"
	.string "{STR_VAR_1}!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice3Mon1::
	.string "Pedi conselhos a {STR_VAR_3}. Um\n"
	.string "{STR_VAR_2} que usa {STR_VAR_1}$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice3Mon2Ask::
	.string "e um {STR_VAR_2} com {STR_VAR_1}, essa é\n"
	.string "minha dupla.\p"
	.string "Por favor, quer formar dupla comigo?$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice3Accept::
	.string "Obrigado! Vou já fazer a inscrição!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice3Reject::
	.string "{PLAYER}, eu tinha esperança de formar\n"
	.string "dupla com você…$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice4Intro::
	.string "Hã… Fico muito feliz por você parar para\n"
	.string "falar comigo.\p"
	.string "Sou {STR_VAR_3}. Sou aprendiz n.o\n"
	.string "{STR_VAR_2} de {STR_VAR_1}…$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice4Mon1::
	.string "{STR_VAR_3} me deu conselhos. Agradeço\n"
	.string "demais por isso.\p"
	.string "Tenho uma equipe com um {STR_VAR_2} com\n"
	.string "{STR_VAR_1} e$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice4Mon2Ask::
	.string "um {STR_VAR_2} com {STR_VAR_1}. Sei que\n"
	.string "estou pedindo muito…\p"
	.string "Acho que você não vai querer, mas posso\n"
	.string "ser seu parceiro?$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice4Accept::
	.string "Sério? Não acredito! Não acredito que\n"
	.string "vai me deixar ir junto! Eu… Não vou\l"
	.string "decepcionar você!\p"
	.string "Hã… Se é isso mesmo, vou me inscrever\n"
	.string "neste instante!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice4Reject::
	.string "Oh… Eu já achava que não estava à\n"
	.string "altura…$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice5Intro::
	.string "Oi, sou {STR_VAR_3}. Sou aprendiz n.o\n"
	.string "{STR_VAR_2} de {STR_VAR_1}!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice5Mon1::
	.string "{STR_VAR_3} me disse que seria bom\n"
	.string "montar esta equipe: um {STR_VAR_2} que\l"
	.string "usa {STR_VAR_1}$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice5Mon2Ask::
	.string "e um {STR_VAR_2} que sabe usar\n"
	.string "{STR_VAR_1}.\p"
	.string "Nada mau, né? Quer que eu forme dupla\n"
	.string "com você?$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice5Accept::
	.string "Certo, que bom! Espero que não estrague\n"
	.string "tudo para mim! Vou fazer minha\l"
	.string "inscrição agora.$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice5Reject::
	.string "Hã? Por que me recusou? Você não sabe\n"
	.string "julgar as pessoas!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice6Intro::
	.string "Sou {STR_VAR_3}, TRIATLETA. Vivo na\n"
	.string "correria todo dia: corrida, treino e rap.\p"
	.string "Também sou aprendiz n.o {STR_VAR_2} de\n"
	.string "{STR_VAR_1}.$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice6Mon1::
	.string "Isto é o que {STR_VAR_3} recomendou. Um\n"
	.string "{STR_VAR_2} que usa {STR_VAR_1}$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice6Mon2Ask::
	.string "e um {STR_VAR_2} que usa {STR_VAR_1}.\p"
	.string "Me esforcei muito para criá-los, mesmo\n"
	.string "na correria.\p"
	.string "Vamos formar uma dupla e tentar!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice6Accept::
	.string "Obrigado, assim é que se fala! Aguente\n"
	.string "firme enquanto me inscrevo, tá?$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice6Reject::
	.string "Abri espaço na minha agenda cheia para\n"
	.string "estar aqui! Dê um desconto!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice7Intro::
	.string "Oi! Como vai?\p"
	.string "Sou {STR_VAR_3}, aprendiz n.o\n"
	.string "{STR_VAR_2} de {STR_VAR_1}. Prazer em\l"
	.string "conhecer você!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice7Mon1::
	.string "Escute, escute! Você precisa saber dos\n"
	.string "POKéMON que {STR_VAR_3} recomendou. Um\l"
	.string "{STR_VAR_2} com {STR_VAR_1} e$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice7Mon2Ask::
	.string "um {STR_VAR_2} com {STR_VAR_1}. Claro\n"
	.string "que os criei muito bem!\p"
	.string "Então, quer formar dupla? Com certeza\n"
	.string "será uma ótima combinação!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice7Accept::
	.string "Oba, acho que vai ser divertido! Vou me\n"
	.string "inscrever!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice7Reject::
	.string "Oh, que maldade! Eu venho com\n"
	.string "recomendação, sabia?$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice8Intro::
	.string "Permita que me apresente. Sou\n"
	.string "{STR_VAR_3}.\p"
	.string "Sirvo como aprendiz n.o {STR_VAR_2} de\n"
	.string "{STR_VAR_1}.$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice8Mon1::
	.string "Busquei o sábio conselho de {STR_VAR_3}\n"
	.string "e criei minha equipe com um {STR_VAR_2}\l"
	.string "com {STR_VAR_1}$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice8Mon2Ask::
	.string "e um {STR_VAR_2} com {STR_VAR_1}.\p"
	.string "Por favor, aceite formar dupla comigo!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice8Accept::
	.string "Oh… Que alegria! Prometo dar o melhor de\n"
	.string "mim!\p"
	.string "Claro que farei a inscrição! Por favor,\n"
	.string "espere!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice8Reject::
	.string "Eu tinha esperança de ir com você,\n"
	.string "{PLAYER}…$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice9Intro::
	.string "Iih! Você falou comigo! Eu… Que\n"
	.string "felicidade!\p"
	.string "Sou {STR_VAR_3}! Sou aprendiz n.o\n"
	.string "{STR_VAR_2} de {STR_VAR_1}!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice9Mon1::
	.string "Com o conselho de {STR_VAR_3}, treinei\n"
	.string "um {STR_VAR_2} que usa {STR_VAR_1}$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice9Mon2Ask::
	.string "e um {STR_VAR_2} que usa {STR_VAR_1}.\p"
	.string "Por favor, pode realizar meu desejo?\n"
	.string "Quero ser seu parceiro de dupla!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice9Accept::
	.string "Iih! Eu… Que tontura boa! Muito\n"
	.string "obrigado! Vou já fazer nossa inscrição!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice9Reject::
	.string "Uaaah! Não sente nem um pouco de pena?\n"
	.string "Mas isso é ainda mais legal…$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice10Intro::
	.string "Iahu! Sou aprendiz n.o {STR_VAR_2} de\n"
	.string "{STR_VAR_1}!\p"
	.string "Meu nome é {STR_VAR_3}, olá, olá!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice10Mon1::
	.string "{STR_VAR_3}, que me ensina, recomendou\n"
	.string "um {STR_VAR_2} mestre em {STR_VAR_1}$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice10Mon2Ask::
	.string "e um {STR_VAR_2} mestre em {STR_VAR_1}.\p"
	.string "Coisa boa, hein? Vai fazer dupla comigo,\n"
	.string "não vai?$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice10Accept::
	.string "Certo, excelente! Faço a inscrição\n"
	.string "rapidinho!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice10Reject::
	.string "Gaaaah! Você é puro cálculo, {PLAYER}!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice11Intro::
	.string "Ei! Temos um problemão! Hoje é o último\n"
	.string "dia da TORRE DE BATALHA!\p"
	.string "… … … … … … É brincadeira!\p"
	.string "As pessoas me chamam de {STR_VAR_3}, e\n"
	.string "eu também! Sou aprendiz n.o 1.000 de\l"
	.string "{STR_VAR_1}! Na verdade, sou n.o\l"
	.string "{STR_VAR_2}!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice11Mon1::
	.string "{STR_VAR_3} me deu uns conselhos.\n"
	.string "{STR_VAR_2} com {STR_VAR_1} e$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice11Mon2Ask::
	.string "{STR_VAR_2} com {STR_VAR_1}. Tenho dez\n"
	.string "de cada! Na verdade, só um de cada!\p"
	.string "Que tal? Quer tentar batalhas em dupla\n"
	.string "comigo?$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice11Accept::
	.string "Iupi! Vou lhe dar um POKéMON para\n"
	.string "agradecer!\p"
	.string "Brincadeira! Mas a inscrição eu vou\n"
	.string "fazer de verdade, tá?$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice11Reject::
	.string "Oh, que frieza! Vou ter que destruir a\n"
	.string "TORRE DE BATALHA por isso!\p"
	.string "Claro que não vou!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice12Intro::
	.string "Ei, você aí, a batida vou mandar!\n"
	.string "POKéMON sei comandar!\p"
	.string "Sou {STR_VAR_3}, MARINHEIRO do rap, e\n"
	.string "não de lamentar!\p"
	.string "Sou aprendiz n.o {STR_VAR_2} de\n"
	.string "{STR_VAR_1}. Não vá me dispensar!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice12Mon1::
	.string "Com o conselho de {STR_VAR_3} fui\n"
	.string "montar uma equipe de orgulhar! Um\l"
	.string "{STR_VAR_2} que usa {STR_VAR_1}$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice12Mon2Ask::
	.string "e um {STR_VAR_2} que usa {STR_VAR_1}!\p"
	.string "Nosso encontro é para comemorar, com\n"
	.string "uma vitória em dupla para celebrar!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice12Accept::
	.string "Ei, ei, que estilo o seu! A inscrição quem\n"
	.string "faz sou eu!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice12Reject::
	.string "Oh, ei, {PLAYER}, que friagem! Falo mesmo,\n"
	.string "com coragem!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice13Intro::
	.string "Iupi-iahu! Oh, não corra, não! Era só\n"
	.string "diversão!\p"
	.string "Olá! Sou {STR_VAR_3}! Sou aprendiz n.o\n"
	.string "{STR_VAR_2} de {STR_VAR_1}!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice13Mon1::
	.string "{STR_VAR_3} me disse o que fazer. Um\n"
	.string "{STR_VAR_2} que usa {STR_VAR_1}$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice13Mon2Ask::
	.string "e um {STR_VAR_2} que usa {STR_VAR_1} fui\n"
	.string "escolher.\p"
	.string "Então, o que vai dizer? Alegre o meu\n"
	.string "viver!\p"
	.string "Por favor, é um pedido! Me leve, não me\n"
	.string "deixe aqui perdido!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice13Accept::
	.string "Iahá! A sorte é minha amiga! É\n"
	.string "felicidade que não se explica!\p"
	.string "Antes de entrar na batalha, faço a\n"
	.string "inscrição sem falha!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice13Reject::
	.string "Vai me recusar assim? {PLAYER}, que\n"
	.string "tristeza para mim!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice14Intro::
	.string "Cof!\p"
	.string "Oh, desculpe, é resfriado. Mas meus\n"
	.string "POKéMON estão bem.\p"
	.string "Meu nome é {STR_VAR_3}, aprendiz n.o\n"
	.string "{STR_VAR_2} de {STR_VAR_1}. Cof!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice14Mon1::
	.string "Levei a sério o conselho de {STR_VAR_3}\n"
	.string "e montei minha equipe com um\l"
	.string "{STR_VAR_2} com {STR_VAR_1} e$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice14Mon2Ask::
	.string "um {STR_VAR_2} com {STR_VAR_1}.\p"
	.string "Treinei com eles todo dia, até no vento\n"
	.string "e na chuva.\p"
	.string "Acho que por isso peguei este\n"
	.string "resfriado.\p"
	.string "Esse é o meu jeito. Quer ser meu\n"
	.string "parceiro?$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice14Accept::
	.string "Obrigado, agradeço muito! Cof, cof!\n"
	.string "Espere um pouco enquanto me inscrevo.$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice14Reject::
	.string "Oh, não vai? {PLAYER}, acho que faríamos\n"
	.string "uma boa dupla.$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice15Intro::
	.string "Oh, olá! Que nervoso.\p"
	.string "Sou {STR_VAR_3}. Sou aprendiz n.o\n"
	.string "{STR_VAR_2} de {STR_VAR_1}.$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice15Mon1::
	.string "{STR_VAR_3} disse que esta equipe seria\n"
	.string "boa: um {STR_VAR_2} com {STR_VAR_1} e$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice15Mon2Ask::
	.string "um {STR_VAR_2} com {STR_VAR_1}.\p"
	.string "Tenho até vergonha de pedir, mas posso\n"
	.string "ir com você?$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice15Accept::
	.string "Oh, puxa, obrigado! Que timidez, mas vou\n"
	.string "dar o melhor de mim!\p"
	.string "Vou lá fazer a inscrição.$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice15Reject::
	.string "Oh, por favor, não diga não! Já estou\n"
	.string "com vergonha demais…$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice16Intro::
	.string "Sou {STR_VAR_3}, e isso não é mentira.\n"
	.string "Sou aprendiz n.o {STR_VAR_2} de\l"
	.string "{STR_VAR_1}.$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice16Mon1::
	.string "{STR_VAR_3} recomendou minha equipe.\p"
	.string "Como o conselho parecia sincero,\n"
	.string "resolvi trazer meu {STR_VAR_2} que usa\l"
	.string "{STR_VAR_1} e$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice16Mon2Ask::
	.string "meu {STR_VAR_2} que usa {STR_VAR_1}.\p"
	.string "Se possível, gostaria que me aceitasse\n"
	.string "como parceiro de dupla.$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice16Accept::
	.string "Vai mesmo me aceitar? Seria terrível\n"
	.string "demais se não fosse verdade.\p"
	.string "Mas, se concordou, está bem. Vou fazer\n"
	.string "nossa inscrição.$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_Apprentice16Reject::
	.string "Hm? Ora, por que recusaria? Essa é sua\n"
	.string "ideia de piada?$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_LassIntro::
	.string "Sou {STR_VAR_1}, uma MOCINHA!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_LassMon1::
	.string "O que tenho é um {STR_VAR_2} que usa\n"
	.string "{STR_VAR_1} e um$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_LassMon2Ask::
	.string "{STR_VAR_2} que usa {STR_VAR_1}. São\n"
	.string "esses que estão comigo.\p"
	.string "Quer ser meu parceiro?$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_LassAccept::
	.string "Obrigada! Vou fazer a inscrição!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_LassReject::
	.string "Não quer ser meu parceiro? Vai se\n"
	.string "arrepender depois!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_YoungsterIntro::
	.string "Olá!\p"
	.string "Sou o GAROTO {STR_VAR_1}!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_YoungsterMon1::
	.string "Quer saber o que eu tenho? Um\n"
	.string "{STR_VAR_2} com {STR_VAR_1} e$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_YoungsterMon2Ask::
	.string "um {STR_VAR_2} com {STR_VAR_1}!\p"
	.string "Vai fazer dupla comigo, não vai?$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_YoungsterAccept::
	.string "Oba! Vou me inscrever, tá?$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_YoungsterReject::
	.string "Ahh! Se fizesse dupla com meus POKéMON,\n"
	.string "ninguém nos pararia!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_HikerIntro::
	.string "Iahu! Sou o MONTANHISTA {STR_VAR_1}!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_HikerMon1::
	.string "Sabe o que tenho comigo? Meu\n"
	.string "{STR_VAR_2} que usa {STR_VAR_1} e$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_HikerMon2Ask::
	.string "meu {STR_VAR_2} que usa {STR_VAR_1}!\p"
	.string "Parece bom, hein? Quer formar uma\n"
	.string "dupla?$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_HikerAccept::
	.string "Iahu! Vou fazer a inscrição, então.$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_HikerReject::
	.string "Eu gostaria de ter você ao meu lado na\n"
	.string "batalha.$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_BeautyIntro::
	.string "Olá! Sou {STR_VAR_1}, uma BELDADE!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_BeautyMon1::
	.string "Sabe o que andei criando? Um\n"
	.string "{STR_VAR_2} com {STR_VAR_1} e$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_BeautyMon2Ask::
	.string "um {STR_VAR_2} com {STR_VAR_1}!\p"
	.string "O que acha? Quer montar uma dupla\n"
	.string "comigo?$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_BeautyAccept::
	.string "Maravilha! Vou fazer a inscrição agora!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_BeautyReject::
	.string "Que decepção!\p"
	.string "Nós dois juntos… Teríamos sido os\n"
	.string "melhores!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_FishermanIntro::
	.string "E aí!\p"
	.string "Sabe quem eu sou? Sou {STR_VAR_1}, o\n"
	.string "PESCADOR!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_FishermanMon1::
	.string "Tenho comigo uma equipe com um\n"
	.string "{STR_VAR_2} que usa {STR_VAR_1} e$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_FishermanMon2Ask::
	.string "um {STR_VAR_2} que usa {STR_VAR_1}.\p"
	.string "Então, que tal? Vai batalhar ao meu\n"
	.string "lado?$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_FishermanAccept::
	.string "Bom, bom! Deixe comigo!\p"
	.string "Vou fazer nossa inscrição agora.$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_FishermanReject::
	.string "E a gente combinava tão bem…$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_LadyIntro::
	.string "Muito prazer em conhecer você. Sou\n"
	.string "{STR_VAR_1}, uma DAMA.$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_LadyMon1::
	.string "Acompanha-me uma equipe com um\n"
	.string "{STR_VAR_2} com {STR_VAR_1} e$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_LadyMon2Ask::
	.string "um {STR_VAR_2} com {STR_VAR_1}.\p"
	.string "Espero ter sua aprovação, pois desejo\n"
	.string "sua companhia como parceiro.$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_LadyAccept::
	.string "Agradeço de coração. Cuidarei da\n"
	.string "inscrição.$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_LadyReject::
	.string "Tenho certeza de que vai se arrepender\n"
	.string "de não me ter ao seu lado.$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_CyclingTriathleteFIntro::
	.string "Sou TRIATLETA, {STR_VAR_1}!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_CyclingTriathleteFMon1::
	.string "O que eu tenho… Um {STR_VAR_2} com\n"
	.string "{STR_VAR_1} e$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_CyclingTriathleteFMon2Ask::
	.string "um {STR_VAR_2} com {STR_VAR_1}! Essa é\n"
	.string "minha dupla!\p"
	.string "Por favor? Quer formar dupla comigo?$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_CyclingTriathleteFAccept::
	.string "Puxa, obrigado! Vou me inscrever no\n"
	.string "balcão.$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_CyclingTriathleteFReject::
	.string "Nós dois juntos teríamos sido fortes,\n"
	.string "com certeza!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_BugCatcherIntro::
	.string "Oi! Sou o CAÇADOR DE INSETOS\n"
	.string "{STR_VAR_1}!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_BugCatcherMon1::
	.string "Olhe só o que eu tenho! Um {STR_VAR_2}\n"
	.string "com {STR_VAR_1} e$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_BugCatcherMon2Ask::
	.string "um {STR_VAR_2} com {STR_VAR_1}!\p"
	.string "Então, escute! Quer formar uma dupla?$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_BugCatcherAccept::
	.string "Beleza!\p"
	.string "Vou fazer a tal inscrição no balcão.$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_BugCatcherReject::
	.string "Ahh, meus POKéMON são demais. Espero\n"
	.string "que não se arrependa!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_SchoolKidMIntro::
	.string "Bom dia! Sou {STR_VAR_1}, ESTUDANTE!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_SchoolKidMMon1::
	.string "Estou criando um {STR_VAR_2} que usa\n"
	.string "{STR_VAR_1}$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_SchoolKidMMon2Ask::
	.string "e um {STR_VAR_2} que usa {STR_VAR_1}.\p"
	.string "Nada mau, não acha? Gostaria de formar\n"
	.string "uma dupla?$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_SchoolKidMAccept::
	.string "Muito obrigado! Vou terminar a\n"
	.string "inscrição.$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_SchoolKidMReject::
	.string "Que pena…\p"
	.string "Eu esperava aprender com você como\n"
	.string "parceiro…$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_RichBoyIntro::
	.string "E aí! Vou dizer quem eu sou! Sou o\n"
	.string "MENINO RICO {STR_VAR_1}!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_RichBoyMon1::
	.string "Adivinhe o que eu tenho! Um {STR_VAR_2}\n"
	.string "com {STR_VAR_1} e$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_RichBoyMon2Ask::
	.string "um {STR_VAR_2} com {STR_VAR_1}!\p"
	.string "Estou disposto a lhe oferecer a chance\n"
	.string "de fazer dupla comigo.$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_RichBoyAccept::
	.string "Escolha esperta!\p"
	.string "Termino a inscrição rapidinho!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_RichBoyReject::
	.string "Recusar logo a mim? Vai se arrepender\n"
	.string "dessa decisão, com certeza!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_BlackBeltIntro::
	.string "Hiyah! Sou o FAIXA PRETA {STR_VAR_1}.$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_BlackBeltMon1::
	.string "Meus companheiros são um {STR_VAR_2}\n"
	.string "que usa {STR_VAR_1}$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_BlackBeltMon2Ask::
	.string "e um {STR_VAR_2} que usa {STR_VAR_1}.\p"
	.string "Por favor, realize meu desejo! Permita\n"
	.string "que eu seja seu parceiro!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_BlackBeltAccept::
	.string "Hiyah! Vou me inscrever imediatamente!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_BlackBeltReject::
	.string "Entendo… Espero ter uma chance da\n"
	.string "próxima vez…$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_TuberFIntro::
	.string "Oi, você aí! Sou {STR_VAR_1} e vivo de\n"
	.string "BOIA!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_TuberFMon1::
	.string "Vou dizer o que eu tenho. Um {STR_VAR_2}\n"
	.string "com {STR_VAR_1} e$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_TuberFMon2Ask::
	.string "um {STR_VAR_2} com {STR_VAR_1}! Posso\n"
	.string "entrar na sua dupla, por favor?$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_TuberFAccept::
	.string "Obrigada! Vou nos inscrever agora!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_TuberFReject::
	.string "Se a gente formasse dupla, seria tão\n"
	.string "forte!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_HexManiacIntro::
	.string "Saudações… Sou a BRUXA {STR_VAR_1}…$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_HexManiacMon1::
	.string "Trago comigo um {STR_VAR_2} que usa\n"
	.string "{STR_VAR_1} e também um$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_HexManiacMon2Ask::
	.string "{STR_VAR_2} que usa {STR_VAR_1}…\p"
	.string "Eu lhe suplico… Junte-se a mim numa\n"
	.string "dupla…$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_HexManiacAccept::
	.string "Eu agradeço… Farei nossa inscrição…$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_HexManiacReject::
	.string "Eu ansiava tanto por ir com você…$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_PkmnBreederMIntro::
	.string "Como vai? Sou {STR_VAR_1}, CRIADORA DE\n"
	.string "POKéMON!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_PkmnBreederMMon1::
	.string "Estou criando dois muito bons! Um\n"
	.string "{STR_VAR_2} com {STR_VAR_1} e$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_PkmnBreederMMon2Ask::
	.string "um {STR_VAR_2} com {STR_VAR_1}!\p"
	.string "Que tal? Está a fim de fazer dupla\n"
	.string "comigo?$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_PkmnBreederMAccept::
	.string "Muita gentileza sua!\p"
	.string "Vou cuidar da inscrição, então espere\n"
	.string "bem aqui!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_PkmnBreederMReject::
	.string "Eu queria tanto ser sua parceira…$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_RunningTriathleteFIntro::
	.string "Ora, olá! Sou TRIATLETA, {STR_VAR_1}!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_RunningTriathleteFMon1::
	.string "Quer saber com quem eu corro? Um\n"
	.string "{STR_VAR_2} com {STR_VAR_1} e$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_RunningTriathleteFMon2Ask::
	.string "um {STR_VAR_2} com {STR_VAR_1}!\p"
	.string "E aí? Quer fazer dupla comigo?$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_RunningTriathleteFAccept::
	.string "Boa!\p"
	.string "Vou correndo e termino a inscrição!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_RunningTriathleteFReject::
	.string "Você e eu, a gente seria o máximo. Que\n"
	.string "pena…$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_RunningTriathleteMIntro::
	.string "Ei, você aí! Meu nome é {STR_VAR_1}! Sou\n"
	.string "TRIATLETA!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_RunningTriathleteMMon1::
	.string "Corro com minha equipe resistente: um\n"
	.string "{STR_VAR_2} com {STR_VAR_1} e$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_RunningTriathleteMMon2Ask::
	.string "um {STR_VAR_2} com {STR_VAR_1}!\p"
	.string "Nada mau, hein? A gente devia fazer\n"
	.string "dupla!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_RunningTriathleteMAccept::
	.string "Isso! Vou me inscrever num piscar de\n"
	.string "olhos!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_RunningTriathleteMReject::
	.string "Eu queria muito batalhar em dupla com\n"
	.string "você…$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_BattleGirlIntro::
	.string "Sou a LUTADORA {STR_VAR_1}!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_BattleGirlMon1::
	.string "Andei fortalecendo um {STR_VAR_2} que\n"
	.string "usa {STR_VAR_1} e$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_BattleGirlMon2Ask::
	.string "um {STR_VAR_2} que usa {STR_VAR_1}!\p"
	.string "Gosta dessa combinação? Que tal a\n"
	.string "gente se juntar?$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_BattleGirlAccept::
	.string "Ora, obrigada!\p"
	.string "Vou fazer a inscrição já!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_BattleGirlReject::
	.string "Com você, achei que formaríamos a dupla\n"
	.string "suprema…$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_CyclingTriathleteMIntro::
	.string "Sou TRIATLETA, {STR_VAR_1}!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_CyclingTriathleteMMon1::
	.string "Tenho corrido com um {STR_VAR_2} que\n"
	.string "sabe usar {STR_VAR_1}$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_CyclingTriathleteMMon2Ask::
	.string "e um {STR_VAR_2} com {STR_VAR_1}!\p"
	.string "A gente podia fazer dupla. Não seria\n"
	.string "ótimo?$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_CyclingTriathleteMAccept::
	.string "Obrigado!\p"
	.string "Vou fazer nossa inscrição, e é agora!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_CyclingTriathleteMReject::
	.string "Ahh, que pena. Seríamos a dupla mais\n"
	.string "forte de todas!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_TuberMIntro::
	.string "Eu? Sou {STR_VAR_1} e vivo de BOIA!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_TuberMMon1::
	.string "O que tenho comigo? Um {STR_VAR_2} com\n"
	.string "{STR_VAR_1} e$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_TuberMMon2Ask::
	.string "um {STR_VAR_2} com {STR_VAR_1}!\p"
	.string "Ei? Vai fazer dupla comigo, né?$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_TuberMAccept::
	.string "Certo!\p"
	.string "Vou me inscrever! Vamos arrasar juntos!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_TuberMReject::
	.string "Meus POKéMON são fortes mesmo… Que\n"
	.string "pena que não quer fazer dupla.$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_GuitaristIntro::
	.string "Iei-hei! Pode me chamar de GUITARRISTA\n"
	.string "{STR_VAR_1}!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_GuitaristMon1::
	.string "Olhe só minha banda! Um {STR_VAR_2} com\n"
	.string "{STR_VAR_1} e$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_GuitaristMon2Ask::
	.string "um {STR_VAR_2} com {STR_VAR_1}!\p"
	.string "Iei-hei! Que loucura, hein? Temos que\n"
	.string "fazer um dueto em dupla!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_GuitaristAccept::
	.string "Iei-hei! É isso aí! Vou fazer a tal\n"
	.string "inscrição agora!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_GuitaristReject::
	.string "Meus POKéMON são puro rock! Vai se\n"
	.string "arrepender, estou dizendo!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_GentlemanIntro::
	.string "Prazer em conhecer você. Sou\n"
	.string "{STR_VAR_1}, um CAVALHEIRO.$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_GentlemanMon1::
	.string "Acompanham-me meu fiel {STR_VAR_2} que\n"
	.string "usa {STR_VAR_1} e$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_GentlemanMon2Ask::
	.string "um {STR_VAR_2} que usa {STR_VAR_1}.\p"
	.string "Posso convidar você para uma parceria\n"
	.string "em dupla?$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_GentlemanAccept::
	.string "Ah, agradeço sua confiança. Farei logo a\n"
	.string "inscrição.$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_GentlemanReject::
	.string "É uma grande pena…\p"
	.string "Aguardarei ansiosamente a próxima\n"
	.string "oportunidade…$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_PokefanMIntro::
	.string "Olá, sou {STR_VAR_1}, e sou POKéFÃ.$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_PokefanMMon1::
	.string "Tenho comigo agora um {STR_VAR_2} que\n"
	.string "sabe o golpe {STR_VAR_1} e$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_PokefanMMon2Ask::
	.string "um {STR_VAR_2} com {STR_VAR_1}.\p"
	.string "Gosta do que vê? Por que não faz dupla\n"
	.string "comigo?$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_PokefanMAccept::
	.string "Obrigado! Eu cuido da inscrição!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_PokefanMReject::
	.string "Meus POKéMON são de primeira… Pena que\n"
	.string "não saiba apreciar isso.$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_ExpertMIntro::
	.string "Hm! Sou {STR_VAR_1}, e MESTRE é o que\n"
	.string "sou!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_ExpertMMon1::
	.string "Os POKéMON que fortaleci são um\n"
	.string "{STR_VAR_2} com {STR_VAR_1} e$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_ExpertMMon2Ask::
	.string "um {STR_VAR_2} com {STR_VAR_1}!\p"
	.string "O que me diz de uma dupla comigo?$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_ExpertMAccept::
	.string "Hm! Vou já fazer a inscrição! Vamos os\n"
	.string "dois dar o nosso melhor!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_ExpertMReject::
	.string "Espero que sua escolha seja mesmo a\n"
	.string "correta…$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_ExpertFIntro::
	.string "Olá, olá. Sou {STR_VAR_1}, e sou MESTRE.$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_ExpertFMon1::
	.string "Criei meus POKéMON com todo o cuidado.\n"
	.string "Um {STR_VAR_2} com {STR_VAR_1} e$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_ExpertFMon2Ask::
	.string "um {STR_VAR_2} com {STR_VAR_1}, é o que\n"
	.string "tenho.\p"
	.string "Não gostaria de formar dupla comigo?$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_ExpertFAccept::
	.string "Bom, bom. Vou já cuidar da inscrição.$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_ExpertFReject::
	.string "Talvez a gente forme uma equipe da\n"
	.string "próxima vez.$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_DragonTamerIntro::
	.string "Sou {STR_VAR_1}, DOMADOR DE DRAGÕES!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_DragonTamerMon1::
	.string "A equipe que ando fortalecendo tem um\n"
	.string "{STR_VAR_2} com {STR_VAR_1} e$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_DragonTamerMon2Ask::
	.string "um {STR_VAR_2} com {STR_VAR_1}!\p"
	.string "Que tal? Quer ser meu parceiro?$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_DragonTamerAccept::
	.string "Certo, vou dar o meu melhor! Vou me\n"
	.string "inscrever agora, tudo bem?$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_DragonTamerReject::
	.string "Não vai achar muitos parceiros mais\n"
	.string "fortes que eu!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_BirdKeeperIntro::
	.string "Sou {STR_VAR_1}, CRIADOR DE PÁSSAROS!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_BirdKeeperMon1::
	.string "Que POKéMON eu tenho? Um {STR_VAR_2}\n"
	.string "com {STR_VAR_1} e$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_BirdKeeperMon2Ask::
	.string "um {STR_VAR_2} com {STR_VAR_1}.\p"
	.string "Não acha que faríamos uma dupla\n"
	.string "decente?$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_BirdKeeperAccept::
	.string "Ótimo, obrigado! Eu cuido da inscrição!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_BirdKeeperReject::
	.string "Meus POKéMON e eu somos fortes. Que\n"
	.string "decepção.$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_NinjaBoyIntro::
	.string "Sou o MENINO NINJA {STR_VAR_1}!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_NinjaBoyMon1::
	.string "Minha equipe POKéMON tem um\n"
	.string "{STR_VAR_2} com {STR_VAR_1} e$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_NinjaBoyMon2Ask::
	.string "um {STR_VAR_2} com {STR_VAR_1}!\p"
	.string "Vamos fazer dupla juntos!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_NinjaBoyAccept::
	.string "Oba! Deixe eu ir me inscrever!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_NinjaBoyReject::
	.string "Vai se arrepender de não ter meus\n"
	.string "POKéMON fortes do seu lado!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_ParasolLadyIntro::
	.string "Olá! Sou {STR_VAR_1}, a MOÇA DA\n"
	.string "SOMBRINHA!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_ParasolLadyMon1::
	.string "Quem me acompanha agora é meu\n"
	.string "{STR_VAR_2} que usa {STR_VAR_1} e$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_ParasolLadyMon2Ask::
	.string "um {STR_VAR_2} que usa {STR_VAR_1}.\p"
	.string "Não são uma graça? Quer fazer dupla com\n"
	.string "a gente?$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_ParasolLadyAccept::
	.string "Muito obrigada!\p"
	.string "Vou me inscrever no balcão. Não vamos\n"
	.string "decepcionar um ao outro!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_ParasolLadyReject::
	.string "Meus POKéMON são incrivelmente fortes.\n"
	.string "Que decepção…$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_BugManiacIntro::
	.string "Olá. Sou {STR_VAR_1}, MANÍACO POR\n"
	.string "INSETOS!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_BugManiacMon1::
	.string "Encontrei meus POKéMON, sim. Um\n"
	.string "{STR_VAR_2} com {STR_VAR_1} e$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_BugManiacMon2Ask::
	.string "um {STR_VAR_2} com {STR_VAR_1}, foi o\n"
	.string "que encontrei.\p"
	.string "Posso convidar você para formar uma\n"
	.string "dupla?$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_BugManiacAccept::
	.string "Certo! Entendido!\p"
	.string "Não demoro com a inscrição!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_BugManiacReject::
	.string "Com os POKéMON que encontrei, não\n"
	.string "teríamos perdido…$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_SailorIntro::
	.string "Ahoy, você aí! Sou o MARINHEIRO\n"
	.string "{STR_VAR_1}!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_SailorMon1::
	.string "Vou lhe mostrar meu orgulho! Um\n"
	.string "{STR_VAR_2} com {STR_VAR_1} e$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_SailorMon2Ask::
	.string "um {STR_VAR_2} com {STR_VAR_1}!\p"
	.string "Claro que não vai me recusar. Vamos\n"
	.string "fazer dupla, certo?$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_SailorAccept::
	.string "Não esperava menos! Vou me inscrever\n"
	.string "agora.$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_SailorReject::
	.string "A gente teria atropelado os oponentes!\n"
	.string "Que pena!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_CollectorIntro::
	.string "Oi, sou {STR_VAR_1}. Sou COLECIONADOR.$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_CollectorMon1::
	.string "As joias da minha coleção são meu\n"
	.string "{STR_VAR_2} com {STR_VAR_1} e$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_CollectorMon2Ask::
	.string "um {STR_VAR_2} com {STR_VAR_1}!\p"
	.string "Bacana, hein? A gente devia formar uma\n"
	.string "equipe.$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_CollectorAccept::
	.string "Oh, isso!\p"
	.string "Bem, não vamos perder tempo. Vou\n"
	.string "inscrever nós dois.$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_CollectorReject::
	.string "Puxa, que chato. Você não aprecia meus\n"
	.string "POKéMON.$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_PkmnRangerMIntro::
	.string "Olá, sou {STR_VAR_1}. Sou POKéMON\n"
	.string "RANGER.$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_PkmnRangerMMon1::
	.string "Quem me faz companhia é um {STR_VAR_2}\n"
	.string "que usa {STR_VAR_1} e$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_PkmnRangerMMon2Ask::
	.string "um {STR_VAR_2} com {STR_VAR_1}!\p"
	.string "Não acha que faríamos uma dupla\n"
	.string "impressionante?$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_PkmnRangerMAccept::
	.string "Que ótimo! Vou cuidar da inscrição\n"
	.string "agora.$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_PkmnRangerMReject::
	.string "Da próxima vez, escolha meus POKéMON,\n"
	.string "tá?$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_PkmnRangerFIntro::
	.string "Meu nome é {STR_VAR_1}. Sou POKéMON\n"
	.string "RANGER!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_PkmnRangerFMon1::
	.string "Vou contar da minha equipe. Tenho um\n"
	.string "{STR_VAR_2} com {STR_VAR_1} e$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_PkmnRangerFMon2Ask::
	.string "um {STR_VAR_2} com {STR_VAR_1}!\p"
	.string "Que tal formar dupla com a minha\n"
	.string "turminha?$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_PkmnRangerFAccept::
	.string "Vamos dar o nosso melhor! Faço a\n"
	.string "inscrição rapidinho!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_PkmnRangerFReject::
	.string "Espero que escolha meus POKéMON da\n"
	.string "próxima vez.$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_AromaLadyIntro::
	.string "Prazer em conhecer você. Sou\n"
	.string "{STR_VAR_1}. Eu me considero uma MOÇA\l"
	.string "DOS AROMAS.$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_AromaLadyMon1::
	.string "Viajo com um {STR_VAR_2} que usa\n"
	.string "{STR_VAR_1} e$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_AromaLadyMon2Ask::
	.string "um {STR_VAR_2} que usa {STR_VAR_1}.\p"
	.string "Espero que lhe agradem. Gostaria de\n"
	.string "fazer dupla comigo?$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_AromaLadyAccept::
	.string "Fico honrada por me aceitar. Vou me\n"
	.string "inscrever neste instante.$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_AromaLadyReject::
	.string "Seria maravilhoso se formássemos dupla\n"
	.string "da próxima vez.$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_RuinManiacIntro::
	.string "Quer saber quem eu sou? Sou\n"
	.string "{STR_VAR_1}, o MANÍACO POR RUÍNAS!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_RuinManiacMon1::
	.string "Os POKéMON que tenho comigo são um\n"
	.string "{STR_VAR_2} com {STR_VAR_1} e$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_RuinManiacMon2Ask::
	.string "um {STR_VAR_2} com {STR_VAR_1}!\p"
	.string "Intrigante, hein? Que tal você e eu\n"
	.string "sermos parceiros?$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_RuinManiacAccept::
	.string "É uma decisão sensata! Vou preencher a\n"
	.string "papelada da inscrição.$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_RuinManiacReject::
	.string "Hmm… Eu acho meus POKéMON fortes…$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_CoolTrainerMIntro::
	.string "Sou CRAQUE, {STR_VAR_1}!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_CoolTrainerMMon1::
	.string "Os POKéMON que tenho agora são um\n"
	.string "{STR_VAR_2} com {STR_VAR_1} e$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_CoolTrainerMMon2Ask::
	.string "um {STR_VAR_2} com {STR_VAR_1}. Legal,\n"
	.string "hein?\p"
	.string "Não acha que seria bem legal se a gente\n"
	.string "fizesse dupla?$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_CoolTrainerMAccept::
	.string "Legal! Faço a inscrição num piscar de\n"
	.string "olhos!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_CoolTrainerMReject::
	.string "Achei que faríamos a melhor equipe de\n"
	.string "todas.$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_CoolTrainerFIntro::
	.string "Sou CRAQUE, {STR_VAR_1}!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_CoolTrainerFMon1::
	.string "A equipe que ando criando tem um\n"
	.string "{STR_VAR_2} com {STR_VAR_1} e$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_CoolTrainerFMon2Ask::
	.string "um {STR_VAR_2} com {STR_VAR_1}.\p"
	.string "Parece bom? Que tal virarmos parceiros?$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_CoolTrainerFAccept::
	.string "Beleza pura! É melhor eu fazer a\n"
	.string "inscrição.$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_CoolTrainerFReject::
	.string "Eu pensava que seríamos uma dupla\n"
	.string "forte…$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_PokemaniacIntro::
	.string "E aí! Sou {STR_VAR_1}, o POKéMANÍACO!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_PokemaniacMon1::
	.string "O que um cara como eu tem? Um\n"
	.string "{STR_VAR_2} com {STR_VAR_1} e$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_PokemaniacMon2Ask::
	.string "um {STR_VAR_2} com {STR_VAR_1}, é isso!\p"
	.string "Vamos lá! Vamos pisotear todo mundo em\n"
	.string "dupla!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_PokemaniacAccept::
	.string "Boa! Vou inscrever nós dois!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_PokemaniacReject::
	.string "Meus POKéMON são brutais! Não é culpa\n"
	.string "minha se você se arrepender!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_KindlerIntro::
	.string "E aí, você! Sou {STR_VAR_1}, CUSPIDOR DE\n"
	.string "FOGO!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_KindlerMon1::
	.string "Sabe o que meu treino preparou? Um\n"
	.string "{STR_VAR_2} com {STR_VAR_1} e$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_KindlerMon2Ask::
	.string "um {STR_VAR_2} com {STR_VAR_1}!\p"
	.string "E então, o que me diz? Quer formar uma\n"
	.string "dupla?$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_KindlerAccept::
	.string "Isso! Vou cuidar da inscrição.$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_KindlerReject::
	.string "Prometa que fará dupla comigo da\n"
	.string "próxima vez que a gente se cruzar.$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_CamperIntro::
	.string "Sou {STR_VAR_1}, um CAMPISTA!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_CamperMon1::
	.string "Estou criando um {STR_VAR_2} que usa\n"
	.string "{STR_VAR_1} e um$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_CamperMon2Ask::
	.string "{STR_VAR_2} que usa {STR_VAR_1}.\p"
	.string "Acha que seria divertido fazer dupla?\n"
	.string "Aposto que sim!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_CamperAccept::
	.string "É! Lá vou eu me inscrever!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_CamperReject::
	.string "Da próxima vez, tá? Quero estar na sua\n"
	.string "equipe.$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_PicnickerIntro::
	.string "Olá! Sou {STR_VAR_1}, uma\n"
	.string "EXCURSIONISTA!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_PicnickerMon1::
	.string "Os POKéMON que levo comigo são um\n"
	.string "{STR_VAR_2} com {STR_VAR_1} e$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_PicnickerMon2Ask::
	.string "um {STR_VAR_2} com {STR_VAR_1}.\p"
	.string "Tem interesse em fazer dupla comigo?$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_PicnickerAccept::
	.string "Ora, obrigada! Vou fazer a inscrição\n"
	.string "agora.$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_PicnickerReject::
	.string "Seria bom se eu pudesse ir com você em\n"
	.string "outra ocasião.$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_PsychicMIntro::
	.string "Sou {STR_VAR_1}, e tenho dons\n"
	.string "PSÍQUICOS!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_PsychicMMon1::
	.string "A dupla que ando criando é um\n"
	.string "{STR_VAR_2} com {STR_VAR_1} e$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_PsychicMMon2Ask::
	.string "um {STR_VAR_2} com {STR_VAR_1}.\p"
	.string "Gostaria de formar dupla comigo?$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_PsychicMAccept::
	.string "Claro! Eu cuido da inscrição!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_PsychicMReject::
	.string "Se nos encontrarmos de novo, aí sim\n"
	.string "quero fazer dupla com você.$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_PsychicFIntro::
	.string "Sou {STR_VAR_1}. Tenho poderes\n"
	.string "PSÍQUICOS.$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_PsychicFMon1::
	.string "Um {STR_VAR_2} com {STR_VAR_1} e$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_PsychicFMon2Ask::
	.string "um {STR_VAR_2} com {STR_VAR_1} são meus\n"
	.string "discípulos.\p"
	.string "A ideia de formar uma parceria em dupla\n"
	.string "não lhe intriga?$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_PsychicFAccept::
	.string "Obrigada. Vou cuidar da inscrição.$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_PsychicFReject::
	.string "Espero que haja outra chance de forjar\n"
	.string "uma aliança.$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_SchoolKidFIntro::
	.string "Sou {STR_VAR_1}, ESTUDANTE!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_SchoolKidFMon1::
	.string "Um {STR_VAR_2} que usa {STR_VAR_1}$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_SchoolKidFMon2Ask::
	.string "e um {STR_VAR_2} que usa {STR_VAR_1}\n"
	.string "são minha dupla de POKéMON.\p"
	.string "Posso, por favor, fazer dupla com você?$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_SchoolKidFAccept::
	.string "Ooh, obrigada! Vou já me inscrever no\n"
	.string "balcão!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_SchoolKidFReject::
	.string "Por favor? Posso ir com você da próxima\n"
	.string "vez?$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_PkmnBreederFIntro::
	.string "Oi! O nome é {STR_VAR_1}! Sou CRIADOR DE\n"
	.string "POKéMON!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_PkmnBreederFMon1::
	.string "Os POKéMON que criei são um {STR_VAR_2}\n"
	.string "que usa {STR_VAR_1} e$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_PkmnBreederFMon2Ask::
	.string "um {STR_VAR_2} que usa {STR_VAR_1}.\p"
	.string "Parece interessante? Que tal formar\n"
	.string "uma dupla, então?$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_PkmnBreederFAccept::
	.string "Tudo certo! Deixe a inscrição comigo!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_PkmnBreederFReject::
	.string "Tem que fazer dupla comigo da próxima\n"
	.string "vez, tá?$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_PokefanFIntro::
	.string "Sou {STR_VAR_1} e tenho orgulho de\n"
	.string "dizer que sou POKéFÃ.$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_PokefanFMon1::
	.string "Os POKéMON queridinhos que criei são um\n"
	.string "{STR_VAR_2} com {STR_VAR_1} e$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_PokefanFMon2Ask::
	.string "um {STR_VAR_2} com {STR_VAR_1}.\p"
	.string "Não são as coisas mais fofas? A gente\n"
	.string "devia formar uma equipe!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_PokefanFAccept::
	.string "Obrigada, meu bem! Já vou me inscrever!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_PokefanFReject::
	.string "Meus queridinhos são os melhores, fique\n"
	.string "sabendo. Que irritante!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_SwimmerFIntro::
	.string "Oi, sou {STR_VAR_1} e adoro NADAR.$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_SwimmerFMon1::
	.string "Um {STR_VAR_2} que usa {STR_VAR_1}$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_SwimmerFMon2Ask::
	.string "e um {STR_VAR_2} que usa {STR_VAR_1}\n"
	.string "foram os que treinei.\p"
	.string "Você e eu, vamos fazer uma dupla.$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_SwimmerFAccept::
	.string "Que legal! Vou inscrever nós dois.$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_SwimmerFReject::
	.string "Se nos encontrarmos de novo, você me\n"
	.string "deve uma dupla!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_SwimmingTriathleteMIntro::
	.string "Como é que é? Sou {STR_VAR_1},\n"
	.string "TRIATLETA.$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_SwimmingTriathleteMMon1::
	.string "Tenho dois POKéMON decentes. Um\n"
	.string "{STR_VAR_2} com {STR_VAR_1} e$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_SwimmingTriathleteMMon2Ask::
	.string "um {STR_VAR_2} com {STR_VAR_1}!\p"
	.string "Seria legal se a gente fizesse dupla,\n"
	.string "então, que tal?$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_SwimmingTriathleteMAccept::
	.string "É isso aí! Espere enquanto me inscrevo,\n"
	.string "tá?$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_SwimmingTriathleteMReject::
	.string "Conto que me deixe ir com você da\n"
	.string "próxima vez, que tal?$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_SwimmingTriathleteFIntro::
	.string "Sou TRIATLETA, {STR_VAR_1}!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_SwimmingTriathleteFMon1::
	.string "Um {STR_VAR_2} com {STR_VAR_1} e$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_SwimmingTriathleteFMon2Ask::
	.string "outro {STR_VAR_2} que sabe usar\n"
	.string "{STR_VAR_1}. Essa é minha dupla.\p"
	.string "O que acha? Faríamos uma boa equipe, eu\n"
	.string "diria.$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_SwimmingTriathleteFAccept::
	.string "Gosto dessa resposta! Termino a\n"
	.string "inscrição rapidinho!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_SwimmingTriathleteFReject::
	.string "Vai me dar outra chance de formar uma\n"
	.string "parceria, não vai?$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_SwimmerMIntro::
	.string "Oi, você aí! Olá! Sou {STR_VAR_1} e adoro\n"
	.string "NADAR!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_SwimmerMMon1::
	.string "Olhe só o que andei criando! Um\n"
	.string "{STR_VAR_2} com {STR_VAR_1} e$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_SwimmerMMon2Ask::
	.string "um {STR_VAR_2} com {STR_VAR_1}!\p"
	.string "Que beleza, hein? Seria uma beleza\n"
	.string "formar uma equipe, também!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_SwimmerMAccept::
	.string "Muito agradecida! Vou resolver essa tal\n"
	.string "inscrição!$"

BattleFrontier_BattleTowerMultiPartnerRoom_Text_SwimmerMReject::
	.string "Se nos encontrarmos de novo, você tem\n"
	.string "que fazer dupla comigo. Vai fazer, né?$"

