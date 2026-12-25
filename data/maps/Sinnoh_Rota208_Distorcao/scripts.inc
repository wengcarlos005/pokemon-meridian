Sinnoh_Rota208_Distorcao_MapScripts::
	.byte 0

Sinnoh_Rota208_Distorcao_EventScript_Boss::
	lock
	faceplayer
	msgbox Sinnoh_Rota208_Distorcao_EventScript_Boss_Text, MSGBOX_DEFAULT
	goto_if_defeated TRAINER_SINNOH_TALE_DISTORCAO, Sinnoh_Rota208_Distorcao_EventScript_Boss_F1
	trainerbattle_no_intro TRAINER_SINNOH_TALE_DISTORCAO, Sinnoh_Rota208_Distorcao_EventScript_Boss_F1_Lose
Sinnoh_Rota208_Distorcao_EventScript_Boss_F1::
	msgbox Sinnoh_Rota208_Distorcao_EventScript_Boss_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_SINNOH_TALE_DISTORCAO
	fadescreen FADE_FROM_BLACK
	release
	end

Sinnoh_Rota208_Distorcao_EventScript_Boss_Text::
	.string "CYRUS: Aqui não há tempo. Não há espaço.\n"
	.string "Não há ninguém para sentir nada. É\l"
	.string "perfeito.\p"
	.string "E você veio até aqui... Por quê? O que\n"
	.string "faz você andar?\p"
	.string "Se é o coração, mostre de uma vez\n"
	.string "quanto ele vale!$"

Sinnoh_Rota208_Distorcao_EventScript_Boss_F1_Lose::
	.string "CYRUS: O laço... é isso que eu não\n"
	.string "calculei?$"

Sinnoh_Rota208_Distorcao_EventScript_Boss_After::
	.string "CYRUS: Eu não vou me render ao espírito.\n"
	.string "Um dia eu encontro o segredo do mundo\l"
	.string "sem coração.\p"
	.string "Até lá, fico aqui, longe de todos.\p"
	.string "CYNTHIA: Ele escolheu. Agora acalme o\n"
	.string "GIRATINA. Ele só protegia a casa dele.$"

Sinnoh_Rota208_Distorcao_EventScript_LegendGiratina::
	lock
	faceplayer
	goto_if_unset FLAG_SINNOH_TALE_DISTORCAO, Sinnoh_Rota208_Distorcao_EventScript_LegendGiratina_Asleep
	setwildbattle SPECIES_GIRATINA, 59
	waitse
	playmoncry SPECIES_GIRATINA, CRY_MODE_ENCOUNTER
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
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, Sinnoh_Rota208_Distorcao_EventScript_LegendGiratina_Fainted
	setflag FLAG_SINNOH_HIDE_GIRATINA
	release
	end

Sinnoh_Rota208_Distorcao_EventScript_LegendGiratina_Fainted::
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	clearflag FLAG_SINNOH_HIDE_GIRATINA
	fadescreen FADE_FROM_BLACK
	msgbox Regions_Text_LegendFled, MSGBOX_DEFAULT
	release
	end

Sinnoh_Rota208_Distorcao_EventScript_LegendGiratina_Asleep::
	msgbox Sinnoh_Rota208_Distorcao_EventScript_LegendGiratina_Text, MSGBOX_DEFAULT
	release
	end

Sinnoh_Rota208_Distorcao_EventScript_LegendGiratina_Text::
	.string "Uma sombra enorme nada no vazio, de um\n"
	.string "lado para o outro. Parece esperar.$"

