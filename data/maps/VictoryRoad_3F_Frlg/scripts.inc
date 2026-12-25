VictoryRoad_3F_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, VictoryRoad_3F_OnLoad
	.byte 0

VictoryRoad_3F_OnLoad::
	call_if_ne VAR_MAP_SCENE_VICTORY_ROAD_3F, 100, VictoryRoad_3F_EventScript_SetRockBarrier
	end

VictoryRoad_3F_EventScript_SetRockBarrier::
	setmetatile 12, 12, METATILE_Cave_RockBarrier_Top, 1
	setmetatile 12, 13, METATILE_Cave_RockBarrier_Bottom, 1
	return

VictoryRoad_3F_EventScript_FloorSwitch::
	lockall
	goto_if_eq VAR_MAP_SCENE_VICTORY_ROAD_3F, 100, VictoryRoad_3F_EventScript_FloorSwitchAlreadyPressed
	setmetatile 12, 12, METATILE_Cave_Floor_Ledge_Top, 0
	setmetatile 12, 13, METATILE_Cave_Floor_Ledge_Bottom, 0
	playse SE_ICE_BREAK
	special DrawWholeMapView
	waitse
	copyobjectxytoperm LOCALID_VICTORY_ROAD_3F_BOULDER1
	copyobjectxytoperm LOCALID_VICTORY_ROAD_3F_BOULDER2
	setvar VAR_MAP_SCENE_VICTORY_ROAD_3F, 100
	releaseall
	end

VictoryRoad_3F_EventScript_FloorSwitchAlreadyPressed::
	releaseall
	end

VictoryRoad_3F_EventScript_George::
	trainerbattle_single TRAINER_COOLTRAINER_GEORGE, VictoryRoad_3F_Text_GeorgeIntro, VictoryRoad_3F_Text_GeorgeDefeat
	msgbox VictoryRoad_3F_Text_GeorgePostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_3F_EventScript_Colby::
	trainerbattle_single TRAINER_COOLTRAINER_COLBY, VictoryRoad_3F_Text_ColbyIntro, VictoryRoad_3F_Text_ColbyDefeat
	msgbox VictoryRoad_3F_Text_ColbyPostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_3F_EventScript_Caroline::
	trainerbattle_single TRAINER_COOLTRAINER_CAROLINE, VictoryRoad_3F_Text_CarolineIntro, VictoryRoad_3F_Text_CarolineDefeat
	msgbox VictoryRoad_3F_Text_CarolinePostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_3F_EventScript_Alexa::
	trainerbattle_single TRAINER_COOLTRAINER_ALEXA, VictoryRoad_3F_Text_AlexaIntro, VictoryRoad_3F_Text_AlexaDefeat
	msgbox VictoryRoad_3F_Text_AlexaPostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_3F_EventScript_Ray::
	trainerbattle_double TRAINER_COOL_COUPLE_RAY_TYRA, VictoryRoad_3F_Text_RayIntro, VictoryRoad_3F_Text_RayDefeat, VictoryRoad_3F_Text_RayNotEnoughMons
	msgbox VictoryRoad_3F_Text_RayPostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_3F_EventScript_Tyra::
	trainerbattle_double TRAINER_COOL_COUPLE_RAY_TYRA, VictoryRoad_3F_Text_TyraIntro, VictoryRoad_3F_Text_TyraDefeat, VictoryRoad_3F_Text_TyraNotEnoughMons
	msgbox VictoryRoad_3F_Text_TyraPostBattle, MSGBOX_AUTOCLOSE
	end

Text_DoubleEdgeTeach::
	.string "Tenha orgulho de si, pois atravessou a\n"
	.string "VICTORY ROAD lutando com coragem.\p"
	.string "Em homenagem ao seu feito, ensino\n"
	.string "DOUBLE-EDGE.\p"
	.string "Quer que eu ensine esse golpe?$"

Text_DoubleEdgeDeclined::
	.string "Ensino o golpe quando você quiser.$"

Text_DoubleEdgeWhichMon::
	.string "Qual POKéMON vai aprender\n"
	.string "DOUBLE-EDGE?$"

Text_DoubleEdgeTaught::
	.string "Mantenha essa garra na LIGA POKéMON!\p"
	.string "Parta para cima e nocauteie todo mundo!$"

VictoryRoad_3F_Text_GeorgeIntro::
	.string "Ouvi rumores sobre um prodígio.$"

VictoryRoad_3F_Text_GeorgeDefeat::
	.string "Os rumores eram verdadeiros!$"

VictoryRoad_3F_Text_GeorgePostBattle::
	.string "Então foi você quem venceu o GIOVANNI,\n"
	.string "da EQUIPE ROCKET?$"

VictoryRoad_3F_Text_AlexaIntro::
	.string "TREINADORES vivem em busca de\n"
	.string "adversários mais fortes.$"

VictoryRoad_3F_Text_AlexaDefeat::
	.string "Oh! Que força!$"

VictoryRoad_3F_Text_AlexaPostBattle::
	.string "É lutando batalhas difíceis que se fica\n"
	.string "forte.$"

VictoryRoad_3F_Text_CarolineIntro::
	.string "Vou mostrar o quanto você é bom. Só que\n"
	.string "não!$"

VictoryRoad_3F_Text_CarolineDefeat::
	.string "Que ódio!$"

VictoryRoad_3F_Text_CarolinePostBattle::
	.string "Foi você que me mostrou o quanto eu sou\n"
	.string "bom…$"

VictoryRoad_3F_Text_ColbyIntro::
	.string "Só os escolhidos passam por aqui!$"

VictoryRoad_3F_Text_ColbyDefeat::
	.string "Não acredito!$"

VictoryRoad_3F_Text_ColbyPostBattle::
	.string "Todos aqui estão indo para a LIGA\n"
	.string "POKéMON.\p"
	.string "Não baixe a guarda.$"

VictoryRoad_3F_Text_RayIntro::
	.string "RAY: Juntos, nós dois estamos\n"
	.string "destinados à grandeza!$"

VictoryRoad_3F_Text_RayDefeat::
	.string "RAY: Ridículo! Não pode ser!$"

VictoryRoad_3F_Text_RayPostBattle::
	.string "RAY: Você nos venceu. A grandeza\n"
	.string "continua distante…$"

VictoryRoad_3F_Text_RayNotEnoughMons::
	.string "RAY: Juntos, nós dois buscamos o topo.\p"
	.string "Você precisa trazer dois POKéMON para\n"
	.string "batalhar conosco.$"

VictoryRoad_3F_Text_TyraIntro::
	.string "TYRA: Queremos ser campeões juntos.$"

VictoryRoad_3F_Text_TyraDefeat::
	.string "TYRA: Ah, mas…$"

VictoryRoad_3F_Text_TyraPostBattle::
	.string "TYRA: Você me ensinou que o poder tem\n"
	.string "infinitas formas.$"

VictoryRoad_3F_Text_TyraNotEnoughMons::
	.string "TYRA: Não dá para nos enfrentar com um\n"
	.string "só POKéMON.$"

