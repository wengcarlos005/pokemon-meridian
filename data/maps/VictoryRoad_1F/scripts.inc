VictoryRoad_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, VictoryRoad_1F_OnTransition
	.byte 0

VictoryRoad_1F_OnTransition:
	call_if_eq VAR_VICTORY_ROAD_1F_STATE, 1, VictoryRoad_1F_EventScript_SetEntranceWallyPos1
	call_if_eq VAR_VICTORY_ROAD_1F_STATE, 2, VictoryRoad_1F_EventScript_SetEntranceWallyPos2
	end

VictoryRoad_1F_EventScript_SetEntranceWallyPos1::
	setobjectxyperm LOCALID_VICTORY_ROAD_ENTRANCE_WALLY, 2, 24
	setobjectmovementtype LOCALID_VICTORY_ROAD_ENTRANCE_WALLY, MOVEMENT_TYPE_FACE_DOWN
	return

VictoryRoad_1F_EventScript_SetEntranceWallyPos2::
	setobjectxyperm LOCALID_VICTORY_ROAD_ENTRANCE_WALLY, 3, 24
	setobjectmovementtype LOCALID_VICTORY_ROAD_ENTRANCE_WALLY, MOVEMENT_TYPE_FACE_DOWN
	return

VictoryRoad_1F_EventScript_WallyBattleTrigger1::
	lockall
	setvar VAR_0x8008, 1
	addobject LOCALID_VICTORY_ROAD_ENTRANCE_WALLY
	applymovement LOCALID_VICTORY_ROAD_ENTRANCE_WALLY, VictoryRoad_1F_Movement_WallyApproachPlayer1
	waitmovement 0
	goto VictoryRoad_1F_EventScript_WallyEntranceBattle
	end

VictoryRoad_1F_EventScript_WallyBattleTrigger2::
	lockall
	setvar VAR_0x8008, 2
	addobject LOCALID_VICTORY_ROAD_ENTRANCE_WALLY
	applymovement LOCALID_VICTORY_ROAD_ENTRANCE_WALLY, VictoryRoad_1F_Movement_WallyApproachPlayer2
	waitmovement 0
	goto VictoryRoad_1F_EventScript_WallyEntranceBattle
	end

VictoryRoad_1F_EventScript_WallyEntranceBattle::
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox VictoryRoad_1F_Text_WallyNotGoingToLoseAnymore, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_WALLY_VR_1, VictoryRoad_1F_Text_WallyEntranceDefeat
	msgbox VictoryRoad_1F_Text_WallyPostEntranceBattle, MSGBOX_DEFAULT
	clearflag FLAG_HIDE_VICTORY_ROAD_ENTRANCE_WALLY
	copyobjectxytoperm LOCALID_VICTORY_ROAD_ENTRANCE_WALLY
	setflag FLAG_DEFEATED_WALLY_VICTORY_ROAD
	copyvar VAR_VICTORY_ROAD_1F_STATE, VAR_0x8008
	releaseall
	end

VictoryRoad_1F_Movement_WallyApproachPlayer1:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_up
	step_end

VictoryRoad_1F_Movement_WallyApproachPlayer2:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_up
	step_end

@ This Wally appears near the entrance once his battle is triggered and remains there until the Hall of Fame is entered
VictoryRoad_1F_EventScript_EntranceWally::
	msgbox VictoryRoad_1F_Text_WallyPostEntranceBattle, MSGBOX_NPC
	end

@ This Wally appears and remains at the exit after the Hall of Fame is entered
VictoryRoad_1F_EventScript_ExitWally::
	trainerbattle_single TRAINER_WALLY_VR_2, VictoryRoad_1F_Text_WallyIntro, VictoryRoad_1F_Text_WallyDefeat
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, VictoryRoad_1F_EventScript_RematchWally
	msgbox VictoryRoad_1F_Text_WallyPostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_1F_EventScript_RematchWally::
	trainerbattle_rematch TRAINER_WALLY_VR_2, VictoryRoad_1F_Text_WallyIntro, VictoryRoad_1F_Text_WallyDefeat
	msgbox VictoryRoad_1F_Text_WallyPostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_1F_EventScript_Edgar::
	trainerbattle_single TRAINER_EDGAR, VictoryRoad_1F_Text_EdgarIntro, VictoryRoad_1F_Text_EdgarDefeat
	msgbox VictoryRoad_1F_Text_EdgarPostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_1F_EventScript_Albert::
	trainerbattle_single TRAINER_ALBERT, VictoryRoad_1F_Text_AlbertIntro, VictoryRoad_1F_Text_AlbertDefeat
	msgbox VictoryRoad_1F_Text_AlbertPostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_1F_EventScript_Hope::
	trainerbattle_single TRAINER_HOPE, VictoryRoad_1F_Text_HopeIntro, VictoryRoad_1F_Text_HopeDefeat
	msgbox VictoryRoad_1F_Text_HopePostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_1F_EventScript_Quincy::
	trainerbattle_single TRAINER_QUINCY, VictoryRoad_1F_Text_QuincyIntro, VictoryRoad_1F_Text_QuincyDefeat
	msgbox VictoryRoad_1F_Text_QuincyPostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_1F_EventScript_Katelynn::
	trainerbattle_single TRAINER_KATELYNN, VictoryRoad_1F_Text_KatelynnIntro, VictoryRoad_1F_Text_KatelynnDefeat
	msgbox VictoryRoad_1F_Text_KatelynnPostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_1F_Text_WallyNotGoingToLoseAnymore:
	.string "WALLY: Oi! {PLAYER}!\p"
	.string "Aposto que é uma surpresa me ver aqui!\p"
	.string "Cheguei até aqui, e é tudo graças a\n"
	.string "você!\p"
	.string "{PLAYER}, perder para você naquela vez\n"
	.string "me fez mais forte!\p"
	.string "Mas não vou mais perder!\p"
	.string "Vou vencer! Pelos POKéMON que me deram\n"
	.string "coragem e força!\p"
	.string "Certo… Lá vou eu!$"

VictoryRoad_1F_Text_WallyEntranceDefeat:
	.string "Uau! {PLAYER}, você é mesmo forte!$"

VictoryRoad_1F_Text_WallyPostEntranceBattle:
	.string "WALLY: Não consegui vencer hoje,\n"
	.string "{PLAYER}, mas um dia desses eu alcanço\l"
	.string "você!$"

VictoryRoad_1F_Text_WallyIntro:
	.string "WALLY: Oi! {PLAYER}!\p"
	.string "Fiquei mais forte desde a última vez! Eu\n"
	.string "queria mostrar a você, {PLAYER}!\p"
	.string "Certo… Lá vou eu!$"

VictoryRoad_1F_Text_WallyDefeat:
	.string "Uau! {PLAYER}, você é mesmo forte!$"

VictoryRoad_1F_Text_WallyPostBattle:
	.string "WALLY: Também não consegui desta vez…\n"
	.string "Mas um dia desses, {PLAYER}, eu alcanço\l"
	.string "você…\p"
	.string "E desafio a LIGA POKéMON!$"

VictoryRoad_1F_Text_EdgarIntro:
	.string "Já cheguei até aqui umas vezes, mas a\n"
	.string "reta final é tão longa…$"

VictoryRoad_1F_Text_EdgarDefeat:
	.string "Meu sonho acaba aqui de novo…$"

VictoryRoad_1F_Text_EdgarPostBattle:
	.string "Você chegou até aqui. Mantenha o ritmo\n"
	.string "e seja CAMPEÃO! Se alguém consegue, é\l"
	.string "você!$"

VictoryRoad_1F_Text_AlbertIntro:
	.string "Não vim até aqui para perder agora. Essa\n"
	.string "possibilidade não existe!$"

VictoryRoad_1F_Text_AlbertDefeat:
	.string "Impossível… Eu perdi?$"

VictoryRoad_1F_Text_AlbertPostBattle:
	.string "Perdi aqui…\p"
	.string "Quer dizer que não tenho o que é\n"
	.string "preciso para ser CAMPEÃO…$"

VictoryRoad_1F_Text_HopeIntro:
	.string "Esta estrada dura e sem fim faz jus ao\n"
	.string "nome VICTORY, vitória.$"

VictoryRoad_1F_Text_HopeDefeat:
	.string "Seu estilo de batalha é fantástico…$"

VictoryRoad_1F_Text_HopePostBattle:
	.string "Você parece ter potencial para ser\n"
	.string "CAMPEÃO.$"

VictoryRoad_1F_Text_QuincyIntro:
	.string "O que é a VICTORY ROAD? Eu conto se\n"
	.string "você vencer!$"

VictoryRoad_1F_Text_QuincyDefeat:
	.string "Certo! Muito bem!$"

VictoryRoad_1F_Text_QuincyPostBattle:
	.string "Atravessar este lugar em segurança é o\n"
	.string "teste final de quem quer ser CAMPEÃO\l"
	.string "POKéMON.\p"
	.string "Por isso se chama VICTORY ROAD, a\n"
	.string "estrada da vitória.$"

VictoryRoad_1F_Text_KatelynnIntro:
	.string "Não tenho nada a dizer a quem chegou\n"
	.string "até aqui. Venha!$"

VictoryRoad_1F_Text_KatelynnDefeat:
	.string "Que vergonha…$"

VictoryRoad_1F_Text_KatelynnPostBattle:
	.string "Humpf, pode seguir. Eu nem ligo.$"
