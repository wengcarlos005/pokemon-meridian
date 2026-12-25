SilphCo_6F_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, SilphCo_6F_OnLoad
	.byte 0

SilphCo_6F_OnLoad::
	call_if_unset FLAG_SILPH_6F_DOOR, EventScript_Close6FDoor
	end

SilphCo_6F_EventScript_WorkerM2::
	lock
	faceplayer
	goto_if_ge VAR_MAP_SCENE_SILPH_CO_11F, 1, SilphCo_6F_EventScript_WorkerM2RocketsGone
	msgbox SilphCo_6F_Text_TargetedSilphForOurMonProducts
	release
	end

SilphCo_6F_EventScript_WorkerM2RocketsGone::
	msgbox SilphCo_6F_Text_ComeWorkForSilphWhenYoureOlder
	release
	end

SilphCo_6F_EventScript_WorkerM3::
	lock
	faceplayer
	goto_if_ge VAR_MAP_SCENE_SILPH_CO_11F, 1, SilphCo_6F_EventScript_WorkerM3RocketsGone
	msgbox SilphCo_6F_Text_RocketsTookOverBuilding
	release
	end

SilphCo_6F_EventScript_WorkerM3RocketsGone::
	msgbox SilphCo_6F_Text_BetterGetBackToWork
	release
	end

SilphCo_6F_EventScript_WorkerM1::
	lock
	faceplayer
	goto_if_ge VAR_MAP_SCENE_SILPH_CO_11F, 1, SilphCo_6F_EventScript_WorkerM1RocketsGone
	msgbox SilphCo_6F_Text_HelpMePlease
	release
	end

SilphCo_6F_EventScript_WorkerM1RocketsGone::
	msgbox SilphCo_6F_Text_WeGotEngaged
	release
	end

SilphCo_6F_EventScript_WorkerF1::
	lock
	faceplayer
	goto_if_ge VAR_MAP_SCENE_SILPH_CO_11F, 1, SilphCo_6F_EventScript_WorkerF1RocketsGone
	msgbox SilphCo_6F_Text_ThatManIsSuchACoward
	release
	end

SilphCo_6F_EventScript_WorkerF1RocketsGone::
	msgbox SilphCo_6F_Text_NeedsMeToLookAfterHim
	release
	end

SilphCo_6F_EventScript_WorkerF2::
	lock
	faceplayer
	goto_if_ge VAR_MAP_SCENE_SILPH_CO_11F, 1, SilphCo_6F_EventScript_WorkerF2RocketsGone
	msgbox SilphCo_6F_Text_RocketsTryingToConquerWorld
	release
	end

SilphCo_6F_EventScript_WorkerF2RocketsGone::
	msgbox SilphCo_6F_Text_RocketsRanAwayBecauseOfYou
	release
	end

SilphCo_6F_EventScript_FloorSign::
	msgbox SilphCo_6F_Text_FloorSign, MSGBOX_SIGN
	end

SilphCo_6F_EventScript_Taylor::
	trainerbattle_single TRAINER_SCIENTIST_TAYLOR, SilphCo_6F_Text_TaylorIntro, SilphCo_6F_Text_TaylorDefeat
	msgbox SilphCo_6F_Text_TaylorPostBattle, MSGBOX_AUTOCLOSE
	end

SilphCo_6F_EventScript_Grunt1::
	trainerbattle_single TRAINER_TEAM_ROCKET_GRUNT_30, SilphCo_6F_Text_Grunt1Intro, SilphCo_6F_Text_Grunt1Defeat
	msgbox SilphCo_6F_Text_Grunt1PostBattle, MSGBOX_AUTOCLOSE
	end

SilphCo_6F_EventScript_Grunt2::
	trainerbattle_single TRAINER_TEAM_ROCKET_GRUNT_31, SilphCo_6F_Text_Grunt2Intro, SilphCo_6F_Text_Grunt2Defeat
	msgbox SilphCo_6F_Text_Grunt2PostBattle, MSGBOX_AUTOCLOSE
	end

SilphCo_6F_Text_RocketsTookOverBuilding::
	.string "Os ROCKETS vieram e tomaram o prédio!$"

SilphCo_6F_Text_BetterGetBackToWork::
	.string "Bom, de volta ao trabalho.$"

SilphCo_6F_Text_HelpMePlease::
	.string "Ai, ai, ai. Me ajude, por favor!$"

SilphCo_6F_Text_WeGotEngaged::
	.string "Nós ficamos noivos. Heheh!$"

SilphCo_6F_Text_ThatManIsSuchACoward::
	.string "Esse homem do meu lado… É um covarde!$"

SilphCo_6F_Text_NeedsMeToLookAfterHim::
	.string "Ele é tão indefeso que precisa de\n"
	.string "alguém como eu para cuidar dele.$"

SilphCo_6F_Text_RocketsTryingToConquerWorld::
	.string "A EQUIPE ROCKET quer conquistar o\n"
	.string "mundo com POKéMON.$"

SilphCo_6F_Text_RocketsRanAwayBecauseOfYou::
	.string "A EQUIPE ROCKET fugiu, e foi tudo\n"
	.string "graças a você!$"

SilphCo_6F_Text_TargetedSilphForOurMonProducts::
	.string "Devem ter atacado a SILPH pelos nossos\n"
	.string "produtos para POKéMON.$"

SilphCo_6F_Text_ComeWorkForSilphWhenYoureOlder::
	.string "Venha trabalhar na SILPH quando\n"
	.string "crescer.$"

SilphCo_6F_Text_Grunt1Intro::
	.string "Sou um dos quatro IRMÃOS ROCKET!$"

SilphCo_6F_Text_Grunt1Defeat::
	.string "Meu fogo apagou!$"

SilphCo_6F_Text_Grunt1PostBattle::
	.string "Não importa! Meus irmãos vão me vingar!$"

SilphCo_6F_Text_TaylorIntro::
	.string "Aquele PRESIDENTE miserável!\p"
	.string "Bem feito, por ter me mandado para a\n"
	.string "FILIAL DE TIKSI!\p"
	.string "Foi por isso que a EQUIPE ROCKET veio\n"
	.string "atrás de nós, tenho certeza!$"

SilphCo_6F_Text_TaylorDefeat::
	.string "Poxa!$"

SilphCo_6F_Text_TaylorPostBattle::
	.string "FILIAL DE TIKSI? Fica no fim do mundo,\n"
	.string "na Rússia!$"

SilphCo_6F_Text_Grunt2Intro::
	.string "Você ousa trair a EQUIPE ROCKET?$"

SilphCo_6F_Text_Grunt2Defeat::
	.string "Traidor!$"

SilphCo_6F_Text_Grunt2PostBattle::
	.string "Quem defende a justiça trai a nós, os\n"
	.string "maus!$"

SilphCo_6F_Text_FloorSign::
	.string "SEDE DA SILPH CO. 6A$"

