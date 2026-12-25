Route111_WinstrateFamilysHouse_MapScripts::
	.byte 0

Route111_WinstrateFamilysHouse_EventScript_Victor::
	lock
	faceplayer
	setvar VAR_0x8008, LOCALID_WINSTRATE_HOUSE_VICTOR
	msgbox Route111_WinstrateFamilysHouse_Text_MySonIsStrongerThanYou, MSGBOX_DEFAULT
	goto Route111_WinstrateFamilysHouse_EventScript_FaceOriginalDirection
	end

Route111_WinstrateFamilysHouse_EventScript_Victoria::
	lock
	faceplayer
	setvar VAR_0x8008, LOCALID_WINSTRATE_HOUSE_VICTORIA
	goto_if_set FLAG_RECEIVED_MACHO_BRACE, Route111_WinstrateFamilysHouse_EventScript_ReceivedMachoBrace
	msgbox Route111_WinstrateFamilysHouse_Text_LikeYouToHaveMachoBrace, MSGBOX_DEFAULT
	giveitem ITEM_MACHO_BRACE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_MACHO_BRACE
	goto Route111_WinstrateFamilysHouse_EventScript_FaceOriginalDirection
	end

Route111_WinstrateFamilysHouse_EventScript_ReceivedMachoBrace::
	msgbox Route111_WinstrateFamilysHouse_Text_PassionateAboutBattles, MSGBOX_DEFAULT
	goto Route111_WinstrateFamilysHouse_EventScript_FaceOriginalDirection
	end

Route111_WinstrateFamilysHouse_EventScript_Vivi::
	lock
	faceplayer
	setvar VAR_0x8008, LOCALID_WINSTRATE_HOUSE_VIVI
	msgbox Route111_WinstrateFamilysHouse_Text_StrongerFamilyMembers, MSGBOX_DEFAULT
	goto Route111_WinstrateFamilysHouse_EventScript_FaceOriginalDirection
	end

Route111_WinstrateFamilysHouse_EventScript_Vicky::
	lock
	faceplayer
	setvar VAR_0x8008, LOCALID_WINSTRATE_HOUSE_VICKY
	goto_if_set FLAG_TEMP_4, Route111_WinstrateFamilysHouse_EventScript_AlreadySpokenTo
	msgbox Route111_WinstrateFamilysHouse_Text_GrandsonStrong, MSGBOX_DEFAULT
	setflag FLAG_TEMP_4
	goto Route111_WinstrateFamilysHouse_EventScript_FaceOriginalDirection
	end

Route111_WinstrateFamilysHouse_EventScript_AlreadySpokenTo::
	msgbox Route111_WinstrateFamilysHouse_Text_GrandsonStrongShort, MSGBOX_DEFAULT
	goto Route111_WinstrateFamilysHouse_EventScript_FaceOriginalDirection
	end

Route111_WinstrateFamilysHouse_EventScript_FaceOriginalDirection::
	closemessage
	applymovement VAR_0x8008, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

Route111_WinstrateFamilysHouse_Text_MySonIsStrongerThanYou:
	.string "Nunca vi um TREINADOR usar os POKéMON\n"
	.string "com tanta maestria.\p"
	.string "Mas devo dizer: meu filho é mais forte\n"
	.string "que você.\p"
	.string "Ele até desafiou a LIGA POKéMON, fique\n"
	.string "sabendo.$"

Route111_WinstrateFamilysHouse_Text_LikeYouToHaveMachoBrace:
	.string "Usamos este MACHO BRACE para\n"
	.string "fortalecer melhor os POKéMON no treino.\p"
	.string "Você venceu todos nós, então talvez\n"
	.string "nem precise, mas gostaríamos que\l"
	.string "ficasse com ele.$"

Route111_WinstrateFamilysHouse_Text_PassionateAboutBattles:
	.string "Quando o assunto é batalha POKéMON,\n"
	.string "somos bem apaixonados.$"

Route111_WinstrateFamilysHouse_Text_StrongerFamilyMembers:
	.string "A mamãe é mais forte que o papai.\p"
	.string "Eu sou mais forte que a mamãe.\p"
	.string "E a vovó é mais forte que eu!\p"
	.string "Mas meu irmão mais velho é ainda mais\n"
	.string "forte que a vovó.$"

Route111_WinstrateFamilysHouse_Text_GrandsonStrong:
	.string "Não há dúvida de que você é forte.\p"
	.string "Mas, se lutasse com meu neto, acabaria\n"
	.string "chorando de frustração.\p"
	.string "Ele é muito mais forte que qualquer\n"
	.string "TREINADOR que nossa família conhece.\p"
	.string "Já deve estar desafiando o CAMPEÃO da\n"
	.string "LIGA POKéMON.\p"
	.string "Do jeito que ele é, talvez já seja o\n"
	.string "CAMPEÃO!$"

Route111_WinstrateFamilysHouse_Text_GrandsonStrongShort:
	.string "Meu neto já deve estar desafiando o\n"
	.string "CAMPEÃO da LIGA POKéMON.\p"
	.string "Do jeito que ele é, talvez já seja o\n"
	.string "CAMPEÃO!$"

