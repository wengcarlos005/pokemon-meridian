VerdanturfTown_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, VerdanturfTown_OnTransition
	.byte 0

VerdanturfTown_OnTransition:
	setflag FLAG_VISITED_VERDANTURF_TOWN
	setvar VAR_CONTEST_HALL_STATE, 0
	end

VerdanturfTown_EventScript_Twin::
	lock
	faceplayer
	goto_if_set FLAG_RUSTURF_TUNNEL_OPENED, VerdanturfTown_EventScript_TwinTunnelOpen
	msgbox VerdanturfTown_Text_ManTryingToDigTunnel, MSGBOX_DEFAULT
	applymovement LOCALID_VERDANTURF_TWIN, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

VerdanturfTown_EventScript_TwinTunnelOpen::
	msgbox VerdanturfTown_Text_ManDugTunnelForLove, MSGBOX_DEFAULT
	applymovement LOCALID_VERDANTURF_TWIN, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

VerdanturfTown_EventScript_Man::
	msgbox VerdanturfTown_Text_AirCleanHere, MSGBOX_NPC
	end

VerdanturfTown_EventScript_Camper::
	msgbox VerdanturfTown_Text_MakeBattleTentDebut, MSGBOX_NPC
	end

VerdanturfTown_EventScript_Boy::
	lock
	faceplayer
	goto_if_set FLAG_RUSTURF_TUNNEL_OPENED, VerdanturfTown_EventScript_BoyTunnelOpen
	msgbox VerdanturfTown_Text_GuyTryingToBustThroughCave, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_EventScript_BoyTunnelOpen::
	msgbox VerdanturfTown_Text_EasyToGetToRustboroNow, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_EventScript_TownSign::
	msgbox VerdanturfTown_Text_TownSign, MSGBOX_SIGN
	end

VerdanturfTown_EventScript_WandasHouseSign::
	msgbox VerdanturfTown_Text_WandasHouse, MSGBOX_SIGN
	end

VerdanturfTown_EventScript_BattleTentSign::
	msgbox VerdanturfTown_Text_BattleTentSign, MSGBOX_SIGN
	end

VerdanturfTown_EventScript_RusturfTunnelSign::
	msgbox VerdanturfTown_Text_RusturfTunnelSign, MSGBOX_SIGN
	end

VerdanturfTown_Text_ManTryingToDigTunnel:
	.string "Meu papai me contou.\p"
	.string "Ele diz que este túnel é cheio de\n"
	.string "POKéMON tímidos.\p"
	.string "Eles se assustam com barulho e fazem um\n"
	.string "alvoroço.\p"
	.string "Então tiveram que parar a grande obra\n"
	.string "do túnel.\p"
	.string "Mas tem um homem que está tentando\n"
	.string "cavar tudo sozinho!$"

VerdanturfTown_Text_ManDugTunnelForLove:
	.string "Um homem cavou um túnel pela mulher que\n"
	.string "amava.\p"
	.string "Não entendo muito bem, mas tudo certo!$"

VerdanturfTown_Text_AirCleanHere:
	.string "Do jeito que o vento sopra, a cinza\n"
	.string "vulcânica nunca vem para cá.\p"
	.string "O ar daqui é limpo e delicioso. Morar aqui\n"
	.string "deve fazer maravilhas até por gente\l"
	.string "frágil e doente.$"

VerdanturfTown_Text_MakeBattleTentDebut:
	.string "Eu e meu POKéMON estamos numa ótima\n"
	.string "sequência de vitórias.\p"
	.string "Então resolvi estrear na TENDA DE\n"
	.string "BATALHA desta cidade.$"

VerdanturfTown_Text_GuyTryingToBustThroughCave:
	.string "Viu a caverna ao lado do MERCADO\n"
	.string "POKéMON?\p"
	.string "Tem um cara lá tentando quebrar pedras\n"
	.string "para abrir caminho até o outro lado.\p"
	.string "Seria ótimo se desse para passar…\n"
	.string "Ficaria fácil ir a RUSTBORO.$"

VerdanturfTown_Text_EasyToGetToRustboroNow:
	.string "A caverna ao lado do MERCADO POKéMON\n"
	.string "agora é um túnel.\p"
	.string "Que ótimo: ficou fácil ir a RUSTBORO\n"
	.string "comprar os novos produtos da DEVON.$"

VerdanturfTown_Text_TownSign:
	.string "VERDANTURF TOWN\p"
	.string "“As terras altas de vento e doce aroma\n"
	.string "de grama.”$"

VerdanturfTown_Text_WandasHouse:
	.string "CASA DA WANDA$"

VerdanturfTown_Text_BattleTentSign:
	.string "TENDA DE BATALHA DE VERDANTURF “Um\n"
	.string "banquete de batalhas para os olhos!”$"

VerdanturfTown_Text_RusturfTunnelSign:
	.string "RUSTURF TUNNEL “Ligando RUSTBORO a\n"
	.string "VERDANTURF\p"
	.string "“A obra do túnel foi cancelada.”$"

