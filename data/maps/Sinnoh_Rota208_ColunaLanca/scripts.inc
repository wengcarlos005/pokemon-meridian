Sinnoh_Rota208_ColunaLanca_MapScripts::
	.byte 0

Sinnoh_Rota208_ColunaLanca_EventScript_G1::
	trainerbattle_single TRAINER_SINNOH_COLUNA_LANCA_G1, Sinnoh_Rota208_ColunaLanca_EventScript_G1_Intro, Sinnoh_Rota208_ColunaLanca_EventScript_G1_Lose
	msgbox Sinnoh_Rota208_ColunaLanca_EventScript_G1_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Rota208_ColunaLanca_EventScript_G1_Intro::
	.string "MARS: Daqui você não passa! O mundo\n"
	.string "novo está quase pronto!$"

Sinnoh_Rota208_ColunaLanca_EventScript_G1_Lose::
	.string "MARS: O chefe... prometeu...$"

Sinnoh_Rota208_ColunaLanca_EventScript_G1_After::
	.string "MARS: Um mundo sem coração. Será que eu\n"
	.string "cabia nele?$"

Sinnoh_Rota208_ColunaLanca_EventScript_G2::
	trainerbattle_single TRAINER_SINNOH_COLUNA_LANCA_G2, Sinnoh_Rota208_ColunaLanca_EventScript_G2_Intro, Sinnoh_Rota208_ColunaLanca_EventScript_G2_Lose
	msgbox Sinnoh_Rota208_ColunaLanca_EventScript_G2_After, MSGBOX_AUTOCLOSE
	end

Sinnoh_Rota208_ColunaLanca_EventScript_G2_Intro::
	.string "JUPITER: Olhe para cima! Que lindo. Pena\n"
	.string "que você não vai ver o resto.$"

Sinnoh_Rota208_ColunaLanca_EventScript_G2_Lose::
	.string "JUPITER: Você é uma pedra no nosso\n"
	.string "sapato.$"

Sinnoh_Rota208_ColunaLanca_EventScript_G2_After::
	.string "JUPITER: Vá. Veja com os seus olhos.$"

Sinnoh_Rota208_ColunaLanca_EventScript_Boss::
	lock
	faceplayer
	msgbox Sinnoh_Rota208_ColunaLanca_EventScript_Boss_Text, MSGBOX_DEFAULT
	goto_if_defeated TRAINER_SINNOH_TALE_COLUNA_LANCA, Sinnoh_Rota208_ColunaLanca_EventScript_Boss_F1
	trainerbattle_no_intro TRAINER_SINNOH_TALE_COLUNA_LANCA, Sinnoh_Rota208_ColunaLanca_EventScript_Boss_F1_Lose
Sinnoh_Rota208_ColunaLanca_EventScript_Boss_F1::
	msgbox Sinnoh_Rota208_ColunaLanca_EventScript_Boss_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	removeobject 1
	removeobject 2
	setflag FLAG_SINNOH_TALE_COLUNALANCA
	fadescreen FADE_FROM_BLACK
	release
	end

Sinnoh_Rota208_ColunaLanca_EventScript_Boss_Text::
	.string "CYRUS: Chegou na hora. Eu vou refazer o\n"
	.string "TEMPO e o ESPAÇO.\p"
	.string "Tudo o que tem coração vai sumir. As\n"
	.string "brigas, o medo, a saudade. Você também!\p"
	.string "Primeiro, porém, eu apago essa sua\n"
	.string "coragem.$"

Sinnoh_Rota208_ColunaLanca_EventScript_Boss_F1_Lose::
	.string "CYRUS: Interessante... e inútil!$"

Sinnoh_Rota208_ColunaLanca_EventScript_Boss_After::
	.string "A sombra no chão se mexe... Dois olhos\n"
	.string "vermelhos se abrem dentro dela!\p"
	.string "Uma asa negra sai do escuro, agarra\n"
	.string "CYRUS e o puxa para baixo!\p"
	.string "No lugar dele ficou um buraco sem fundo.\n"
	.string "O ar está de cabeça para baixo.$"

Sinnoh_Rota208_ColunaLanca_EventScript_LegendDialga::
	lock
	faceplayer
	goto_if_unset FLAG_SYS_GAME_CLEAR, Sinnoh_Rota208_ColunaLanca_EventScript_LegendDialga_Asleep
	setwildbattle SPECIES_DIALGA, 65
	waitse
	playmoncry SPECIES_DIALGA, CRY_MODE_ENCOUNTER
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
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, Sinnoh_Rota208_ColunaLanca_EventScript_LegendDialga_Fainted
	setflag FLAG_SINNOH_HIDE_DIALGA
	release
	end

Sinnoh_Rota208_ColunaLanca_EventScript_LegendDialga_Fainted::
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	clearflag FLAG_SINNOH_HIDE_DIALGA
	fadescreen FADE_FROM_BLACK
	msgbox Regions_Text_LegendFled, MSGBOX_DEFAULT
	release
	end

Sinnoh_Rota208_ColunaLanca_EventScript_LegendDialga_Asleep::
	msgbox Sinnoh_Rota208_ColunaLanca_EventScript_LegendDialga_Text, MSGBOX_DEFAULT
	release
	end

Sinnoh_Rota208_ColunaLanca_EventScript_LegendDialga_Text::
	.string "Uma coluna guarda o eco do TEMPO.\n"
	.string "Tique... taque...\p"
	.string "Talvez ele desperte para quem for\n"
	.string "CAMPEÃO daqui.$"

Sinnoh_Rota208_ColunaLanca_EventScript_LegendPalkia::
	lock
	faceplayer
	goto_if_unset FLAG_SYS_GAME_CLEAR, Sinnoh_Rota208_ColunaLanca_EventScript_LegendPalkia_Asleep
	setwildbattle SPECIES_PALKIA, 65
	waitse
	playmoncry SPECIES_PALKIA, CRY_MODE_ENCOUNTER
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
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, Sinnoh_Rota208_ColunaLanca_EventScript_LegendPalkia_Fainted
	setflag FLAG_SINNOH_HIDE_PALKIA
	release
	end

Sinnoh_Rota208_ColunaLanca_EventScript_LegendPalkia_Fainted::
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	clearflag FLAG_SINNOH_HIDE_PALKIA
	fadescreen FADE_FROM_BLACK
	msgbox Regions_Text_LegendFled, MSGBOX_DEFAULT
	release
	end

Sinnoh_Rota208_ColunaLanca_EventScript_LegendPalkia_Asleep::
	msgbox Sinnoh_Rota208_ColunaLanca_EventScript_LegendPalkia_Text, MSGBOX_DEFAULT
	release
	end

Sinnoh_Rota208_ColunaLanca_EventScript_LegendPalkia_Text::
	.string "Uma coluna guarda o eco do ESPAÇO. Ele\n"
	.string "parece longe e perto.\p"
	.string "Talvez ele desperte para quem for\n"
	.string "CAMPEÃO daqui.$"

