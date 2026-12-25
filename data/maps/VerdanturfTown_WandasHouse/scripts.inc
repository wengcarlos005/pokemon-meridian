VerdanturfTown_WandasHouse_MapScripts::
	.byte 0

VerdanturfTown_WandasHouse_EventScript_Wally::
	lock
	faceplayer
	goto_if_set FLAG_WALLY_SPEECH, VerdanturfTown_WandasHouse_EventScript_WallyShortSpeech
	msgbox VerdanturfTown_WandasHouse_Text_StrongerSpeech, MSGBOX_DEFAULT
	setflag FLAG_WALLY_SPEECH
	release
	end

VerdanturfTown_WandasHouse_EventScript_WallyShortSpeech::
	msgbox VerdanturfTown_WandasHouse_Text_StrongerSpeechShort, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_WandasHouse_EventScript_WallysUncle::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_WALLY_VICTORY_ROAD, VerdanturfTown_WandasHouse_EventScript_WallysUncleEverGrande
	goto_if_set FLAG_DEFEATED_LAVARIDGE_GYM, VerdanturfTown_WandasHouse_EventScript_WallysUncleSlippedOff
	msgbox VerdanturfTown_WandasHouse_Text_WallysNextDoor, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_WandasHouse_EventScript_WallysUncleSlippedOff::
	msgbox VerdanturfTown_WandasHouse_Text_WallySlippedOff, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_WandasHouse_EventScript_WallysUncleEverGrande::
	msgbox VerdanturfTown_WandasHouse_Text_WallyGoneThatFar, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_WandasHouse_EventScript_WandasBoyfriend::
	msgbox VerdanturfTown_WandasHouse_Text_CanSeeGirlfriendEveryDay, MSGBOX_NPC
	end

VerdanturfTown_WandasHouse_EventScript_Wanda::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_LAVARIDGE_GYM, VerdanturfTown_WandasHouse_EventScript_WandaDontWorry
	goto_if_set FLAG_DEFEATED_WALLY_MAUVILLE, VerdanturfTown_WandasHouse_EventScript_MeetWanda
	msgbox VerdanturfTown_WandasHouse_Text_DontWorryAboutWally, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_WandasHouse_EventScript_MeetWanda::
	msgbox VerdanturfTown_WandasHouse_Text_MeetWanda, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_WandasHouse_EventScript_WandaDontWorry::
	msgbox VerdanturfTown_WandasHouse_Text_DontWorryAboutWally, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_WandasHouse_EventScript_WallysAunt::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_WALLY_VICTORY_ROAD, VerdanturfTown_WandasHouse_EventScript_WallysAuntEverGrande
	goto_if_set FLAG_DEFEATED_LAVARIDGE_GYM, VerdanturfTown_WandasHouse_EventScript_WallysAuntAnythingHappened
	goto_if_set FLAG_RUSTURF_TUNNEL_OPENED, VerdanturfTown_WandasHouse_EventScript_WallysAuntTunnelOpen
	msgbox VerdanturfTown_WandasHouse_Text_DaughtersBoyfriendDriven, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_WandasHouse_EventScript_WallysAuntTunnelOpen::
	msgbox VerdanturfTown_WandasHouse_Text_DaughtersBoyfriendWasDigging, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_WandasHouse_EventScript_WallysAuntAnythingHappened::
	msgbox VerdanturfTown_WandasHouse_Text_IfAnythingHappenedToWally, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_WandasHouse_EventScript_WallysAuntEverGrande::
	msgbox VerdanturfTown_WandasHouse_Text_WallyWasInEverGrande, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_WandasHouse_Text_StrongerSpeech:
	.string "WALLY: Perdi para você, {PLAYER}, mas\n"
	.string "não estou mais triste.\p"
	.string "É que tenho um novo objetivo. Com meu\n"
	.string "RALTS, vou desafiar os GINÁSIOS\l"
	.string "POKéMON e ser um grande TREINADOR.\p"
	.string "Fique de olho, {PLAYER}. Vou ficar mais\n"
	.string "forte que você.\p"
	.string "Quando isso acontecer, vou desafiar\n"
	.string "você de novo.$"

VerdanturfTown_WandasHouse_Text_StrongerSpeechShort:
	.string "WALLY: Fique de olho, {PLAYER}. Vou ficar\n"
	.string "mais forte que você.\p"
	.string "Quando isso acontecer, vou desafiar\n"
	.string "você de novo.$"

VerdanturfTown_WandasHouse_Text_WallysNextDoor:
	.string "TIO: Oh! {PLAYER}! O WALLY está na casa\n"
	.string "ao lado.\p"
	.string "Mas, puxa, tenho que contar uma coisa.\p"
	.string "Esta natureza está fazendo maravilhas\n"
	.string "pela saúde do WALLY.\p"
	.string "Talvez não seja só o lugar. Podem ser os\n"
	.string "POKéMON que dão esperança ao menino.$"

VerdanturfTown_WandasHouse_Text_WallySlippedOff:
	.string "O WALLY foi embora… Saiu de fininho,\n"
	.string "sozinho…$"

VerdanturfTown_WandasHouse_Text_WallyGoneThatFar:
	.string "TIO: É mesmo? O WALLY foi tão longe\n"
	.string "assim, sozinho…\p"
	.string "Bem, tenho que reconhecer: é filho do\n"
	.string "meu irmão caçula.$"

VerdanturfTown_WandasHouse_Text_MeetWanda:
	.string "WANDA: Você é…? Ah, entendi!\p"
	.string "Você é {PLAYER}, de quem o WALLY me\n"
	.string "falou.\p"
	.string "Sou a prima do WALLY. Prazer!\p"
	.string "Acho que ele ficou bem mais animado e\n"
	.string "saudável desde que veio para cá.$"

VerdanturfTown_WandasHouse_Text_DontWorryAboutWally:
	.string "WANDA: Não se preocupe com o WALLY. Ele\n"
	.string "vai ficar bem.\p"
	.string "Conheço meu priminho, e ele tem POKéMON\n"
	.string "ao lado dele.$"

VerdanturfTown_WandasHouse_Text_CanSeeGirlfriendEveryDay:
	.string "Graças a você, posso ver minha namorada\n"
	.string "todo dia. Se estou feliz? Pode apostar!$"

VerdanturfTown_WandasHouse_Text_DaughtersBoyfriendDriven:
	.string "O namorado da minha filha é uma pessoa\n"
	.string "muito determinada e apaixonada.\p"
	.string "Vem cavando um túnel sem parar só para\n"
	.string "poder vê-la.\p"
	.string "Minha filha fica um pouco preocupada,\n"
	.string "então vai muito ao túnel.$"

VerdanturfTown_WandasHouse_Text_DaughtersBoyfriendWasDigging:
	.string "É incrível. O namorado da minha filha\n"
	.string "cavou o túnel à mão!\p"
	.string "É impressionante!$"

VerdanturfTown_WandasHouse_Text_IfAnythingHappenedToWally:
	.string "Se algo acontecesse ao WALLY, eu nunca\n"
	.string "mais conseguiria encarar os pais dele\l"
	.string "em PETALBURG…$"

VerdanturfTown_WandasHouse_Text_WallyWasInEverGrande:
	.string "O WALLY estava em EVER GRANDE?\p"
	.string "Os pais dele, em PETALBURG, ficariam\n"
	.string "espantados!$"

