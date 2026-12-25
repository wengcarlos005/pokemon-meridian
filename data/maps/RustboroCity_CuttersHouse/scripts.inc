RustboroCity_CuttersHouse_MapScripts::
	.byte 0

RustboroCity_CuttersHouse_EventScript_Cutter::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_HM_CUT, RustboroCity_CuttersHouse_EventScript_ExplainCut
	msgbox RustboroCity_CuttersHouse_Text_YouCanPutThisHMToGoodUse, MSGBOX_DEFAULT
	giveitem ITEM_HM_CUT
	setflag FLAG_RECEIVED_HM_CUT
	msgbox RustboroCity_CuttersHouse_Text_ExplainCut, MSGBOX_DEFAULT
	release
	end

RustboroCity_CuttersHouse_EventScript_ExplainCut::
	msgbox RustboroCity_CuttersHouse_Text_ExplainCut, MSGBOX_DEFAULT
	release
	end

RustboroCity_CuttersHouse_EventScript_Lass::
	msgbox RustboroCity_CuttersHouse_Text_DadHelpedClearLandOfTrees, MSGBOX_NPC
	end

RustboroCity_CuttersHouse_Text_YouCanPutThisHMToGoodUse:
	.string "Essa expressão determinada… Esse\n"
	.string "jeito ágil… E esses POKéMON bem\l"
	.string "treinados…\p"
	.string "Dá para ver que você é um TREINADOR\n"
	.string "habilidoso!\p"
	.string "Não, espere, não diga nada. Só de olhar\n"
	.string "eu sei.\p"
	.string "Com certeza você vai usar bem este HM.\p"
	.string "Sem modéstia nem vergonha. Vamos,\n"
	.string "pegue!$"

RustboroCity_CuttersHouse_Text_ExplainCut:
	.string "Esse HM se chama CUT.\p"
	.string "Golpes de HM podem ser usados pelos\n"
	.string "POKéMON fora de batalha.\p"
	.string "Um POKéMON que sabe CUT corta árvores\n"
	.string "finas, se o TREINADOR tiver a STONE\l"
	.string "BADGE.\p"
	.string "E um HM pode ser usado quantas vezes\n"
	.string "quiser.$"

RustboroCity_CuttersHouse_Text_DadHelpedClearLandOfTrees:
	.string "Meu pai ajudou quando aumentaram a\n"
	.string "cidade de RUSTBORO.\p"
	.string "Ele fez o POKéMON usar CUT para limpar\n"
	.string "as árvores do terreno.$"

