Route114_FossilManiacsTunnel_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route114_FossilManiacsTunnel_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, Route114_FossilManiacsTunnel_OnLoad
	.byte 0

Route114_FossilManiacsTunnel_OnTransition:
	call_if_set FLAG_SYS_GAME_CLEAR, Route114_FossilManiacsTunnel_EventScript_MoveFossilManiac
	end

Route114_FossilManiacsTunnel_EventScript_MoveFossilManiac::
	setobjectxyperm LOCALID_FOSSIL_MANIAC, 6, 5
	setobjectmovementtype LOCALID_FOSSIL_MANIAC, MOVEMENT_TYPE_FACE_DOWN
	return

Route114_FossilManiacsTunnel_OnLoad:
	call_if_unset FLAG_SYS_GAME_CLEAR, Route114_FossilManiacsTunnel_EventScript_CloseDesertUnderpass
	end

Route114_FossilManiacsTunnel_EventScript_CloseDesertUnderpass::
	setmetatile 6, 1, METATILE_Fallarbor_RedRockWall, TRUE
	setmetatile 6, 2, METATILE_Fallarbor_RedRockWall, TRUE
	return

Route114_FossilManiacsTunnel_EventScript_ManiacMentionCaveIn::
	lockall
	applymovement LOCALID_FOSSIL_MANIAC, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox Route114_FossilManiacsTunnel_Text_NotSafeThatWay, MSGBOX_DEFAULT
	setvar VAR_FOSSIL_MANIAC_STATE, 2
	releaseall
	end

Route114_FossilManiacsTunnel_EventScript_FossilManiac::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_REVIVED_FOSSIL_MON, Route114_FossilManiacsTunnel_EventScript_PlayerRevivedFossil
	checkitem ITEM_ROOT_FOSSIL
	goto_if_eq VAR_RESULT, TRUE, Route114_FossilManiacsTunnel_EventScript_PlayerHasFossil
	checkitem ITEM_CLAW_FOSSIL
	goto_if_eq VAR_RESULT, TRUE, Route114_FossilManiacsTunnel_EventScript_PlayerHasFossil
	msgbox Route114_FossilManiacsTunnel_Text_LookInDesertForFossils, MSGBOX_DEFAULT
	release
	end

Route114_FossilManiacsTunnel_EventScript_PlayerHasFossil::
	msgbox Route114_FossilManiacsTunnel_Text_DevonCorpRevivingFossils, MSGBOX_DEFAULT
	release
	end

Route114_FossilManiacsTunnel_EventScript_PlayerRevivedFossil::
	msgbox Route114_FossilManiacsTunnel_Text_FossilsAreWonderful, MSGBOX_DEFAULT
	release
	end

Route114_FossilManiacsTunnel_Text_LookInDesertForFossils:
	.string "Sou o MANÍACO POR FÓSSEIS… Um cara\n"
	.string "legal que ama FÓSSEIS…\p"
	.string "Quer um FÓSSIL?\p"
	.string "Mas os FÓSSEIS daqui são todos meus…\n"
	.string "Nenhum para você…\p"
	.string "Se não aguenta ficar sem um, procure\n"
	.string "num deserto, onde pedras e areia podem\l"
	.string "esconder FÓSSEIS…$"

Route114_FossilManiacsTunnel_Text_DevonCorpRevivingFossils:
	.string "Você achou um FÓSSIL, não foi? Que\n"
	.string "legal… Que sonho…\p"
	.string "O que vai fazer com ele?\p"
	.string "Ouvi dizer que a DEVON pesquisa como\n"
	.string "reviver POKéMON a partir de FÓSSEIS…\p"
	.string "Eu amo os meus, então nunca faria uma\n"
	.string "coisa dessas…$"

Route114_FossilManiacsTunnel_Text_FossilsAreWonderful:
	.string "FÓSSEIS são tão… maravilhosos… Que\n"
	.string "sonho…$"

Route114_FossilManiacsTunnel_Text_NotSafeThatWay:
	.string "Ah… É perigoso por ali…\p"
	.string "Eu estava cavando, sabe… quando a\n"
	.string "parede toda desabou…\p"
	.string "Acho que agora há uma caverna gigante\n"
	.string "embaixo…\p"
	.string "Mas deixei para lá, porque não deve\n"
	.string "haver FÓSSEIS…$"

