SilphCo_5F_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, SilphCo_5F_OnLoad
	.byte 0

SilphCo_5F_OnLoad::
	call_if_unset FLAG_SILPH_5F_DOOR_1, EventScript_Close5FDoor1
	call_if_unset FLAG_SILPH_5F_DOOR_2, EventScript_Close5FDoor2
	call_if_unset FLAG_SILPH_5F_DOOR_3, EventScript_Close5FDoor3
	end

SilphCo_5F_EventScript_WorkerM::
	lock
	faceplayer
	goto_if_ge VAR_MAP_SCENE_SILPH_CO_11F, 1, SilphCo_5F_EventScript_WorkerMRocketsGone
	msgbox SilphCo_5F_Text_RocketsInUproarAboutIntruder
	release
	end

SilphCo_5F_EventScript_WorkerMRocketsGone::
	msgbox SilphCo_5F_Text_YoureOurHeroThankYou
	release
	end

SilphCo_5F_EventScript_PokemonReport1::
	msgbox SilphCo_5F_Text_PorygonFirstVRMon, MSGBOX_SIGN
	end

SilphCo_5F_EventScript_PokemonReport2::
	msgbox SilphCo_5F_Text_Over350TechniquesConfirmed, MSGBOX_SIGN
	end

SilphCo_5F_EventScript_PokemonReport3::
	msgbox SilphCo_5F_Text_SomeMonsEvolveWhenTraded, MSGBOX_SIGN
	end

SilphCo_5F_EventScript_FloorSign::
	msgbox SilphCo_5F_Text_FloorSign, MSGBOX_SIGN
	end

SilphCo_5F_EventScript_Beau::
	trainerbattle_single TRAINER_SCIENTIST_BEAU, SilphCo_5F_Text_BeauIntro, SilphCo_5F_Text_BeauDefeat
	msgbox SilphCo_5F_Text_BeauPostBattle, MSGBOX_AUTOCLOSE
	end

SilphCo_5F_EventScript_Grunt1::
	trainerbattle_single TRAINER_TEAM_ROCKET_GRUNT_28, SilphCo_5F_Text_Grunt1Intro, SilphCo_5F_Text_Grunt1Defeat
	msgbox SilphCo_5F_Text_Grunt1PostBattle, MSGBOX_AUTOCLOSE
	end

SilphCo_5F_EventScript_Grunt2::
	trainerbattle_single TRAINER_TEAM_ROCKET_GRUNT_29, SilphCo_5F_Text_Grunt2Intro, SilphCo_5F_Text_Grunt2Defeat
	msgbox SilphCo_5F_Text_Grunt2PostBattle, MSGBOX_AUTOCLOSE
	end

SilphCo_5F_EventScript_Dalton::
	trainerbattle_single TRAINER_JUGGLER_DALTON, SilphCo_5F_Text_DaltonIntro, SilphCo_5F_Text_DaltonDefeat
	msgbox SilphCo_5F_Text_DaltonPostBattle, MSGBOX_AUTOCLOSE
	end

SilphCo_5F_Text_RocketsInUproarAboutIntruder::
	.string "A EQUIPE ROCKET está em alvoroço por\n"
	.string "causa de um intruso.\p"
	.string "É você, não é?$"

SilphCo_5F_Text_YoureOurHeroThankYou::
	.string "A EQUIPE ROCKET fugiu! Você salvou a\n"
	.string "gente! Obrigado!$"

SilphCo_5F_Text_Grunt1Intro::
	.string "Ouvi dizer que tinha uma criança\n"
	.string "andando por aqui.$"

SilphCo_5F_Text_Grunt1Defeat::
	.string "Bum!$"

SilphCo_5F_Text_Grunt1PostBattle::
	.string "Não é esperto arrumar briga com a\n"
	.string "EQUIPE ROCKET!$"

SilphCo_5F_Text_BeauIntro::
	.string "Neste andar estudamos a tecnologia das\n"
	.string "POKé BOLAS.$"

SilphCo_5F_Text_BeauDefeat::
	.string "Droga! Que raiva!$"

SilphCo_5F_Text_BeauPostBattle::
	.string "Criamos a POKé BOLA suprema, que\n"
	.string "captura qualquer coisa.$"

SilphCo_5F_Text_DaltonIntro::
	.string "O quêêê?\p"
	.string "Não devia haver crianças aqui!$"

SilphCo_5F_Text_DaltonDefeat::
	.string "Minha nossa!$"

SilphCo_5F_Text_DaltonPostBattle::
	.string "Você só está no 5º andar. Falta muito\n"
	.string "até meu CHEFE!$"

SilphCo_5F_Text_Grunt2Intro::
	.string "Mostre respeito pela EQUIPE ROCKET!$"

SilphCo_5F_Text_Grunt2Defeat::
	.string "Cof… Cof…$"

SilphCo_5F_Text_Grunt2PostBattle::
	.string "Por falar nisso…\p"
	.string "KOFFING evolui para WEEZING!$"

SilphCo_5F_Text_PorygonFirstVRMon::
	.string "É um RELATÓRIO POKéMON!\p"
	.string "O LABORATÓRIO POKéMON criou PORYGON, o\n"
	.string "primeiro POKéMON virtual.$"

SilphCo_5F_Text_Over350TechniquesConfirmed::
	.string "É um RELATÓRIO POKéMON!\p"
	.string "Já foram confirmados centenas de\n"
	.string "golpes POKéMON.$"

SilphCo_5F_Text_SomeMonsEvolveWhenTraded::
	.string "É um RELATÓRIO POKéMON!\p"
	.string "Foi confirmado que alguns POKéMON\n"
	.string "evoluem ao serem trocados.$"

SilphCo_5F_Text_FloorSign::
	.string "SEDE DA SILPH CO. 5A$"

SilphCo_5F_Text_RocketBossLookingForStrongMons::
	.string "Aqueles bandidos que tomaram o prédio…\p"
	.string "O CHEFE deles disse que procurava\n"
	.string "POKéMON fortes.\p"
	.string "Espero que o nosso PRESIDENTE esteja\n"
	.string "bem…$"
