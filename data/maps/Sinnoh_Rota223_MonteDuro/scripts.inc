Sinnoh_Rota223_MonteDuro_MapScripts::
	.byte 0

Sinnoh_Rota223_MonteDuro_EventScript_Boss::
	lock
	faceplayer
	msgbox Sinnoh_Rota223_MonteDuro_EventScript_Boss_Text, MSGBOX_DEFAULT
	goto_if_defeated TRAINER_SINNOH_TALE_MONTE_DURO, Sinnoh_Rota223_MonteDuro_EventScript_Boss_F1
	trainerbattle_no_intro TRAINER_SINNOH_TALE_MONTE_DURO, Sinnoh_Rota223_MonteDuro_EventScript_Boss_F1_Lose
Sinnoh_Rota223_MonteDuro_EventScript_Boss_F1::
	msgbox Sinnoh_Rota223_MonteDuro_EventScript_Boss_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_SINNOH_TALE_MONTEDURO
	fadescreen FADE_FROM_BLACK
	release
	end

Sinnoh_Rota223_MonteDuro_EventScript_Boss_Text::
	.string "CHARON: Rá! O CYRUS era um tolo. Quem\n"
	.string "quer mundo novo? Eu quero DINHEIRO!\p"
	.string "Com o HEATRAN eu explodo o vulcão e\n"
	.string "cobro resgate de SINNOH inteira. Genial,\l"
	.string "não?$"

Sinnoh_Rota223_MonteDuro_EventScript_Boss_F1_Lose::
	.string "CHARON: O meu plano de aposentadoria!$"

Sinnoh_Rota223_MonteDuro_EventScript_Boss_After::
	.string "LOOKER: POLÍCIA INTERNACIONAL! O\n"
	.string "doutor está preso!\p"
	.string "Eu era aquela pedra ali. Você percebeu?$"

Sinnoh_Rota223_MonteDuro_EventScript_LegendHeatran::
	lock
	faceplayer
	goto_if_unset FLAG_SINNOH_TALE_MONTEDURO, Sinnoh_Rota223_MonteDuro_EventScript_LegendHeatran_Asleep
	setwildbattle SPECIES_HEATRAN, 65
	waitse
	playmoncry SPECIES_HEATRAN, CRY_MODE_ENCOUNTER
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
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, Sinnoh_Rota223_MonteDuro_EventScript_LegendHeatran_Fainted
	setflag FLAG_SINNOH_HIDE_HEATRAN
	release
	end

Sinnoh_Rota223_MonteDuro_EventScript_LegendHeatran_Fainted::
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	clearflag FLAG_SINNOH_HIDE_HEATRAN
	fadescreen FADE_FROM_BLACK
	msgbox Regions_Text_LegendFled, MSGBOX_DEFAULT
	release
	end

Sinnoh_Rota223_MonteDuro_EventScript_LegendHeatran_Asleep::
	msgbox Sinnoh_Rota223_MonteDuro_EventScript_LegendHeatran_Text, MSGBOX_DEFAULT
	release
	end

Sinnoh_Rota223_MonteDuro_EventScript_LegendHeatran_Text::
	.string "O magma borbulha. Alguém caminha pelo\n"
	.string "teto.$"

