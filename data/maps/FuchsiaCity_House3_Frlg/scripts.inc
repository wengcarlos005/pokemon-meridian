FuchsiaCity_House3_Frlg_MapScripts::
	.byte 0

FuchsiaCity_House3_EventScript_MoveDeleter::
	lock
	faceplayer
	msgbox FuchsiaCity_House3_Text_WouldYouLikeToForgetMove, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, FuchsiaCity_House3_EventScript_ChooseMonForMoveDeleter
	goto FuchsiaCity_House3_EventScript_CancelForgetMove
	end

FuchsiaCity_House3_EventScript_ChooseMonForMoveDeleter::
	msgbox FuchsiaCity_House3_Text_WhichMonShouldForgetMove
	special ChoosePartyMon
	goto_if_ge VAR_0x8004, PARTY_SIZE, FuchsiaCity_House3_EventScript_CancelForgetMove
	special IsSelectedMonEgg
	goto_if_eq VAR_RESULT, TRUE, FuchsiaCity_House3_EventScript_CantForgetMoveEgg
	special GetNumMovesSelectedMonHas
	goto_if_eq VAR_RESULT, 1, FuchsiaCity_House3_EventScript_CantForgetOnlyMove
	msgbox FuchsiaCity_House3_Text_WhichMoveShouldBeForgotten
	fadescreen FADE_TO_BLACK
	special MoveDeleterChooseMoveToForget
	fadescreen FADE_FROM_BLACK
	goto_if_eq VAR_0x8005, MAX_MON_MOVES, FuchsiaCity_House3_EventScript_ChooseMonForMoveDeleter
	special BufferMoveDeleterNicknameAndMove
	msgbox FuchsiaCity_House3_Text_MonsMoveShouldBeForgotten, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, FuchsiaCity_House3_EventScript_ForgetMove
	goto FuchsiaCity_House3_EventScript_CancelForgetMove
	end

FuchsiaCity_House3_EventScript_ForgetMove::
	special MoveDeleterForgetMove
	playfanfare MUS_MOVE_DELETED
	waitfanfare
	msgbox FuchsiaCity_House3_Text_MonHasForgottenMoveCompletely
	release
	end

FuchsiaCity_House3_EventScript_CantForgetOnlyMove::
	special BufferMoveDeleterNicknameAndMove
	msgbox FuchsiaCity_House3_Text_MonOnlyKnowsOneMove
	release
	end

FuchsiaCity_House3_EventScript_CantForgetMoveEgg::
	msgbox FuchsiaCity_House3_Text_NoEggShouldKnowMoves
	release
	end

FuchsiaCity_House3_EventScript_CancelForgetMove::
	msgbox FuchsiaCity_House3_Text_ComeAgainToForgetOtherMoves
	release
	end

FuchsiaCity_House3_Text_WouldYouLikeToForgetMove::
	.string "Hã… Ah, sim, eu sou o APAGADOR DE\n"
	.string "GOLPES.\p"
	.string "Faço os POKéMON esquecerem golpes.\p"
	.string "Quer que eu faça isso?$"

FuchsiaCity_House3_Text_WhichMonShouldForgetMove::
	.string "Qual POKéMON deve esquecer um golpe?$"

FuchsiaCity_House3_Text_WhichMoveShouldBeForgotten::
	.string "Qual golpe deve ser esquecido?$"

FuchsiaCity_House3_Text_MonOnlyKnowsOneMove::
	.string "{STR_VAR_1} parece saber só um golpe…$"

FuchsiaCity_House3_Text_MonsMoveShouldBeForgotten::
	.string "Hm! O golpe {STR_VAR_2} de {STR_VAR_1}?\n"
	.string "É esse que devo apagar?$"

FuchsiaCity_House3_Text_MonHasForgottenMoveCompletely::
	.string "Funcionou perfeitamente!\p"
	.string "{STR_VAR_1} esqueceu {STR_VAR_2} por\n"
	.string "completo.$"

FuchsiaCity_House3_Text_ComeAgainToForgetOtherMoves::
	.string "Volte se houver outros golpes para\n"
	.string "esquecer.$"

FuchsiaCity_House3_Text_NoEggShouldKnowMoves::
	.string "O quê? Um OVO não sabe golpe nenhum.$"

