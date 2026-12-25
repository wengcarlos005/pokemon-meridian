Route110_TrickHousePuzzle6_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route110_TrickHousePuzzle6_OnTransition
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, Route110_TrickHousePuzzle6_OnWarp
	.byte 0

Route110_TrickHousePuzzle6_OnTransition:
	special RotatingGate_InitPuzzle
	end

Route110_TrickHousePuzzle6_OnWarp:
	map_script_2 VAR_TEMP_0, VAR_TEMP_0, Route110_TrickHousePuzzle6_EventScript_InitPuzzle
	.2byte 0

@ NOTE: This rotating gate puzzle makes use of VAR_TEMP_0 - VAR_TEMP_5
Route110_TrickHousePuzzle6_EventScript_InitPuzzle::
	special RotatingGate_InitPuzzleAndGraphics
	end

Route110_TrickHousePuzzle6_EventScript_Scroll::
	lockall
	goto_if_eq VAR_TRICK_HOUSE_PUZZLE_6_STATE, 0, Route110_TrickHousePuzzle6_EventScript_FoundScroll
	goto Route110_TrickHousePuzzle_EventScript_ReadScrollAgain
	end

Route110_TrickHousePuzzle6_EventScript_FoundScroll::
	setvar VAR_TRICK_HOUSE_PUZZLE_6_STATE, 1
	goto Route110_TrickHousePuzzle_EventScript_FoundScroll
	end

Route110_TrickHousePuzzle6_EventScript_Sophia::
	trainerbattle_single TRAINER_SOPHIA, Route110_TrickHousePuzzle6_Text_SophiaIntro, Route110_TrickHousePuzzle6_Text_SophiaDefeat
	msgbox Route110_TrickHousePuzzle6_Text_SophiaPostBattle, MSGBOX_AUTOCLOSE
	end

Route110_TrickHousePuzzle6_EventScript_Benny::
	trainerbattle_single TRAINER_BENNY, Route110_TrickHousePuzzle6_Text_BennyIntro, Route110_TrickHousePuzzle6_Text_BennyDefeat
	msgbox Route110_TrickHousePuzzle6_Text_BennyPostBattle, MSGBOX_AUTOCLOSE
	end

Route110_TrickHousePuzzle6_EventScript_Sebastian::
	trainerbattle_single TRAINER_SEBASTIAN, Route110_TrickHousePuzzle6_Text_SebastianIntro, Route110_TrickHousePuzzle6_Text_SebastianDefeat
	msgbox Route110_TrickHousePuzzle6_Text_SebastianPostBattle, MSGBOX_AUTOCLOSE
	end

Route110_TrickHousePuzzle6_Text_WroteSecretCodeLockOpened:
	.string "{PLAYER} escreveu o código secreto na\n"
	.string "porta.\p"
	.string "“MESTRE DOS TRUQUES é minha vida.” … …\n"
	.string "… … … … … …\p"
	.string "A tranca se abriu com um clique!$"

Route110_TrickHousePuzzle6_Text_SophiaIntro:
	.string "Quando soube de uma casa estranha,\n"
	.string "tive que vir ver.$"

Route110_TrickHousePuzzle6_Text_SophiaDefeat:
	.string "Descobri um TREINADOR durão!$"

Route110_TrickHousePuzzle6_Text_SophiaPostBattle:
	.string "Estou me divertindo muito por aqui.\p"
	.string "É um desafio que vale a pena repetir!$"

Route110_TrickHousePuzzle6_Text_BennyIntro:
	.string "Talvez meu POKéMON pássaro consiga\n"
	.string "voar por cima do muro…$"

Route110_TrickHousePuzzle6_Text_BennyDefeat:
	.string "Gwaaah! Estraguei tudo!$"

Route110_TrickHousePuzzle6_Text_BennyPostBattle:
	.string "Ehehehe… Acho que perdi porque tentei\n"
	.string "trapacear.$"

Route110_TrickHousePuzzle6_Text_SebastianIntro:
	.string "Estas portas giratórias estão me\n"
	.string "deixando tonta…$"

Route110_TrickHousePuzzle6_Text_SebastianDefeat:
	.string "Está tudo girando e girando. Não\n"
	.string "aguento mais…$"

Route110_TrickHousePuzzle6_Text_SebastianPostBattle:
	.string "Você nem parece afetado. Ou será que\n"
	.string "está disfarçando?$"

