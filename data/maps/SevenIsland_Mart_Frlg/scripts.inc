SevenIsland_Mart_Frlg_MapScripts::
	.byte 0

SevenIsland_Mart_EventScript_Clerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart SevenIsland_Mart_Items
	msgbox gText_PleaseComeAgain
	release
	end

	.align 2
SevenIsland_Mart_Items::
	.2byte ITEM_ULTRA_BALL
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_FULL_RESTORE
	.2byte ITEM_MAX_POTION
	.2byte ITEM_HYPER_POTION
	.2byte ITEM_REVIVE
	.2byte ITEM_FULL_HEAL
	.2byte ITEM_ESCAPE_ROPE
	.2byte ITEM_MAX_REPEL
	.2byte ITEM_NONE
	release
	end

SevenIsland_Mart_EventScript_Lass::
	msgbox SevenIsland_Mart_Text_MonHavePersonalitiesOfTheirOwn, MSGBOX_NPC
	end

SevenIsland_Mart_EventScript_Hiker::
	msgbox SevenIsland_Mart_Text_PreparationsCompleteForRuins, MSGBOX_NPC
	end

SevenIsland_Mart_EventScript_Fisher::
	msgbox SevenIsland_Mart_Text_NeedToFishOnSevenIsland, MSGBOX_NPC
	end

SevenIsland_Mart_Text_MonHavePersonalitiesOfTheirOwn::
	.string "POKéMON têm personalidade, igual às\n"
	.string "pessoas.\p"
	.string "Meu PIKACHU tem natureza HASTY, então\n"
	.string "ficou bem veloz.$"

SevenIsland_Mart_Text_PreparationsCompleteForRuins::
	.string "Pronto, terminei os preparativos para\n"
	.string "explorar as RUÍNAS.$"

SevenIsland_Mart_Text_NeedToFishOnSevenIsland::
	.string "Preciso pescar em SEVEN ISLAND.\p"
	.string "Aí completo meu passeio de pesca pelas\n"
	.string "SEVII ISLANDS.\p"
	.string "Mas antes é melhor comprar umas POKé\n"
	.string "BOLAS.$"

