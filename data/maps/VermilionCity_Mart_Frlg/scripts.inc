VermilionCity_Mart_Frlg_MapScripts::
	.byte 0

VermilionCity_Mart_EventScript_CooltrainerF::
	msgbox VermilionCity_Mart_Text_MonsGoodOrBadDependingOnTrainer, MSGBOX_NPC
	end

VermilionCity_Mart_EventScript_BaldingMan::
	msgbox VermilionCity_Mart_Text_TeamRocketAreWickedPeople, MSGBOX_NPC
	end

VermilionCity_Mart_EventScript_Clerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart VermilionCity_Mart_Items
	msgbox gText_PleaseComeAgain
	release
	end

	.align 2
VermilionCity_Mart_Items::
	.2byte ITEM_POKE_BALL
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_AWAKENING
	.2byte ITEM_ICE_HEAL
	.2byte ITEM_REPEL
	.2byte ITEM_NONE
	release
	end

VermilionCity_Mart_Text_TeamRocketAreWickedPeople::
	.string "Existe gente má, que usa POKéMON para\n"
	.string "cometer crimes.\p"
	.string "A EQUIPE ROCKET, por exemplo,\n"
	.string "contrabandeia POKéMON raros.\p"
	.string "E abandona os que considera\n"
	.string "impopulares ou inúteis.\p"
	.string "É esse tipo de gente horrível que eles\n"
	.string "são.$"

VermilionCity_Mart_Text_MonsGoodOrBadDependingOnTrainer::
	.string "Acho que os POKéMON podem ser bons ou\n"
	.string "maus. Depende do TREINADOR.$"

