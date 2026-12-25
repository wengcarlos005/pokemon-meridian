MtPyre_6F_MapScripts::
	.byte 0

MtPyre_6F_EventScript_Valerie::
	trainerbattle_single TRAINER_VALERIE_1, MtPyre_6F_Text_ValerieIntro, MtPyre_6F_Text_ValerieDefeat, MtPyre_6F_EventScript_RegisterValerie
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, MtPyre_6F_EventScript_RematchValerie
	msgbox MtPyre_6F_Text_ValeriePostBattle, MSGBOX_DEFAULT
	release
	end

MtPyre_6F_EventScript_RegisterValerie::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox MtPyre_6F_Text_ValerieRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_VALERIE_1
	release
	end

MtPyre_6F_EventScript_RematchValerie::
	trainerbattle_rematch TRAINER_VALERIE_1, MtPyre_6F_Text_ValerieRematchIntro, MtPyre_6F_Text_ValerieRematchDefeat
	msgbox MtPyre_6F_Text_ValeriePostRematch, MSGBOX_AUTOCLOSE
	end

MtPyre_6F_EventScript_Cedric::
	trainerbattle_single TRAINER_CEDRIC, MtPyre_6F_Text_CedricIntro, MtPyre_6F_Text_CedricDefeat
	msgbox MtPyre_6F_Text_CedricPostBattle, MSGBOX_AUTOCLOSE
	end

MtPyre_6F_Text_ValerieIntro:
	.string "Quando estou aqui… um poder curioso\n"
	.string "flui em mim…$"

MtPyre_6F_Text_ValerieDefeat:
	.string "O poder está se esvaindo…$"

MtPyre_6F_Text_ValeriePostBattle:
	.string "Talvez o poder venha dos espíritos dos\n"
	.string "POKéMON que dormem inquietos aqui…$"

MtPyre_6F_Text_ValerieRegister:
	.string "Fufufu… Perdi, mas… tenho uma pequena\n"
	.string "habilidade…\p"
	.string "Sem nem tocar no seu POKéNAV… Hiyah!$"

MtPyre_6F_Text_ValerieRematchIntro:
	.string "Atrás de você… O que é aquilo…$"

MtPyre_6F_Text_ValerieRematchDefeat:
	.string "Algo sumiu aos poucos…$"

MtPyre_6F_Text_ValeriePostRematch:
	.string "Os POKéMON que descansam aqui… Às\n"
	.string "vezes eles brincam…$"

MtPyre_6F_Text_CedricIntro:
	.string "Está sem rumo? Não tema, pois eu estou\n"
	.string "aqui!$"

MtPyre_6F_Text_CedricDefeat:
	.string "Você não estava perdido?$"

MtPyre_6F_Text_CedricPostBattle:
	.string "Achei que um TREINADOR perdido estaria\n"
	.string "em pânico e seria fácil de vencer.\p"
	.string "É golpe baixo, e não vou tentar de novo…$"

