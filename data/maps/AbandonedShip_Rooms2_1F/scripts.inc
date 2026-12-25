AbandonedShip_Rooms2_1F_MapScripts::
	.byte 0

AbandonedShip_Rooms2_1F_EventScript_Dan::
	trainerbattle_double TRAINER_KIRA_AND_DAN_1, AbandonedShip_Rooms2_1F_Text_DanIntro, AbandonedShip_Rooms2_1F_Text_DanDefeat, AbandonedShip_Rooms2_1F_Text_DanNotEnoughMons, AbandonedShip_Rooms2_1F_EventScript_RegisterDan
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, AbandonedShip_Rooms2_1F_EventScript_DanRematch
	msgbox AbandonedShip_Rooms2_1F_Text_DanPostBattle, MSGBOX_DEFAULT
	release
	end

AbandonedShip_Rooms2_1F_EventScript_RegisterDan::
	msgbox AbandonedShip_Rooms2_1F_Text_KiraRegister, MSGBOX_DEFAULT  @ Kira speaks for both when registering KiraAndDan
	register_matchcall TRAINER_KIRA_AND_DAN_1
	release
	end

AbandonedShip_Rooms2_1F_EventScript_DanRematch::
	trainerbattle_rematch_double TRAINER_KIRA_AND_DAN_1, AbandonedShip_Rooms2_1F_Text_DanRematchIntro, AbandonedShip_Rooms2_1F_Text_DanRematchDefeat, AbandonedShip_Rooms2_1F_Text_DanRematchNotEnoughMons
	msgbox AbandonedShip_Rooms2_1F_Text_DanPostRematch, MSGBOX_AUTOCLOSE
	end

AbandonedShip_Rooms2_1F_EventScript_Kira::
	trainerbattle_double TRAINER_KIRA_AND_DAN_1, AbandonedShip_Rooms2_1F_Text_KiraIntro, AbandonedShip_Rooms2_1F_Text_KiraDefeat, AbandonedShip_Rooms2_1F_Text_KiraNotEnoughMons, AbandonedShip_Rooms2_1F_EventScript_RegisterKira
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, AbandonedShip_Rooms2_1F_EventScript_KiraRematch
	msgbox AbandonedShip_Rooms2_1F_Text_KiraPostBattle, MSGBOX_DEFAULT
	release
	end

AbandonedShip_Rooms2_1F_EventScript_RegisterKira::
	msgbox AbandonedShip_Rooms2_1F_Text_KiraRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_KIRA_AND_DAN_1
	release
	end

AbandonedShip_Rooms2_1F_EventScript_KiraRematch::
	trainerbattle_rematch_double TRAINER_KIRA_AND_DAN_1, AbandonedShip_Rooms2_1F_Text_KiraRematchIntro, AbandonedShip_Rooms2_1F_Text_KiraRematchDefeat, AbandonedShip_Rooms2_1F_Text_KiraRematchNotEnoughMons
	msgbox AbandonedShip_Rooms2_1F_Text_KiraPostRematch, MSGBOX_AUTOCLOSE
	end

AbandonedShip_Rooms2_1F_EventScript_Jani::
	trainerbattle_single TRAINER_JANI, AbandonedShip_Rooms2_1F_Text_JaniIntro, AbandonedShip_Rooms2_1F_Text_JaniDefeat
	msgbox AbandonedShip_Rooms2_1F_Text_JaniPostBattle, MSGBOX_AUTOCLOSE
	end

AbandonedShip_Rooms2_1F_EventScript_Garrison::
	trainerbattle_single TRAINER_GARRISON, AbandonedShip_Rooms2_1F_Text_GarrisonIntro, AbandonedShip_Rooms2_1F_Text_GarrisonDefeat
	msgbox AbandonedShip_Rooms2_1F_Text_GarrisonPostBattle, MSGBOX_AUTOCLOSE
	end

AbandonedShip_Rooms2_1F_Text_DanIntro:
	.string "DAN: Procurando tesouros, achamos um\n"
	.string "TREINADOR!$"

AbandonedShip_Rooms2_1F_Text_DanDefeat:
	.string "DAN: Não ganhamos nem lutando juntos…$"

AbandonedShip_Rooms2_1F_Text_DanPostBattle:
	.string "DAN: Não achamos tesouro nenhum… Será\n"
	.string "que alguém já levou?$"

AbandonedShip_Rooms2_1F_Text_DanNotEnoughMons:
	.string "DAN: Você nem tem dois POKéMON. Assim\n"
	.string "não vai nos vencer.$"

AbandonedShip_Rooms2_1F_Text_KiraIntro:
	.string "KIRA: Hein? Procurávamos tesouros, mas\n"
	.string "achamos um TREINADOR!$"

AbandonedShip_Rooms2_1F_Text_KiraDefeat:
	.string "KIRA: Uuh, que força!$"

AbandonedShip_Rooms2_1F_Text_KiraPostBattle:
	.string "KIRA: Onde estarão os tesouros?\p"
	.string "Já decidi o que vou comprar quando a\n"
	.string "gente achar!$"

AbandonedShip_Rooms2_1F_Text_KiraNotEnoughMons:
	.string "KIRA: Ah, você não tem dois POKéMON?\n"
	.string "Vai ficar para outra vez!$"

AbandonedShip_Rooms2_1F_Text_KiraRegister:
	.string "KIRA: Ah, que raiva de você! Só por isso,\n"
	.string "vou registrar seu número!$"

AbandonedShip_Rooms2_1F_Text_DanRematchIntro:
	.string "DAN: Procuramos tesouros esse tempo\n"
	.string "todo.\p"
	.string "Nossos POKéMON também ficaram mais\n"
	.string "fortes. Quer ver?$"

AbandonedShip_Rooms2_1F_Text_DanRematchDefeat:
	.string "DAN: Você é forte, como sempre!$"

AbandonedShip_Rooms2_1F_Text_DanPostRematch:
	.string "DAN: Não achamos tesouro, perdemos nas\n"
	.string "batalhas…\p"
	.string "Quero ir para casa… Mas, se eu disser\n"
	.string "isso, ela fica brava comigo…$"

AbandonedShip_Rooms2_1F_Text_DanRematchNotEnoughMons:
	.string "DAN: Você nem tem dois POKéMON. Assim\n"
	.string "não vai nos vencer.$"

AbandonedShip_Rooms2_1F_Text_KiraRematchIntro:
	.string "KIRA: Hein? Nos vemos de novo!\p"
	.string "Como nós, você ainda não desistiu dos\n"
	.string "tesouros, não é?\p"
	.string "Que tal quem perder desistir da busca?$"

AbandonedShip_Rooms2_1F_Text_KiraRematchDefeat:
	.string "KIRA: Ah, perdemos de novo…$"

AbandonedShip_Rooms2_1F_Text_KiraPostRematch:
	.string "KIRA: Só vamos embora depois de\n"
	.string "fortalecer nossos POKéMON e achar os\l"
	.string "tesouros!$"

AbandonedShip_Rooms2_1F_Text_KiraRematchNotEnoughMons:
	.string "KIRA: Ah, você não tem dois POKéMON?\n"
	.string "Vai ficar para outra vez!$"

AbandonedShip_Rooms2_1F_Text_JaniIntro:
	.string "Não nado bem, mas sei batalhar!$"

AbandonedShip_Rooms2_1F_Text_JaniDefeat:
	.string "Ops. Não foi muito bem.$"

AbandonedShip_Rooms2_1F_Text_JaniPostBattle:
	.string "Andar descalça neste navio é meio\n"
	.string "nojento.$"

AbandonedShip_Rooms2_1F_Text_GarrisonIntro:
	.string "Força e compaixão… São os tesouros de\n"
	.string "um TREINADOR!$"

AbandonedShip_Rooms2_1F_Text_GarrisonDefeat:
	.string "Ah, há algo em você que brilha.$"

AbandonedShip_Rooms2_1F_Text_GarrisonPostBattle:
	.string "Numa cabine deste navio, vi alguma\n"
	.string "coisa brilhar.$"
