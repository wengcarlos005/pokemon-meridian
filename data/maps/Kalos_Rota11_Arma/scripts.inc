Kalos_Rota11_Arma_MapScripts::
	.byte 0

Kalos_Rota11_Arma_EventScript_G1::
	trainerbattle_single TRAINER_KALOS_ARMA_G1, Kalos_Rota11_Arma_EventScript_G1_Intro, Kalos_Rota11_Arma_EventScript_G1_Lose
	msgbox Kalos_Rota11_Arma_EventScript_G1_After, MSGBOX_AUTOCLOSE
	end

Kalos_Rota11_Arma_EventScript_G1_Intro::
	.string "ALIANA: Só nós, os escolhidos, vamos\n"
	.string "sobrar.$"

Kalos_Rota11_Arma_EventScript_G1_Lose::
	.string "ALIANA: Eu não quero sobrar sozinha.$"

Kalos_Rota11_Arma_EventScript_G1_After::
	.string "ALIANA: Três mil anos... e parece nova.$"

Kalos_Rota11_Arma_EventScript_G2::
	trainerbattle_single TRAINER_KALOS_ARMA_G2, Kalos_Rota11_Arma_EventScript_G2_Intro, Kalos_Rota11_Arma_EventScript_G2_Lose
	msgbox Kalos_Rota11_Arma_EventScript_G2_After, MSGBOX_AUTOCLOSE
	end

Kalos_Rota11_Arma_EventScript_G2_Intro::
	.string "MABLE: Os cálculos dizem que você não\n"
	.string "chega a tempo.$"

Kalos_Rota11_Arma_EventScript_G2_Lose::
	.string "MABLE: Erro de cálculo.$"

Kalos_Rota11_Arma_EventScript_G2_After::
	.string "MABLE: O POKéMON da ÁRVORE está\n"
	.string "acordando. Olhe!$"

Kalos_Rota11_Arma_EventScript_Boss::
	lock
	faceplayer
	msgbox Kalos_Rota11_Arma_EventScript_Boss_Text, MSGBOX_DEFAULT
	goto_if_defeated TRAINER_KALOS_TALE_ARMA, Kalos_Rota11_Arma_EventScript_Boss_F1
	trainerbattle_no_intro TRAINER_KALOS_TALE_ARMA, Kalos_Rota11_Arma_EventScript_Boss_F1_Lose
Kalos_Rota11_Arma_EventScript_Boss_F1::
	msgbox Kalos_Rota11_Arma_EventScript_Boss_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	removeobject 1
	removeobject 2
	setflag FLAG_KALOS_TALE_ARMA
	fadescreen FADE_FROM_BLACK
	release
	end

Kalos_Rota11_Arma_EventScript_Boss_Text::
	.string "LYSANDRE: Um rei usou esta arma por\n"
	.string "amor, há três mil anos. Eu vou usá-la por\l"
	.string "beleza.\p"
	.string "Um mundo pequeno, para poucos, eterno.\n"
	.string "Você podia ter ficado do meu lado.\p"
	.string "Pela última vez: escolha!$"

Kalos_Rota11_Arma_EventScript_Boss_F1_Lose::
	.string "LYSANDRE: Por que... vocês insistem em\n"
	.string "esperança?$"

Kalos_Rota11_Arma_EventScript_Boss_After::
	.string "LYSANDRE: Se eu não posso salvar a\n"
	.string "beleza... então que ninguém tenha nada!\p"
	.string "A arma dispara para o alto e cai sobre si\n"
	.string "mesma. O chão some. Todos correm!\p"
	.string "SERENA: Acabou... As flores ainda estão\n"
	.string "aqui. Olha! Alguém saiu da árvore!$"

Kalos_Rota11_Arma_EventScript_LegendXerneas::
	lock
	faceplayer
	goto_if_unset FLAG_KALOS_TALE_ARMA, Kalos_Rota11_Arma_EventScript_LegendXerneas_Asleep
	setwildbattle SPECIES_XERNEAS, 54
	waitse
	playmoncry SPECIES_XERNEAS, CRY_MODE_ENCOUNTER
	message Text_Gyaoo
	waitmessage
	waitmoncry
	delay 10
	playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
	waitbuttonpress
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, Regions_EventScript_Release
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, Regions_EventScript_Release
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, Kalos_Rota11_Arma_EventScript_LegendXerneas_Fainted
	setflag FLAG_KALOS_HIDE_XERNEAS
	release
	end

Kalos_Rota11_Arma_EventScript_LegendXerneas_Fainted::
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	clearflag FLAG_KALOS_HIDE_XERNEAS
	fadescreen FADE_FROM_BLACK
	msgbox Regions_Text_LegendFled, MSGBOX_DEFAULT
	release
	end

Kalos_Rota11_Arma_EventScript_LegendXerneas_Asleep::
	msgbox Kalos_Rota11_Arma_EventScript_LegendXerneas_Text, MSGBOX_DEFAULT
	release
	end

Kalos_Rota11_Arma_EventScript_LegendXerneas_Text::
	.string "Uma árvore azul que respira. Galhos\n"
	.string "coloridos começam a brilhar.$"

