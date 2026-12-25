MauvilleCity_House1_MapScripts::
	.byte 0

MauvilleCity_House1_EventScript_RockSmashDude::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_HM_ROCK_SMASH, MauvilleCity_House1_EventScript_ReceivedRockSmash
	msgbox MauvilleCity_House1_Text_ImRockSmashDudeTakeThis, MSGBOX_DEFAULT
	giveitem ITEM_HM_ROCK_SMASH
	setflag FLAG_RECEIVED_HM_ROCK_SMASH
	setflag FLAG_HIDE_ROUTE_111_ROCK_SMASH_TIP_GUY
	msgbox MauvilleCity_House1_Text_ExplainRockSmash, MSGBOX_DEFAULT
	release
	end

MauvilleCity_House1_EventScript_ReceivedRockSmash::
	msgbox MauvilleCity_House1_Text_MonCanFlyOutOfSmashedRock, MSGBOX_DEFAULT
	release
	end

MauvilleCity_House1_Text_ImRockSmashDudeTakeThis:
	.string "Uhul!\p"
	.string "Dizem que sou o CARA DO ROCK SMASH, mas\n"
	.string "acho isso meio rebaixado.\p"
	.string "Mereço um pouco mais de respeito, tipo o\n"
	.string "MESTRE DO ROCK SMASH.\p"
	.string "Uhul!\p"
	.string "Enfim, seus POKéMON parecem bem\n"
	.string "fortes.\p"
	.string "Gostei! Tome este HM!$"

MauvilleCity_House1_Text_ExplainRockSmash:
	.string "Esse HM contém ROCK SMASH.\p"
	.string "Se achar pedras grandes bloqueando o\n"
	.string "caminho…\p"
	.string "É só usar esse golpe e arrebentar tudo!\p"
	.string "Sim, senhor! Quebre as pedras! Uhul!$"

MauvilleCity_House1_Text_MonCanFlyOutOfSmashedRock:
	.string "Ah, sim: ao quebrar uma pedra, pode pular\n"
	.string "um POKéMON de trás dela.\p"
	.string "Uhul!$"

