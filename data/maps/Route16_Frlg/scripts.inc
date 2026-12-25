Route16_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, Route16_OnResume
	map_script MAP_SCRIPT_ON_TRANSITION, Route16_OnTransition
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, Route16_OnWarp
	.byte 0

Route16_OnResume::
	call_if_set FLAG_SYS_CTRL_OBJ_DELETE, Route16_EventScript_RemoveSnorlax
	end

Route16_EventScript_RemoveSnorlax::
	removeobject VAR_LAST_TALKED
	return

Route16_OnTransition::
	call_if_eq VAR_MAP_SCENE_ROUTE16, 1, Route16_OnTransitionCyclingRoad
	end

Route16_OnTransitionCyclingRoad::
	setflag FLAG_SYS_ON_CYCLING_ROAD
	return

Route16_OnWarp::
	map_script_2 VAR_MAP_SCENE_ROUTE16, 1, Route16_OnWarpCyclingRoad
	.2byte 0

Route16_OnWarpCyclingRoad::
	special ForcePlayerOntoBike
	end

Route16_EventScript_Snorlax::
	lock
	faceplayer
	goto_if_unset FLAG_GOT_POKE_FLUTE, Route16_EventScript_SnorlaxNoPokeFlute
	msgbox Text_WantToUsePokeFlute, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Route16_EventScript_DontUsePokeFlute
	call EventScript_AwakenSnorlax
	setwildbattle SPECIES_SNORLAX, 30
	waitse
	playmoncry SPECIES_SNORLAX, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	setflag FLAG_HIDE_ROUTE_16_SNORLAX
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	dowildbattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, Route16_EventScript_FoughtSnorlax
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, Route16_EventScript_FoughtSnorlax
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, Route16_EventScript_FoughtSnorlax
	release
	end

Route16_EventScript_DontUsePokeFlute::
	release
	end

Route16_EventScript_FoughtSnorlax::
	msgbox Text_SnorlaxReturnedToMountains
	release
	end

Route16_EventScript_SnorlaxNoPokeFlute::
	msgbox Route16_Text_MonSprawledOutInSlumber
	release
	end

Route16_EventScript_CyclingRoadSign::
	msgbox Route16_Text_CyclingRoadSign, MSGBOX_SIGN
	end

Route16_EventScript_RouteSign::
	msgbox Route16_Text_RouteSign, MSGBOX_SIGN
	end

Route16_Text_LaoIntro::
	.string "O que você quer?$"

Route16_Text_LaoDefeat::
	.string "Não ouse rir!$"

Route16_Text_LaoPostBattle::
	.string "A gente gosta de ficar aqui. Algum\n"
	.string "problema?$"

Route16_Text_KojiIntro::
	.string "Bela BICICLETA! Passe para cá!$"

Route16_Text_KojiDefeat::
	.string "Nocaute!$"

Route16_Text_KojiPostBattle::
	.string "Esquece, quem precisa da sua\n"
	.string "BICICLETA!$"

Route16_Text_LukeIntro::
	.string "Venha brincar, ratinho!$"

Route16_Text_LukeDefeat::
	.string "Seu rato!$"

Route16_Text_LukePostBattle::
	.string "Odeio perder! Saia da minha frente!$"

Route16_Text_HideoIntro::
	.string "Ei, você esbarrou em mim!$"

Route16_Text_HideoDefeat::
	.string "Cabum!$"

Route16_Text_HideoPostBattle::
	.string "A gente vai continuar por aqui, goste\n"
	.string "você ou não.\p"
	.string "Dá para ir de FUCHSIA a VERMILION pela\n"
	.string "costa.$"

Route16_Text_CamronIntro::
	.string "Estou com fome e de mau humor! Preciso\n"
	.string "de um saco de pancadas!$"

Route16_Text_CamronDefeat::
	.string "Ruim, ruim, ruim!$"

Route16_Text_CamronPostBattle::
	.string "Se é para ter POKéMON, que sejam\n"
	.string "ferozes.\p"
	.string "Com eles, acabo com meus inimigos.$"

Route16_Text_RubenIntro::
	.string "Ei, você! Vamos nos divertir!$"

Route16_Text_RubenDefeat::
	.string "Não me irrite!$"

Route16_Text_RubenPostBattle::
	.string "Minha diversão é perturbar os outros\n"
	.string "com meus POKéMON fedidos.\p"
	.string "São ótimos para assustar. E também\n"
	.string "mordem.$"

Route16_Text_MonSprawledOutInSlumber::
	.string "Um POKéMON está esparramado, num sono\n"
	.string "profundo e gostoso.$"

Route16_Text_CyclingRoadSign::
	.string "Aproveite a descida! CICLOVIA$"

Route16_Text_RouteSign::
	.string "ROTA 16 CELADON CITY - FUCHSIA CITY$"

Route16_Text_JedIntro::
	.string "JED: Nosso amor não tem limites.\n"
	.string "Estamos apaixonados, e dá para ver!$"

Route16_Text_JedDefeat::
	.string "JED: Ah, não! Meu amor me viu perder!$"

Route16_Text_JedPostBattle::
	.string "JED: Escute, LEA. Você precisa se\n"
	.string "concentrar menos em mim.$"

Route16_Text_JedNotEnoughMons::
	.string "JED: Você só tem um POKéMON? Não há\n"
	.string "amor no seu coração?$"

Route16_Text_LeaIntro::
	.string "LEA: Às vezes, a força do nosso amor me\n"
	.string "assusta.$"

Route16_Text_LeaDefeat::
	.string "LEA: Ahh! Mas o JED é lindo até quando\n"
	.string "perde!$"

Route16_Text_LeaPostBattle::
	.string "LEA: Ehehe, desculpe. O JED é tão lindo.$"

Route16_Text_LeaNotEnoughMons::
	.string "LEA: Ah, você não tem dois POKéMON?\p"
	.string "Você e seu POKéMON não se sentem\n"
	.string "sozinhos?$"
