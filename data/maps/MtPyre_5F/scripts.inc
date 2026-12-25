MtPyre_5F_MapScripts::
	.byte 0

@ Seems like the scripts for the 4F and 5F were swapped

MtPyre_4F_EventScript_Tasha::
	trainerbattle_single TRAINER_TASHA, MtPyre_4F_Text_TashaIntro, MtPyre_4F_Text_TashaDefeat
	msgbox MtPyre_4F_Text_TashaPostBattle, MSGBOX_AUTOCLOSE
	end

MtPyre_4F_Text_TashaIntro:
	.string "Amo tudo o que é horripilante… É como\n"
	.string "uma doença…\p"
	.string "Quando estou aqui… tremo de medo…$"

MtPyre_4F_Text_TashaDefeat:
	.string "Não gosto de perder…$"

MtPyre_4F_Text_TashaPostBattle:
	.string "Quero ver coisas pavorosas… Não\n"
	.string "consigo ir embora…\p"
	.string "Fique… Não quer ficar comigo?$"

