SilphCo_8F_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, SilphCo_8F_OnLoad
	.byte 0

SilphCo_8F_OnLoad::
	call_if_unset FLAG_SILPH_8F_DOOR, EventScript_Close8FDoor
	end

SilphCo_8F_EventScript_WorkerM::
	lock
	faceplayer
	goto_if_ge VAR_MAP_SCENE_SILPH_CO_11F, 1, SilphCo_8F_EventScript_WorkerMRocketsGone
	msgbox SilphCo_8F_Text_WonderIfSilphIsFinished
	release
	end

SilphCo_8F_EventScript_WorkerMRocketsGone::
	msgbox SilphCo_8F_Text_ThanksForSavingUs
	release
	end

SilphCo_8F_EventScript_FloorSign::
	msgbox SilphCo_8F_Text_FloorSign, MSGBOX_SIGN
	end

SilphCo_8F_EventScript_Parker::
	trainerbattle_single TRAINER_SCIENTIST_PARKER, SilphCo_8F_Text_ParkerIntro, SilphCo_8F_Text_ParkerDefeat
	msgbox SilphCo_8F_Text_ParkerPostBattle, MSGBOX_AUTOCLOSE
	end

SilphCo_8F_EventScript_Grunt1::
	trainerbattle_single TRAINER_TEAM_ROCKET_GRUNT_32, SilphCo_8F_Text_Grunt1Intro, SilphCo_8F_Text_Grunt1Defeat
	msgbox SilphCo_8F_Text_Grunt1PostBattle, MSGBOX_AUTOCLOSE
	end

SilphCo_8F_EventScript_Grunt2::
	trainerbattle_single TRAINER_TEAM_ROCKET_GRUNT_36, SilphCo_8F_Text_Grunt2Intro, SilphCo_8F_Text_Grunt2Defeat
	msgbox SilphCo_8F_Text_Grunt2PostBattle, MSGBOX_AUTOCLOSE
	end

SilphCo_8F_Text_WonderIfSilphIsFinished::
	.string "Será o fim da SILPH…?$"

SilphCo_8F_Text_ThanksForSavingUs::
	.string "Obrigado por nos salvar!$"

SilphCo_8F_Text_Grunt1Intro::
	.string "Você não passa daqui!$"

SilphCo_8F_Text_Grunt1Defeat::
	.string "Faltou garra!$"

SilphCo_8F_Text_Grunt1PostBattle::
	.string "Se não voltar… vou chamar reforços!$"

SilphCo_8F_Text_ParkerIntro::
	.string "Você está nos causando problemas!$"

SilphCo_8F_Text_ParkerDefeat::
	.string "Hein? Perdi?$"

SilphCo_8F_Text_ParkerPostBattle::
	.string "E então, o que achou do labirinto do\n"
	.string "PRÉDIO DA SILPH?$"

SilphCo_8F_Text_Grunt2Intro::
	.string "Sou um dos quatro IRMÃOS ROCKET!$"

SilphCo_8F_Text_Grunt2Defeat::
	.string "Uuh! Ah, irmãos!$"

SilphCo_8F_Text_Grunt2PostBattle::
	.string "Vou deixar você com meus irmãos.$"

SilphCo_8F_Text_FloorSign::
	.string "SEDE DA SILPH CO. 8A$"

SilphCo_8F_Text_ToRocketBossMonsAreTools::
	.string "O CHEFE da EQUIPE ROCKET é muito cruel!\p"
	.string "Para ele, POKéMON são só ferramentas.\p"
	.string "O que vai acontecer se esse tirano\n"
	.string "tomar a nossa empresa…$"
