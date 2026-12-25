Kalos_Rota3_MapScripts::
	.byte 0

Kalos_Rota3_EventScript_Sign1::
	msgbox Kalos_Rota3_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Kalos_Rota3_EventScript_Sign1_Text::
	.string "ROTA 3\p"
	.string "BOSQUE DE SANTALUNE ao norte$"

Kalos_Rota3_EventScript_T1::
	trainerbattle_single TRAINER_KALOS_ROTA3_T1, Kalos_Rota3_EventScript_T1_Intro, Kalos_Rota3_EventScript_T1_Lose
	msgbox Kalos_Rota3_EventScript_T1_After, MSGBOX_AUTOCLOSE
	end

Kalos_Rota3_EventScript_T1_Intro::
	.string "Os meus tênis novos correm sozinhos!$"

Kalos_Rota3_EventScript_T1_Lose::
	.string "Só não correm da derrota...$"

Kalos_Rota3_EventScript_T1_After::
	.string "Tênis novos, bolhas novas.$"

Kalos_Rota3_EventScript_T2::
	trainerbattle_single TRAINER_KALOS_ROTA3_T2, Kalos_Rota3_EventScript_T2_Intro, Kalos_Rota3_EventScript_T2_Lose
	msgbox Kalos_Rota3_EventScript_T2_After, MSGBOX_AUTOCLOSE
	end

Kalos_Rota3_EventScript_T2_Intro::
	.string "O café acabou, a coragem não!$"

Kalos_Rota3_EventScript_T2_Lose::
	.string "Agora acabaram os dois.$"

Kalos_Rota3_EventScript_T2_After::
	.string "O próximo café é por sua conta.$"

Kalos_Rota3_EventScript_T3::
	trainerbattle_single TRAINER_KALOS_ROTA3_T3, Kalos_Rota3_EventScript_T3_Intro, Kalos_Rota3_EventScript_T3_Lose
	msgbox Kalos_Rota3_EventScript_T3_After, MSGBOX_AUTOCLOSE
	end

Kalos_Rota3_EventScript_T3_Intro::
	.string "Meus POKéMON estavam com saudade de\n"
	.string "batalha.$"

Kalos_Rota3_EventScript_T3_Lose::
	.string "Agora estão com saudade da cama.$"

Kalos_Rota3_EventScript_T3_After::
	.string "Eles gostaram de você. Eu também.$"

Kalos_Rota3_EventScript_Item1::
	finditem ITEM_POTION
	end

Kalos_Rota3_EventScript_Item2::
	finditem ITEM_MIRACLE_SEED
	end

