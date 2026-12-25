SaffronCity_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SaffronCity_OnTransition
	.byte 0

SaffronCity_OnTransition::
	setworldmapflag FLAG_WORLD_MAP_SAFFRON_CITY
	call_if_unset FLAG_RESCUED_MR_FUJI, SaffronCity_EventScript_MoveDoorGuardGrunt
	end

SaffronCity_EventScript_MoveDoorGuardGrunt::
	setobjectxyperm LOCALID_SAFFRON_DOOR_GUARD_GRUNT, 33, 31
	return

SaffronCity_EventScript_RocketGrunt1::
	msgbox SaffronCity_Text_WhatDoYouWantGetLost, MSGBOX_NPC
	end

SaffronCity_EventScript_RocketGrunt2::
	msgbox SaffronCity_Text_BossTakeTownForTeamRocket, MSGBOX_NPC
	end

SaffronCity_EventScript_RocketGrunt3::
	msgbox SaffronCity_Text_DontGetDefiantOrIllHurtYou, MSGBOX_NPC
	end

SaffronCity_EventScript_RocketGrunt4::
	msgbox SaffronCity_Text_SaffronBelongsToTeamRocket, MSGBOX_NPC
	end

SaffronCity_EventScript_RocketGrunt5::
	msgbox SaffronCity_Text_CriminalLifeMakesMeFeelAlive, MSGBOX_NPC
	end

SaffronCity_EventScript_RocketGrunt6::
	msgbox SaffronCity_Text_WatchWhereYoureWalking, MSGBOX_NPC
	end

SaffronCity_EventScript_RocketGrunt7::
	msgbox SaffronCity_Text_WeCanExploitMonsAroundWorld, MSGBOX_NPC
	end

SaffronCity_EventScript_DoorGuardGrunt::
	lock
	goto_if_set FLAG_RESCUED_MR_FUJI, SaffronCity_EventScript_DoorGuardAsleep
	applymovement LOCALID_SAFFRON_DOOR_GUARD_GRUNT, Common_Movement_FacePlayer
	waitmovement 0
	msgbox SaffronCity_Text_ImASecurityGuard
	release
	end

SaffronCity_EventScript_DoorGuardAsleep::
	textcolor NPC_TEXT_COLOR_NEUTRAL
	msgbox SaffronCity_Text_HesTakingASnooze
	release
	end

SaffronCity_EventScript_WorkerM::
	msgbox SaffronCity_Text_YouBeatTeamRocket, MSGBOX_NPC
	end

SaffronCity_EventScript_Youngster::
	msgbox SaffronCity_Text_SafeToGoOutAgain, MSGBOX_NPC
	end

SaffronCity_EventScript_Lass::
	msgbox SaffronCity_Text_PeopleComingBackToSaffron, MSGBOX_NPC
	end

SaffronCity_EventScript_Boy::
	msgbox SaffronCity_Text_FlewHereOnPidgeot, MSGBOX_NPC
	end

SaffronCity_EventScript_Pidgeot::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_PIDGEOT, CRY_MODE_NORMAL
	msgbox SaffronCity_Text_Pidgeot
	waitmoncry
	release
	end

SaffronCity_EventScript_Man::
	msgbox SaffronCity_Text_SawRocketBossEscaping, MSGBOX_NPC
	end

SaffronCity_EventScript_CitySign::
	msgbox SaffronCity_Text_CitySign, MSGBOX_SIGN
	end

SaffronCity_EventScript_DojoSign::
	msgbox SaffronCity_Text_FightingDojo, MSGBOX_SIGN
	end

SaffronCity_EventScript_GymSign::
	lockall
	famechecker FAMECHECKER_SABRINA, 0
	msgbox SaffronCity_Text_GymSign
	releaseall
	end

SaffronCity_EventScript_TrainerTips1::
	msgbox SaffronCity_Text_FullHealCuresStatus, MSGBOX_SIGN
	end

SaffronCity_EventScript_TrainerTips2::
	msgbox SaffronCity_Text_GreatBallImprovedCatchRate, MSGBOX_SIGN
	end

SaffronCity_EventScript_SilphCoSign::
	msgbox SaffronCity_Text_SilphCoSign, MSGBOX_SIGN
	end

SaffronCity_EventScript_MrPsychicsHouseSign::
	msgbox SaffronCity_Text_MrPsychicsHouse, MSGBOX_SIGN
	end

SaffronCity_EventScript_SilphProductSign::
	msgbox SaffronCity_Text_SilphsLatestProduct, MSGBOX_SIGN
	end

SaffronCity_EventScript_TrainerFanClubSign::
	msgbox SaffronCity_Text_TrainerFanClubSign, MSGBOX_SIGN
	end

SaffronCity_Text_WhatDoYouWantGetLost::
	.string "O que você quer? Suma!$"

SaffronCity_Text_BossTakeTownForTeamRocket::
	.string "O CHEFE disse que vai tomar esta cidade\n"
	.string "em nome da EQUIPE ROCKET!$"

SaffronCity_Text_DontGetDefiantOrIllHurtYou::
	.string "Não me desafie! Ou vou ter que machucar\n"
	.string "você!$"

SaffronCity_Text_SaffronBelongsToTeamRocket::
	.string "SAFFRON é da EQUIPE ROCKET!$"

SaffronCity_Text_CriminalLifeMakesMeFeelAlive::
	.string "A vida de crime me faz sentir vivo!$"

SaffronCity_Text_WatchWhereYoureWalking::
	.string "Ai! Olhe por onde anda!$"

SaffronCity_Text_WeCanExploitMonsAroundWorld::
	.string "Com a SILPH sob controle, podemos\n"
	.string "explorar POKéMON no mundo todo!\p"
	.string "Vamos ficar podres de ricos, yeahah!$"

SaffronCity_Text_YouBeatTeamRocket::
	.string "Você venceu a EQUIPE ROCKET sem\n"
	.string "ajuda? Incrível!$"

SaffronCity_Text_SafeToGoOutAgain::
	.string "Oba! A EQUIPE ROCKET se foi! Dá para\n"
	.string "sair de novo!$"

SaffronCity_Text_PeopleComingBackToSaffron::
	.string "Muita gente fugiu quando os ROCKETS\n"
	.string "chegaram.\p"
	.string "Agora devem estar voltando para\n"
	.string "SAFFRON.$"

SaffronCity_Text_FlewHereOnPidgeot::
	.string "Vim voando no meu PIDGEOT quando li\n"
	.string "sobre a SILPH.\p"
	.string "Já acabou? Perdi a cobertura da\n"
	.string "imprensa…$"

SaffronCity_Text_Pidgeot::
	.string "PIDGEOT: Bi bibii!$"

SaffronCity_Text_SawRocketBossEscaping::
	.string "Vi o CHEFE dos ROCKETS fugindo do\n"
	.string "prédio da SILPH.$"

SaffronCity_Text_ImASecurityGuard::
	.string "Sou segurança.\p"
	.string "Não deixo entrar gente suspeita!$"

SaffronCity_Text_HesTakingASnooze::
	.string "… Ronc…\p"
	.string "Hah! Ele está tirando um cochilo!$"

SaffronCity_Text_CitySign::
	.string "SAFFRON CITY A Brilhante Terra Dourada\n"
	.string "do Comércio$"

SaffronCity_Text_FightingDojo::
	.string "DOJÔ DE LUTA$"

SaffronCity_Text_GymSign::
	.string "GINÁSIO POKéMON DE SAFFRON CITY\n"
	.string "LÍDER: SABRINA A Mestra dos POKéMON\l"
	.string "HPÍQUICOS!$"

SaffronCity_Text_FullHealCuresStatus::
	.string "DICAS DE TREINADOR\p"
	.string "FULL HEAL cura queimadura, paralisia,\n"
	.string "veneno, congelamento e sono.\p"
	.string "Custa um pouco mais, porém é mais\n"
	.string "prático do que comprar os outros itens.$"

SaffronCity_Text_GreatBallImprovedCatchRate::
	.string "DICAS DE TREINADOR\p"
	.string "A nova GREAT BALL tem mais chance de\n"
	.string "captura.\p"
	.string "Use-a em POKéMON difíceis de pegar.$"

SaffronCity_Text_SilphCoSign::
	.string "SEDE DA SILPH CO.$"

SaffronCity_Text_MrPsychicsHouse::
	.string "CASA DO SR. HPÍQUICO$"

SaffronCity_Text_SilphsLatestProduct::
	.string "O novo produto da SILPH! Lançamento a\n"
	.string "definir…$"

SaffronCity_Text_TrainerFanClubSign::
	.string "FÃ-CLUBE DE TREINADORES POKéMON\p"
	.string "Muitos TREINADORES rabiscaram o nome\n"
	.string "nesta placa.$"

SaffronCity_Text_HowCanClubNotRecognizeLance::
	.string "Este FÃ-CLUBE… Ninguém aqui entende\n"
	.string "nada!\p"
	.string "Como não reconhecem o brilho do LANCE?\p"
	.string "Ele luta pela justiça! É frio e, ao mesmo\n"
	.string "tempo, ardente! O LANCE é o maior!$"

