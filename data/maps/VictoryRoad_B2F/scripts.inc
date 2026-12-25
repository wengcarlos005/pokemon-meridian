VictoryRoad_B2F_MapScripts::
	.byte 0

VictoryRoad_B2F_EventScript_Vito::
	trainerbattle_single TRAINER_VITO, VictoryRoad_B2F_Text_VitoIntro, VictoryRoad_B2F_Text_VitoDefeat
	msgbox VictoryRoad_B2F_Text_VitoPostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_B2F_EventScript_Owen::
	trainerbattle_single TRAINER_OWEN, VictoryRoad_B2F_Text_OwenIntro, VictoryRoad_B2F_Text_OwenDefeat
	msgbox VictoryRoad_B2F_Text_OwenPostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_B2F_EventScript_Caroline::
	trainerbattle_single TRAINER_CAROLINE, VictoryRoad_B2F_Text_CarolineIntro, VictoryRoad_B2F_Text_CarolineDefeat
	msgbox VictoryRoad_B2F_Text_CarolinePostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_B2F_EventScript_Julie::
	trainerbattle_single TRAINER_JULIE, VictoryRoad_B2F_Text_JulieIntro, VictoryRoad_B2F_Text_JulieDefeat
	msgbox VictoryRoad_B2F_Text_JuliePostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_B2F_EventScript_Felix::
	trainerbattle_single TRAINER_FELIX, VictoryRoad_B2F_Text_FelixIntro, VictoryRoad_B2F_Text_FelixDefeat
	msgbox VictoryRoad_B2F_Text_FelixPostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_B2F_EventScript_Dianne::
	trainerbattle_single TRAINER_DIANNE, VictoryRoad_B2F_Text_DianneIntro, VictoryRoad_B2F_Text_DianneDefeat
	msgbox VictoryRoad_B2F_Text_DiannePostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_B2F_Text_VitoIntro:
	.string "Treinei com minha família inteira, com\n"
	.string "todos eles! Não vou perder para\l"
	.string "ninguém!$"

VictoryRoad_B2F_Text_VitoDefeat:
	.string "Melhor que minha família?! Isso é\n"
	.string "possível?!$"

VictoryRoad_B2F_Text_VitoPostBattle:
	.string "Eu era melhor que todos da minha\n"
	.string "família. Nunca tinha perdido…\p"
	.string "Perdi a confiança… Talvez eu vá para\n"
	.string "casa…$"

VictoryRoad_B2F_Text_OwenIntro:
	.string "Ouvi dizer que havia uma criança durona\n"
	.string "por aí. É você?$"

VictoryRoad_B2F_Text_OwenDefeat:
	.string "O pequeno camarão é durão!$"

VictoryRoad_B2F_Text_OwenPostBattle:
	.string "Segundo os boatos, essa criança durona\n"
	.string "é de PETALBURG CITY.$"

VictoryRoad_B2F_Text_CarolineIntro:
	.string "Você deve estar ficando com um pouco\n"
	.string "de cansaço.$"

VictoryRoad_B2F_Text_CarolineDefeat:
	.string "Nenhum sinal de cansaço!$"

VictoryRoad_B2F_Text_CarolinePostBattle:
	.string "A VICTORY ROAD e a LIGA POKéMON são\n"
	.string "desafios longos e exaustivos. Cuidado\l"
	.string "com a fadiga!$"

VictoryRoad_B2F_Text_JulieIntro:
	.string "Não relaxe só porque tem muitas\n"
	.string "INSÍGNIAS.\p"
	.string "Sempre haverá alguém melhor que você!$"

VictoryRoad_B2F_Text_JulieDefeat:
	.string "Você é melhor que eu!$"

VictoryRoad_B2F_Text_JuliePostBattle:
	.string "Olhe para suas INSÍGNIAS e lembre dos\n"
	.string "TREINADORES que enfrentou.$"

VictoryRoad_B2F_Text_FelixIntro:
	.string "Cheguei até aqui, mas a tensão me dá\n"
	.string "uma dor de barriga terrível…$"

VictoryRoad_B2F_Text_FelixDefeat:
	.string "Ooh… Que dor…$"

VictoryRoad_B2F_Text_FelixPostBattle:
	.string "Não consigo evitar a tensão sabendo\n"
	.string "que a LIGA POKéMON está perto.\p"
	.string "Só me resta fingir calma.$"

VictoryRoad_B2F_Text_DianneIntro:
	.string "A elite da elite se reúne nesta caverna.\p"
	.string "O que está achando?$"

VictoryRoad_B2F_Text_DianneDefeat:
	.string "Nem um pouco abalado!$"

VictoryRoad_B2F_Text_DiannePostBattle:
	.string "Você tem coragem! Gostei! Continue\n"
	.string "assim!$"

