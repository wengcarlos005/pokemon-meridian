Route1_Frlg_MapScripts::
	.byte 0

Route1_EventScript_MartClerk::
	lock
	faceplayer
	goto_if_set FLAG_GOT_POTION_ON_ROUTE_1, Route1_EventScript_AlreadyGotPotion
	msgbox Route1_Text_WorkAtPokeMartTakeSample
	textcolor NPC_TEXT_COLOR_NEUTRAL
	checkitemspace ITEM_POTION
	goto_if_eq VAR_RESULT, FALSE, EventScript_BagIsFull
	bufferitemname STR_VAR_2, ITEM_POTION
	playfanfare MUS_LEVEL_UP
	message gText_ObtainedTheItem
	waitmessage
	waitfanfare
	additem ITEM_POTION
	msgbox Route1_Text_PutPotionAway
	call EventScript_RestorePrevTextColor
	setflag FLAG_GOT_POTION_ON_ROUTE_1
	release
	end

Route1_EventScript_AlreadyGotPotion::
	msgbox Route1_Text_ComeSeeUsIfYouNeedPokeBalls
	release
	end

Route1_EventScript_Boy::
	msgbox Route1_Text_CanJumpFromLedges, MSGBOX_NPC
	end

Route1_EventScript_RouteSign::
	msgbox Route1_Text_RouteSign, MSGBOX_SIGN
	end

Route1_Text_WorkAtPokeMartTakeSample::
	.string "Oi! Eu trabalho numa LOJA POKéMON.\p"
	.string "É uma rede prática que vende todo tipo\n"
	.string "de item.\p"
	.string "Venha nos visitar em VIRIDIAN CITY.\p"
	.string "Já sei, vou dar uma amostra grátis. Aqui\n"
	.string "está!$"

Route1_Text_ComeSeeUsIfYouNeedPokeBalls::
	.string "Passe na loja se precisar de POKé BALLS\n"
	.string "para capturar POKéMON.$"

Route1_Text_PutPotionAway::
	.string "{PLAYER} guardou a POTION no bolso\n"
	.string "ITENS da BOLSA.$"

Route1_Text_CanJumpFromLedges::
	.string "Está vendo esses barrancos na\n"
	.string "estrada?\p"
	.string "Dá um pouco de medo, mas você pode\n"
	.string "pular deles.\p"
	.string "Assim dá para voltar mais rápido a\n"
	.string "PALLET TOWN.$"

Route1_Text_RouteSign::
	.string "ROTA 1 PALLET TOWN - VIRIDIAN CITY$"

