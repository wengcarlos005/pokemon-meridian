VictoryRoad_B1F_MapScripts::
	.byte 0

VictoryRoad_B1F_EventScript_Samuel::
	trainerbattle_single TRAINER_SAMUEL, VictoryRoad_B1F_Text_SamuelIntro, VictoryRoad_B1F_Text_SamuelDefeat
	msgbox VictoryRoad_B1F_Text_SamuelPostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_B1F_EventScript_Shannon::
	trainerbattle_single TRAINER_SHANNON, VictoryRoad_B1F_Text_ShannonIntro, VictoryRoad_B1F_Text_ShannonDefeat
	msgbox VictoryRoad_B1F_Text_ShannonPostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_B1F_EventScript_Michelle::
	trainerbattle_single TRAINER_MICHELLE, VictoryRoad_B1F_Text_MichelleIntro, VictoryRoad_B1F_Text_MichelleDefeat
	msgbox VictoryRoad_B1F_Text_MichellePostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_B1F_EventScript_Mitchell::
	trainerbattle_single TRAINER_MITCHELL, VictoryRoad_B1F_Text_MitchellIntro, VictoryRoad_B1F_Text_MitchellDefeat
	msgbox VictoryRoad_B1F_Text_MitchellPostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_B1F_EventScript_Halle::
	trainerbattle_single TRAINER_HALLE, VictoryRoad_B1F_Text_HalleIntro, VictoryRoad_B1F_Text_HalleDefeat
	msgbox VictoryRoad_B1F_Text_HallePostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_B1F_Text_SamuelIntro:
	.string "Só de pensar que estou chegando perto\n"
	.string "da LIGA POKéMON…\p"
	.string "Já me dá medo de palco…$"

VictoryRoad_B1F_Text_SamuelDefeat:
	.string "Não pude fazer nada…$"

VictoryRoad_B1F_Text_SamuelPostBattle:
	.string "A LIGA POKéMON ficou distante de novo…\n"
	.string "Que decepção…$"

VictoryRoad_B1F_Text_ShannonIntro:
	.string "Para vencer na LIGA POKéMON, é preciso\n"
	.string "a confiança dos seus POKéMON.$"

VictoryRoad_B1F_Text_ShannonDefeat:
	.string "A relação de vocês se baseia em\n"
	.string "confiança de verdade.$"

VictoryRoad_B1F_Text_ShannonPostBattle:
	.string "Ficando sempre juntos, a confiança\n"
	.string "cresce entre POKéMON e TREINADORES.$"

VictoryRoad_B1F_Text_MichelleIntro:
	.string "Isto não é a meta. É só um ponto no\n"
	.string "caminho para a LIGA POKéMON.$"

VictoryRoad_B1F_Text_MichelleDefeat:
	.string "É assim que se faz!$"

VictoryRoad_B1F_Text_MichellePostBattle:
	.string "Vai dar tudo certo! Seus POKéMON estão\n"
	.string "ansiosos para continuar!$"

VictoryRoad_B1F_Text_MitchellIntro:
	.string "Meus POKéMON são de um esplendor\n"
	.string "cósmico!$"

VictoryRoad_B1F_Text_MitchellDefeat:
	.string "Nunca conheci ninguém como você.$"

VictoryRoad_B1F_Text_MitchellPostBattle:
	.string "Mesmo fora de batalha, sinto um poder\n"
	.string "incrível vindo de você e dos seus\l"
	.string "POKéMON.$"

VictoryRoad_B1F_Text_HalleIntro:
	.string "Certo, não precisa se irritar! Relaxe,\n"
	.string "vamos com calma!$"

VictoryRoad_B1F_Text_HalleDefeat:
	.string "Uou! Maravilhoso!$"

VictoryRoad_B1F_Text_HallePostBattle:
	.string "Claro, esta é a VICTORY ROAD.\p"
	.string "Mas não é tão diferente do caminho que\n"
	.string "você já percorreu.\p"
	.string "Tente aproveitar o resto da jornada!$"

