CeladonCity_DepartmentStore_3F_Frlg_MapScripts::
	.byte 0

CeladonCity_DepartmentStore_3F_EventScript_CounterTutor::
	goto EventScript_CounterTutor
	end

CeladonCity_DepartmentStore_3F_EventScript_GBAKid1::
	msgbox CeladonCity_DepartmentStore_3F_Text_OTStandsForOriginalTrainer, MSGBOX_NPC
	end

CeladonCity_DepartmentStore_3F_EventScript_GBAKid2::
	msgbox CeladonCity_DepartmentStore_3F_Text_BuddyTradingKangaskhanForHaunter, MSGBOX_NPC
	end

CeladonCity_DepartmentStore_3F_EventScript_GBAKid3::
	msgbox CeladonCity_DepartmentStore_3F_Text_HaunterEvolvedOnTrade, MSGBOX_NPC
	end

CeladonCity_DepartmentStore_3F_EventScript_LittleGirl::
	msgbox CeladonCity_DepartmentStore_3F_Text_CanIdentifyTradeMonsByID, MSGBOX_NPC
	end

CeladonCity_DepartmentStore_3F_EventScript_SuperNES::
	msgbox CeladonCity_DepartmentStore_3F_Text_ItsSuperNES, MSGBOX_SIGN
	end

CeladonCity_DepartmentStore_3F_EventScript_TV1::
	msgbox CeladonCity_DepartmentStore_3F_Text_AnRPG, MSGBOX_SIGN
	end

CeladonCity_DepartmentStore_3F_EventScript_TV2::
	msgbox CeladonCity_DepartmentStore_3F_Text_SportsGame, MSGBOX_SIGN
	end

CeladonCity_DepartmentStore_3F_EventScript_TV3::
	msgbox CeladonCity_DepartmentStore_3F_Text_PuzzleGame, MSGBOX_SIGN
	end

CeladonCity_DepartmentStore_3F_EventScript_TV4::
	msgbox CeladonCity_DepartmentStore_3F_Text_FightingGame, MSGBOX_SIGN
	end

CeladonCity_DepartmentStore_3F_EventScript_FloorSign::
	msgbox CeladonCity_DepartmentStore_3F_Text_TVGameShop, MSGBOX_SIGN
	end

CeladonCity_DepartmentStore_3F_EventScript_Poster::
	msgbox CeladonCity_DepartmentStore_3F_Text_RedGreenBothArePokemon, MSGBOX_SIGN
	end

CeladonCity_DepartmentStore_3F_Text_OTStandsForOriginalTrainer::
	.string "POKéMON capturados são registrados\n"
	.string "com um número de ID e o TO.\p"
	.string "TO quer dizer “Treinador Original”: quem\n"
	.string "o capturou primeiro.$"

CeladonCity_DepartmentStore_3F_Text_BuddyTradingKangaskhanForHaunter::
	.string "Aí, sim!\p"
	.string "Meu amigo vai trocar o KANGASKHAN dele\n"
	.string "pelo meu HAUNTER!$"

CeladonCity_DepartmentStore_3F_Text_HaunterEvolvedOnTrade::
	.string "Vem, HAUNTER!\p"
	.string "Eu adoro HAUNTER! Eu coleciono!\p"
	.string "Hein?\p"
	.string "O HAUNTER virou outro POKéMON durante\n"
	.string "a troca!$"

CeladonCity_DepartmentStore_3F_Text_CanIdentifyTradeMonsByID::
	.string "Dá para reconhecer POKéMON recebidos\n"
	.string "em trocas pelo número de ID.$"

CeladonCity_DepartmentStore_3F_Text_ItsSuperNES::
	.string "É um Super NES.$"

CeladonCity_DepartmentStore_3F_Text_AnRPG::
	.string "Um RPG! Não temos tempo para isso!$"

CeladonCity_DepartmentStore_3F_Text_SportsGame::
	.string "Um jogo de esporte! O papai vai gostar!$"

CeladonCity_DepartmentStore_3F_Text_PuzzleGame::
	.string "Um quebra-cabeça! Parece viciante!$"

CeladonCity_DepartmentStore_3F_Text_FightingGame::
	.string "Um jogo de luta! Parece difícil!$"

CeladonCity_DepartmentStore_3F_Text_TVGameShop::
	.string "3A: LOJA DE VIDEOGAMES$"

CeladonCity_DepartmentStore_3F_Text_RedGreenBothArePokemon::
	.string "Red e Green! Os dois são POKéMON!$"

Text_CounterTeach::
	.string "Ah, oi! Finalmente zerei POKéMON.\p"
	.string "Você ainda não terminou? Que tal eu\n"
	.string "ensinar um bom golpe?\p"
	.string "O golpe que tenho em mente é COUNTER.\p"
	.string "E não é esse balcão em que estou me\n"
	.string "apoiando, viu?$"

Text_CounterDeclined::
	.string "Não quer? Se mudar de ideia, fale\n"
	.string "comigo.$"

Text_CounterWhichMon::
	.string "Para qual POKéMON devo ensinar\n"
	.string "COUNTER?$"

Text_CounterTaught::
	.string "Está usando o COUNTER que ensinei ao\n"
	.string "seu POKéMON?$"
