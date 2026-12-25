MossdeepCity_Mart_MapScripts::
	.byte 0

MossdeepCity_Mart_EventScript_Clerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart MossdeepCity_Mart_Pokemart
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
MossdeepCity_Mart_Pokemart:
	.2byte ITEM_ULTRA_BALL
	.2byte ITEM_NET_BALL
	.2byte ITEM_DIVE_BALL
	.2byte ITEM_HYPER_POTION
	.2byte ITEM_FULL_HEAL
	.2byte ITEM_REVIVE
	.2byte ITEM_MAX_REPEL
	.2byte ITEM_X_ATTACK
	.2byte ITEM_X_DEFENSE
	pokemartlistend

MossdeepCity_Mart_EventScript_Woman::
	msgbox MossdeepCity_Mart_Text_ReviveIsFantastic, MSGBOX_NPC
	end

MossdeepCity_Mart_EventScript_Boy::
	msgbox MossdeepCity_Mart_Text_MaxRepelLastsLongest, MSGBOX_NPC
	end

MossdeepCity_Mart_EventScript_Sailor::
	msgbox MossdeepCity_Mart_Text_NetAndDiveBallsRare, MSGBOX_NPC
	end

MossdeepCity_Mart_Text_ReviveIsFantastic:
	.string "REVIVE é fantástico!\p"
	.string "Dê a um POKéMON desmaiado, e ele se\n"
	.string "levanta.\p"
	.string "Mas cuidado: REVIVE não recupera os PP\n"
	.string "gastos.$"

MossdeepCity_Mart_Text_MaxRepelLastsLongest:
	.string "MAX REPEL afasta todos os POKéMON\n"
	.string "fracos.\p"
	.string "De todos os REPEL, é o que dura mais.$"

MossdeepCity_Mart_Text_NetAndDiveBallsRare:
	.string "NET BALL e DIVE BALL são POKé BOLAS\n"
	.string "raras, feitas só em MOSSDEEP.\p"
	.string "A NET BALL funciona bem com POKéMON\n"
	.string "INSETO e de ÁGUA.\p"
	.string "A DIVE BALL é a melhor para POKéMON do\n"
	.string "fundo do mar.$"

