CeruleanCity_Mart_Frlg_MapScripts::
	.byte 0

CeruleanCity_Mart_EventScript_Youngster::
	msgbox CeruleanCity_Mart_Text_RepelWorksOnWeakMons, MSGBOX_NPC
	end

CeruleanCity_Mart_EventScript_Woman::
	msgbox CeruleanCity_Mart_Text_DoYouKnowAboutRareCandy, MSGBOX_NPC
	end

CeruleanCity_Mart_EventScript_Clerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart CeruleanCity_Mart_Items
	msgbox gText_PleaseComeAgain
	release
	end

	.align 2
CeruleanCity_Mart_Items::
	.2byte ITEM_POKE_BALL
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_POTION
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_AWAKENING
	.2byte ITEM_BURN_HEAL
	.2byte ITEM_ESCAPE_ROPE
	.2byte ITEM_REPEL
	.2byte ITEM_NONE
	release
	end

CeruleanCity_Mart_Text_RepelWorksOnWeakMons::
	.string "REPEL não espanta só insetos: funciona\n"
	.string "com POKéMON fracos também.\p"
	.string "Coloque o seu POKéMON mais forte à\n"
	.string "esquerda na LISTA.\p"
	.string "Quanto mais forte o primeiro, melhor o\n"
	.string "efeito do REPEL.$"

CeruleanCity_Mart_Text_DoYouKnowAboutRareCandy::
	.string "Conhece o RARE CANDY? Ele não é\n"
	.string "vendido em lojas.\p"
	.string "Acho que faz o POKéMON crescer de uma\n"
	.string "hora para outra.$"

