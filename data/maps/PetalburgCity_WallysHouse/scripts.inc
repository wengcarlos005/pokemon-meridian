PetalburgCity_WallysHouse_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, PetalburgCity_WallysHouse_OnFrame
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, PetalburgCity_WallysHouse_OnWarp
	.byte 0

PetalburgCity_WallysHouse_OnWarp:
	map_script_2 VAR_PETALBURG_CITY_STATE, 4, PetalburgCity_WallysHouse_EventScript_PlayerWallysDadFaceEachOther
	.2byte 0

PetalburgCity_WallysHouse_EventScript_PlayerWallysDadFaceEachOther::
	turnobject LOCALID_PLAYER, DIR_EAST
	turnobject LOCALID_WALLYS_HOUSE_WALLYS_DAD, DIR_WEST
	end

PetalburgCity_WallysHouse_OnFrame:
	map_script_2 VAR_PETALBURG_CITY_STATE, 4, PetalburgCity_WallysHouse_EventScript_GiveHMSurf
	.2byte 0

PetalburgCity_WallysHouse_EventScript_GiveHMSurf::
	lockall
	msgbox PetalburgCity_WallysHouse_Text_PleaseExcuseUs, MSGBOX_DEFAULT
	giveitem ITEM_HM_SURF
	setflag FLAG_RECEIVED_HM_SURF
	msgbox PetalburgCity_WallysHouse_Text_SurfGoAllSortsOfPlaces, MSGBOX_DEFAULT
	setvar VAR_PETALBURG_CITY_STATE, 5
	releaseall
	end

PetalburgCity_WallysHouse_EventScript_WallysDad::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_WALLY_VICTORY_ROAD, PetalburgCity_WallysHouse_EventScript_DefeatedWallyInVictoryRoad
	goto_if_set FLAG_RECEIVED_HM_SURF, PetalburgCity_WallysHouse_EventScript_ReceievedHMSurf
	goto_if_set FLAG_THANKED_FOR_PLAYING_WITH_WALLY, PetalburgCity_WallysHouse_EventScript_PlayedWithWally
	msgbox PetalburgCity_WallysHouse_Text_ThanksForPlayingWithWally, MSGBOX_DEFAULT
	setflag FLAG_THANKED_FOR_PLAYING_WITH_WALLY
	release
	end

PetalburgCity_WallysHouse_EventScript_ReceievedHMSurf::
	msgbox PetalburgCity_WallysHouse_Text_WallyIsComingHomeSoon, MSGBOX_DEFAULT
	release
	end

PetalburgCity_WallysHouse_EventScript_DefeatedWallyInVictoryRoad::
	msgbox PetalburgCity_WallysHouse_Text_YouMetWallyInEverGrandeCity, MSGBOX_DEFAULT
	release
	end

PetalburgCity_WallysHouse_EventScript_PlayedWithWally::
	msgbox PetalburgCity_WallysHouse_Text_WonderHowWallyIsDoing, MSGBOX_DEFAULT
	release
	end

PetalburgCity_WallysHouse_EventScript_WallysMom::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_HM_SURF, PetalburgCity_WallysHouse_EventScript_ReceivedHMSurf
	msgbox PetalburgCity_WallysHouse_Text_WallyWasReallyHappy, MSGBOX_DEFAULT
	release
	end

PetalburgCity_WallysHouse_EventScript_ReceivedHMSurf::
	msgbox PetalburgCity_WallysHouse_Text_WallyLeftWithoutTelling, MSGBOX_DEFAULT
	release
	end

PetalburgCity_WallysHouse_Text_ThanksForPlayingWithWally:
	.string "Você é… Ah, deve ser {PLAYER}, certo?\p"
	.string "Obrigado por brincar com o WALLY agora\n"
	.string "há pouco.\p"
	.string "Ele é frágil e doente desde bebê.\p"
	.string "Nós o mandamos passar um tempo com\n"
	.string "meus parentes em VERDANTURF TOWN.\p"
	.string "O ar lá é bem mais limpo que aqui.\p"
	.string "O quê? Onde está o WALLY? O nosso\n"
	.string "WALLY já foi.\p"
	.string "Aonde será que ele chegou?$"

PetalburgCity_WallysHouse_Text_WonderHowWallyIsDoing:
	.string "Como será que está o nosso WALLY?$"

PetalburgCity_WallysHouse_Text_PleaseExcuseUs:
	.string "{PLAYER}! Desculpe arrastar você até\n"
	.string "aqui deste jeito.\p"
	.string "Mas nosso WALLY ficou bem saudável\n"
	.string "desde que foi para VERDANTURF TOWN.\p"
	.string "Devemos tudo a você!\p"
	.string "Quando ele partiu, você o ajudou a\n"
	.string "pegar um POKéMON, certo?\p"
	.string "Acho que isso o deixou muito feliz.\p"
	.string "E não só o WALLY. Também me deixou\n"
	.string "feliz, como pai.\p"
	.string "Feliz por ele ter ganhado uma amizade\n"
	.string "tão boa.\p"
	.string "Não é suborno nem nada, mas eu queria\n"
	.string "muito que ficasse com isto.$"

PetalburgCity_WallysHouse_Text_SurfGoAllSortsOfPlaces:
	.string "Se seu POKéMON souber SURF, você vai\n"
	.string "poder ir a todo tipo de lugar.$"

PetalburgCity_WallysHouse_Text_WallyIsComingHomeSoon:
	.string "O WALLY volta logo para casa. Mal posso\n"
	.string "esperar.$"

PetalburgCity_WallysHouse_Text_YouMetWallyInEverGrandeCity:
	.string "Hein? Encontrou o WALLY em EVER GRANDE\n"
	.string "CITY?\p"
	.string "Ah, {PLAYER}, não diga bobagem.\p"
	.string "Ele pode ter melhorado, mas não\n"
	.string "conseguiria ir tão longe sozinho.$"

PetalburgCity_WallysHouse_Text_WallyWasReallyHappy:
	.string "O WALLY estava muito feliz quando\n"
	.string "contou que pegou um POKéMON.\p"
	.string "Fazia tempo que eu não o via sorrir\n"
	.string "assim.$"

PetalburgCity_WallysHouse_Text_WallyLeftWithoutTelling:
	.string "Não conte isto ao meu marido…\p"
	.string "Mas o WALLY saiu de VERDANTURF TOWN\n"
	.string "sem avisar ninguém.\p"
	.string "Sabe, ele é frágil, mas tem uma força de\n"
	.string "vontade surpreendente.\p"
	.string "Tenho certeza de que um dia ele volta\n"
	.string "são e salvo!$"

