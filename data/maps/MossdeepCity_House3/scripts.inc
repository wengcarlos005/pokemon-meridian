MossdeepCity_House3_MapScripts::
	.byte 0

MossdeepCity_House3_EventScript_SuperRodFisherman::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_SUPER_ROD, MossdeepCity_House3_EventScript_ReceivedSuperRod
	msgbox MossdeepCity_House3_Text_YouWantSuperRod, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MossdeepCity_House3_EventScript_DeclineSuperRod
	msgbox MossdeepCity_House3_Text_SuperRodIsSuper, MSGBOX_DEFAULT
	giveitem ITEM_SUPER_ROD
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_SUPER_ROD
	msgbox MossdeepCity_House3_Text_TryDroppingRodInWater, MSGBOX_DEFAULT
	release
	end

MossdeepCity_House3_EventScript_ReceivedSuperRod::
	msgbox MossdeepCity_House3_Text_GoAfterSeafloorPokemon, MSGBOX_DEFAULT
	release
	end

MossdeepCity_House3_EventScript_DeclineSuperRod::
	msgbox MossdeepCity_House3_Text_DontYouLikeToFish, MSGBOX_DEFAULT
	release
	end

MossdeepCity_House3_Text_YouWantSuperRod:
	.string "Ei, TREINADOR! Uma SUPER ROD é mesmo\n"
	.string "super!\p"
	.string "Diga o que quiser, mas esta belezinha\n"
	.string "pega POKéMON do fundo do mar!\p"
	.string "O que acha? Você quer, não quer?$"

MossdeepCity_House3_Text_SuperRodIsSuper:
	.string "Pode apostar! Afinal, uma SUPER ROD é\n"
	.string "mesmo super!$"

MossdeepCity_House3_Text_TryDroppingRodInWater:
	.string "Se houver água, jogue a VARA e veja o\n"
	.string "que morde!$"

MossdeepCity_House3_Text_DontYouLikeToFish:
	.string "Hein? Não gosta de pescar?$"

MossdeepCity_House3_Text_GoAfterSeafloorPokemon:
	.string "Vá atrás dos POKéMON do fundo do mar\n"
	.string "com sua SUPER ROD.$"

