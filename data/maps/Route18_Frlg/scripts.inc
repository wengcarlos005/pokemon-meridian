Route18_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route18_OnTransition
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, Route18_OnWarp
	.byte 0

Route18_OnTransition::
	call_if_eq VAR_MAP_SCENE_ROUTE16, 1, Route18_OnTransitionCyclingRoad
	end

Route18_OnTransitionCyclingRoad::
	setflag FLAG_SYS_ON_CYCLING_ROAD
	return

Route18_OnWarp::
	map_script_2 VAR_MAP_SCENE_ROUTE16, 1, Route18_OnWarpCyclingRoad
	.2byte 0

Route18_OnWarpCyclingRoad::
	special ForcePlayerOntoBike
	end

Route18_EventScript_RouteSign::
	msgbox Route18_Text_RouteSign, MSGBOX_SIGN
	end

Route18_EventScript_CyclingRoadSign::
	msgbox Route18_Text_CyclingRoadSign, MSGBOX_SIGN
	end

Route18_Text_WiltonIntro::
	.string "Sempre procuro POKéMON novos em cada\n"
	.string "matinho.$"

Route18_Text_WiltonDefeat::
	.string "Tch!$"

Route18_Text_WiltonPostBattle::
	.string "Queria ter uma BICICLETA!$"

Route18_Text_RamiroIntro::
	.string "Kurukkoo! O que achou do meu canto de\n"
	.string "pássaro?$"

Route18_Text_RamiroDefeat::
	.string "Fui mexer com você!$"

Route18_Text_RamiroPostBattle::
	.string "O mar é pertinho, então coleciono\n"
	.string "POKéMON marinhos no fim de semana.$"

Route18_Text_JacobIntro::
	.string "Este pedaço é meu! Fora daqui!$"

Route18_Text_JacobDefeat::
	.string "Droga!$"

Route18_Text_JacobPostBattle::
	.string "É meu lugar favorito para pegar\n"
	.string "POKéMON.$"

Route18_Text_RouteSign::
	.string "ROTA 18 CELADON CITY - FUCHSIA CITY$"

Route18_Text_CyclingRoadSign::
	.string "CICLOVIA Proibido andar a pé!$"

