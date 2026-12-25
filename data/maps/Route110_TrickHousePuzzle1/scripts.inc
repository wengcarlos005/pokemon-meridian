Route110_TrickHousePuzzle1_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, Route110_TrickHousePuzzle1_OnLoad
	.byte 0

Route110_TrickHousePuzzle1_OnLoad:
	goto_if_eq VAR_TRICK_HOUSE_PUZZLE_1_STATE, 2, Route110_TrickHousePuzzle1_EventScript_OpenDoor
	end

Route110_TrickHousePuzzle1_EventScript_OpenDoor::
	setmetatile 13, 1, METATILE_TrickHousePuzzle_Stairs_Down, FALSE
	end

Route110_TrickHousePuzzle1_EventScript_Scroll::
	lockall
	goto_if_eq VAR_TRICK_HOUSE_PUZZLE_1_STATE, 0, Route110_TrickHousePuzzle1_EventScript_FoundScroll
	goto Route110_TrickHousePuzzle_EventScript_ReadScrollAgain
	end

Route110_TrickHousePuzzle1_EventScript_FoundScroll::
	setvar VAR_TRICK_HOUSE_PUZZLE_1_STATE, 1
	goto Route110_TrickHousePuzzle_EventScript_FoundScroll
	end

Route110_TrickHousePuzzle1_EventScript_Sally::
	trainerbattle_single TRAINER_SALLY, Route110_TrickHousePuzzle1_Text_SallyIntro, Route110_TrickHousePuzzle1_Text_SallyDefeat
	msgbox Route110_TrickHousePuzzle1_Text_SallyPostBattle, MSGBOX_AUTOCLOSE
	end

Route110_TrickHousePuzzle1_EventScript_Eddie::
	trainerbattle_single TRAINER_EDDIE, Route110_TrickHousePuzzle1_Text_EddieIntro, Route110_TrickHousePuzzle1_Text_EddieDefeat
	msgbox Route110_TrickHousePuzzle1_Text_EddiePostBattle, MSGBOX_AUTOCLOSE
	end

Route110_TrickHousePuzzle1_EventScript_Robin::
	trainerbattle_single TRAINER_ROBIN, Route110_TrickHousePuzzle1_Text_RobinIntro, Route110_TrickHousePuzzle1_Text_RobinDefeat
	msgbox Route110_TrickHousePuzzle1_Text_RobinPostBattle, MSGBOX_AUTOCLOSE
	end

Route110_TrickHousePuzzle1_Text_WroteSecretCodeLockOpened::
	.string "{PLAYER} escreveu o código secreto na\n"
	.string "porta.\p"
	.string "“MESTRE DOS TRUQUES é fabuloso.” … … …\n"
	.string "… … … … …\p"
	.string "A tranca se abriu com um clique!$"

Route110_TrickHousePuzzle1_Text_SallyIntro:
	.string "Vou abrir caminho até a vitória com o\n"
	.string "CUT que acabamos de aprender!$"

Route110_TrickHousePuzzle1_Text_SallyDefeat:
	.string "Por que tanta seriedade?$"

Route110_TrickHousePuzzle1_Text_SallyPostBattle:
	.string "Nunca me canso de cortar tudo!$"

Route110_TrickHousePuzzle1_Text_EddieIntro:
	.string "Entrei nesta casa estranha sem querer…$"

Route110_TrickHousePuzzle1_Text_EddieDefeat:
	.string "E agora perdi…$"

Route110_TrickHousePuzzle1_Text_EddiePostBattle:
	.string "Me perdi, perdi a batalha e agora estou\n"
	.string "ainda mais perdido… Não consigo sair…$"

Route110_TrickHousePuzzle1_Text_RobinIntro:
	.string "Quem será o MESTRE DOS TRUQUES?$"

Route110_TrickHousePuzzle1_Text_RobinDefeat:
	.string "Perdi enquanto me perdia em\n"
	.string "pensamentos!$"

Route110_TrickHousePuzzle1_Text_RobinPostBattle:
	.string "Você é forte! Quem é você, afinal?$"

