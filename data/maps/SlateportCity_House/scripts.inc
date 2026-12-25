SlateportCity_House_MapScripts::
	.byte 0

SlateportCity_House_EventScript_PokefanM::
	msgbox SlateportCity_House_Text_NatureToDoWithStatGains, MSGBOX_NPC
	end

SlateportCity_House_EventScript_Girl::
	msgbox SlateportCity_House_Text_MustBeGoingToBattleTent, MSGBOX_NPC
	end

SlateportCity_House_Text_NatureToDoWithStatGains:
	.string "Meu POKéMON tem natureza HASTY.\p"
	.string "Tem mais VELOCIDADE que meus outros\n"
	.string "POKéMON.\p"
	.string "Talvez a natureza influencie o\n"
	.string "crescimento dos atributos.$"

SlateportCity_House_Text_MustBeGoingToBattleTent:
	.string "Você é TREINADOR, não é?\p"
	.string "Se veio a SLATEPORT CITY, deve estar\n"
	.string "indo à TENDA DE BATALHA.$"

