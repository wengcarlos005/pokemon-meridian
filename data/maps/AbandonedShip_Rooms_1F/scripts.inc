AbandonedShip_Rooms_1F_MapScripts::
	.byte 0

AbandonedShip_Rooms_1F_EventScript_Gentleman::
	msgbox AbandonedShip_Rooms_1F_Text_TakingALookAround, MSGBOX_NPC
	end

AbandonedShip_Rooms_1F_EventScript_Demetrius::
	trainerbattle_single TRAINER_DEMETRIUS, AbandonedShip_Rooms_1F_Text_DemetriusIntro, AbandonedShip_Rooms_1F_Text_DemetriusDefeat
	msgbox AbandonedShip_Rooms_1F_Text_DemetriusPostBattle, MSGBOX_AUTOCLOSE
	end

AbandonedShip_Rooms_1F_EventScript_Thalia::
	trainerbattle_single TRAINER_THALIA_1, AbandonedShip_Rooms_1F_Text_ThaliaIntro, AbandonedShip_Rooms_1F_Text_ThaliaDefeat, AbandonedShip_Rooms_1F_EventScript_RegisterThalia
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, AbandonedShip_Rooms_1F_EventScript_ThaliaRematch
	msgbox AbandonedShip_Rooms_1F_Text_ThaliaPostBattle, MSGBOX_DEFAULT
	release
	end

AbandonedShip_Rooms_1F_EventScript_RegisterThalia::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AbandonedShip_Rooms_1F_Text_ThaliaRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_THALIA_1
	release
	end

AbandonedShip_Rooms_1F_EventScript_ThaliaRematch::
	trainerbattle_rematch TRAINER_THALIA_1, AbandonedShip_Rooms_1F_Text_ThaliaRematchIntro, AbandonedShip_Rooms_1F_Text_ThaliaRematchDefeat
	msgbox AbandonedShip_Rooms_1F_Text_ThaliaPostRematch, MSGBOX_AUTOCLOSE
	end

AbandonedShip_Rooms_1F_Text_TakingALookAround:
	.string "Navios assim são raros, então estou\n"
	.string "dando uma olhada.\p"
	.string "Hmhm… Parece que há outras cabines…$"

AbandonedShip_Rooms_1F_Text_ThaliaIntro:
	.string "O que faria você vir a um lugar destes?\n"
	.string "Deve ser curiosidade!$"

AbandonedShip_Rooms_1F_Text_ThaliaDefeat:
	.string "Além de curiosidade, você tem força…$"

AbandonedShip_Rooms_1F_Text_ThaliaPostBattle:
	.string "O homem da cabine ao lado…\p"
	.string "Diz que está só passeando, mas não sei,\n"
	.string "não.$"

AbandonedShip_Rooms_1F_Text_ThaliaRegister:
	.string "Você é um TREINADOR durão! Vou\n"
	.string "registrar você de lembrança!$"

AbandonedShip_Rooms_1F_Text_ThaliaRematchIntro:
	.string "O que faria você voltar aqui? Deve ser\n"
	.string "muita curiosidade!$"

AbandonedShip_Rooms_1F_Text_ThaliaRematchDefeat:
	.string "Não é força demais, não?$"

AbandonedShip_Rooms_1F_Text_ThaliaPostRematch:
	.string "Tenho certeza de que aquele homem está\n"
	.string "aprontando! Ele age de um jeito tão\l"
	.string "suspeito!$"

AbandonedShip_Rooms_1F_Text_DemetriusIntro:
	.string "Buááá! Me acharam! …Hein?$"

AbandonedShip_Rooms_1F_Text_DemetriusDefeat:
	.string "Ah, você não é a minha mãe.$"

AbandonedShip_Rooms_1F_Text_DemetriusPostBattle:
	.string "Minha mãe está brava comigo, então\n"
	.string "fugi. Não conte a ninguém que estou\l"
	.string "aqui!$"

