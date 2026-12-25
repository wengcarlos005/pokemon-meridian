FiveIsland_MemorialPillar_Frlg_MapScripts::
	.byte 0

FiveIsland_MemorialPillar_EventScript_MemorialMan::
	lock
	goto_if_set FLAG_GOT_TM42_AT_MEMORIAL_PILLAR, FiveIsland_MemorialPillar_EventScript_AlreadyGotTM42
	goto_if_set FLAG_NO_ROOM_FOR_TM42_AT_MEMORIAL_PILLAR, FiveIsland_MemorialPillar_EventScript_ReturnedForTM42
	msgbox FiveIsland_MemorialPillar_Text_ScrubScrub
	closemessage
	applymovement LOCALID_MEMORIAL_MAN, Common_Movement_FacePlayer
	waitmovement 0
	delay 45
	msgbox FiveIsland_MemorialPillar_Text_YourMonsLookHealthy
	applymovement LOCALID_MEMORIAL_MAN, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox FiveIsland_MemorialPillar_Text_ThisIsWhereIBuriedMyOnix
	release
	end

FiveIsland_MemorialPillar_EventScript_AlreadyGotTM42::
	msgbox FiveIsland_MemorialPillar_Text_ScrubScrubTectonix
	release
	end

FiveIsland_MemorialPillar_EventScript_ReturnedForTM42::
	msgbox FiveIsland_MemorialPillar_Text_StillHaveThingAsMyThanks
	giveitem ITEM_TM42
	goto_if_eq VAR_RESULT, FALSE, FiveIsland_MemorialPillar_EventScript_NoRoomForTM42
	call FiveIsland_MemorialPillar_EventScript_ReceivedTM42
	release
	end

FiveIsland_MemorialPillar_EventScript_Memorial::
	lockall
	goto_if_set FLAG_GOT_TM42_AT_MEMORIAL_PILLAR, FiveIsland_MemorialPillar_EventScript_MemorialLemonadeAlreadyPlaced
	goto_if_set FLAG_NO_ROOM_FOR_TM42_AT_MEMORIAL_PILLAR, FiveIsland_MemorialPillar_EventScript_MemorialLemonadeAlreadyPlaced
	msgbox FiveIsland_MemorialPillar_Text_HereLiesTectonixLemonadeOffering
	checkitem ITEM_LEMONADE
	goto_if_eq VAR_RESULT, TRUE, FiveIsland_MemorialPillar_EventScript_AskPlaceLemonade
	releaseall
	end

FiveIsland_MemorialPillar_EventScript_AskPlaceLemonade::
	msgbox FiveIsland_MemorialPillar_Text_LeaveAnotherLemonadeOffering, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, FiveIsland_MemorialPillar_EventScript_PlaceLemonade
	releaseall
	end

FiveIsland_MemorialPillar_EventScript_PlaceLemonade::
	removeitem ITEM_LEMONADE
	msgbox FiveIsland_MemorialPillar_Text_PlacedCanOfLemonade
	closemessage
	applymovement LOCALID_MEMORIAL_MAN, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	delay 45
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	textcolor NPC_TEXT_COLOR_MALE
	msgbox FiveIsland_MemorialPillar_Text_ThankYouPleaseTakeThis
	giveitem ITEM_TM42
	goto_if_eq VAR_RESULT, FALSE, FiveIsland_MemorialPillar_EventScript_NoRoomForTM42
	call FiveIsland_MemorialPillar_EventScript_ReceivedTM42
	releaseall
	end

FiveIsland_MemorialPillar_EventScript_ReceivedTM42::
	msgbox FiveIsland_MemorialPillar_Text_BeGoodToYourMonsToo
	applymovement LOCALID_MEMORIAL_MAN, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	setflag FLAG_GOT_TM42_AT_MEMORIAL_PILLAR
	return

FiveIsland_MemorialPillar_EventScript_NoRoomForTM42::
	setflag FLAG_NO_ROOM_FOR_TM42_AT_MEMORIAL_PILLAR
	msgbox FiveIsland_MemorialPillar_Text_DontHaveRoomForIt
	releaseall
	end

FiveIsland_MemorialPillar_EventScript_MemorialLemonadeAlreadyPlaced::
	msgbox FiveIsland_MemorialPillar_Text_HereLiesTectonix
	releaseall
	end

FiveIsland_MemorialPillar_Text_MiloIntro::
	.string "Sou o mais velho dos IRMÃOS PÁSSARO.\p"
	.string "A melhor coisa dos pássaros… é o bico.$"

FiveIsland_MemorialPillar_Text_MiloDefeat::
	.string "Ui, que afiado!$"

FiveIsland_MemorialPillar_Text_MiloPostBattle::
	.string "Daqui dá para voar até FOUR ISLAND.$"

FiveIsland_MemorialPillar_Text_ChazIntro::
	.string "Sou o do meio dos IRMÃOS PÁSSARO.\p"
	.string "A melhor coisa dos pássaros… são as\n"
	.string "asas.$"

FiveIsland_MemorialPillar_Text_ChazDefeat::
	.string "Flap, flap!$"

FiveIsland_MemorialPillar_Text_ChazPostBattle::
	.string "Tinha um cara bem triste ali adiante.$"

FiveIsland_MemorialPillar_Text_HaroldIntro::
	.string "Sou o caçula dos IRMÃOS PÁSSARO.\p"
	.string "A melhor coisa dos pássaros… são as\n"
	.string "penas macias.$"

FiveIsland_MemorialPillar_Text_HaroldDefeat::
	.string "As penas são tão fofinhas… Dá até\n"
	.string "sono…$"

FiveIsland_MemorialPillar_Text_HaroldPostBattle::
	.string "Fico feliz quando os POKéMON pássaros\n"
	.string "pedem carinho…$"

FiveIsland_MemorialPillar_Text_ScrubScrub::
	.string "Esfrega, esfrega…$"

FiveIsland_MemorialPillar_Text_YourMonsLookHealthy::
	.string "Olá… Seus POKéMON parecem saudáveis…$"

FiveIsland_MemorialPillar_Text_ThisIsWhereIBuriedMyOnix::
	.string "Foi aqui que enterrei meu ONIX… O nome\n"
	.string "dele era TECTONIX…$"

FiveIsland_MemorialPillar_Text_HereLiesTectonixLemonadeOffering::
	.string "“Aqui jaz TECTONIX”, diz a pedra.\p"
	.string "Há uma LEMONADE como oferenda diante\n"
	.string "do túmulo.$"

FiveIsland_MemorialPillar_Text_LeaveAnotherLemonadeOffering::
	.string "Quer deixar outra LEMONADE como\n"
	.string "oferenda?$"

FiveIsland_MemorialPillar_Text_PlacedCanOfLemonade::
	.string "{PLAYER} colocou uma LEMONADE diante\n"
	.string "do túmulo.$"

FiveIsland_MemorialPillar_Text_ThankYouPleaseTakeThis::
	.string "O-obrigado…\p"
	.string "Era a bebida favorita do meu TECTONIX…\p"
	.string "Eu nem conheço você, mas esse gesto\n"
	.string "tão gentil…\p"
	.string "Me animou um pouco.\p"
	.string "Aceite isto como agradecimento, por\n"
	.string "favor.$"

FiveIsland_MemorialPillar_Text_BeGoodToYourMonsToo::
	.string "Cuide bem dos seus POKéMON também.$"

FiveIsland_MemorialPillar_Text_DontHaveRoomForIt::
	.string "Se não tem espaço, eu guardo para você\n"
	.string "até a próxima.$"

FiveIsland_MemorialPillar_Text_StillHaveThingAsMyThanks::
	.string "Ah, é você, daquela vez…\p"
	.string "Ainda tenho aquilo que eu queria lhe dar\n"
	.string "como agradecimento.$"

FiveIsland_MemorialPillar_Text_ScrubScrubTectonix::
	.string "Esfrega, esfrega…\p"
	.string "… … … TECTONIX…$"

FiveIsland_MemorialPillar_Text_HereLiesTectonix::
	.string "Pedras empilhadas com capricho formam\n"
	.string "um túmulo.\p"
	.string "“Aqui jaz TECTONIX”, diz uma delas.$"

