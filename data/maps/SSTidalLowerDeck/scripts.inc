SSTidalLowerDeck_MapScripts::
	.byte 0

SSTidalLowerDeck_EventScript_Phillip::
	trainerbattle_single TRAINER_PHILLIP, SSTidalLowerDeck_Text_PhillipIntro, SSTidalLowerDeck_Text_PhillipDefeat
	msgbox SSTidalLowerDeck_Text_PhillipPostBattle, MSGBOX_AUTOCLOSE
	end

SSTidalLowerDeck_EventScript_Leonard::
	trainerbattle_single TRAINER_LEONARD, SSTidalLowerDeck_Text_LeonardIntro, SSTidalLowerDeck_Text_LeonardDefeat
	msgbox SSTidalLowerDeck_Text_LeonardPostBattle, MSGBOX_AUTOCLOSE
	end

SSTidalLowerDeck_Text_PhillipIntro:
	.string "Arrrgh! Estou farto de limpar este lugar\n"
	.string "enorme!\p"
	.string "Vamos a uma batalha rápida!$"

SSTidalLowerDeck_Text_PhillipDefeat:
	.string "Maninho, perdi!$"

SSTidalLowerDeck_Text_PhillipPostBattle:
	.string "Somos os IRMÃOS DA LIMPEZA!\p"
	.string "O mais velho joga o sabão, e o mais novo\n"
	.string "esfrega!$"

SSTidalLowerDeck_Text_LeonardIntro:
	.string "Este é o fundo do casco do navio. Tem\n"
	.string "bastante espaço. Dá para uma batalha\l"
	.string "POKéMON.$"

SSTidalLowerDeck_Text_LeonardDefeat:
	.string "Mano, perdi!$"

SSTidalLowerDeck_Text_LeonardPostBattle:
	.string "Somos os IRMÃOS DA LIMPEZA!\p"
	.string "O mais velho joga o sabão, e o mais novo\n"
	.string "esfrega!$"

