ThreeIsland_Mart_Frlg_MapScripts::
	.byte 0

ThreeIsland_Mart_EventScript_Clerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart ThreeIsland_Mart_Items
	msgbox gText_PleaseComeAgain
	release
	end

	.align 2
ThreeIsland_Mart_Items::
	.2byte ITEM_ULTRA_BALL
	.2byte ITEM_HYPER_POTION
	.2byte ITEM_REVIVE
	.2byte ITEM_FULL_HEAL
	.2byte ITEM_ESCAPE_ROPE
	.2byte ITEM_MAX_REPEL
	.2byte ITEM_NONE
	release
	end

ThreeIsland_Mart_EventScript_Picnicker::
	msgbox ThreeIsland_Mart_Text_TrueThatCeldadonDeptStoreBigger, MSGBOX_NPC
	end

ThreeIsland_Mart_EventScript_BugCatcher::
	msgbox ThreeIsland_Mart_Text_PeopleHealWithBerriesFromForest, MSGBOX_NPC
	end

ThreeIsland_Mart_EventScript_Youngster::
	msgbox ThreeIsland_Mart_Text_BikersWereAboutToTrashMart, MSGBOX_NPC
	end

ThreeIsland_Mart_Text_TrueThatCeldadonDeptStoreBigger::
	.string "É verdade?\p"
	.string "A LOJA DE DEPARTAMENTOS de CELADON é\n"
	.string "muito maior que esta loja?$"

ThreeIsland_Mart_Text_PeopleHealWithBerriesFromForest::
	.string "Às vezes compro remédio aqui.\p"
	.string "Mas muita gente cura os POKéMON com\n"
	.string "FRUTAS da BERRY FOREST.\p"
	.string "Afinal, são de graça e nunca acabam.$"

ThreeIsland_Mart_Text_BikersWereAboutToTrashMart::
	.string "Aqueles MOTOQUEIROS iam quebrar este\n"
	.string "MERCADO POKéMON.\p"
	.string "Que bom que resolveram ir embora!$"

