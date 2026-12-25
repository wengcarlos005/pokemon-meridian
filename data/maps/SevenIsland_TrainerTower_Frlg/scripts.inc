SevenIsland_TrainerTower_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SevenIsland_TrainerTower_OnTransition
	.byte 0

SevenIsland_TrainerTower_OnTransition::
	setvar VAR_MAP_SCENE_TRAINER_TOWER, 0
	end

SevenIsland_TrainerTower_EventScript_TrainerTowerSign::
	msgbox SevenIsland_TrainerTower_Text_TrainerTowerSign, MSGBOX_SIGN
	end

SevenIsland_TrainerTower_EventScript_TrainerTowerAheadSign::
	msgbox SevenIsland_TrainerTower_Text_TrainerTowerAhead, MSGBOX_SIGN
	end

SevenIsland_TrainerTower_Text_DarioIntro::
	.string "Senti você se aproximar.$"

SevenIsland_TrainerTower_Text_DarioDefeat::
	.string "Desista…$"

SevenIsland_TrainerTower_Text_DarioPostBattle::
	.string "Sinto que no futuro você encontrará\n"
	.string "muita gente.\p"
	.string "Um estranho poder vai unir vocês.$"

SevenIsland_TrainerTower_Text_RodetteIntro::
	.string "Em algum lugar desta ilha dormem\n"
	.string "POKéMON peculiares.$"

SevenIsland_TrainerTower_Text_RodetteDefeat::
	.string "Que TREINADOR incrível!$"

SevenIsland_TrainerTower_Text_RodettePostBattle::
	.string "Em algum lugar desta ilha dormem\n"
	.string "POKéMON peculiares.\p"
	.string "Será que esperam por você?$"

SevenIsland_TrainerTower_Text_TrainerTowerSign::
	.string "ENTRADA DA TORRE DOS TREINADORES\n"
	.string "Encarem o Desafio!$"

SevenIsland_TrainerTower_Text_TrainerTowerAhead::
	.string "TORRE DOS TREINADORES LOGO À FRENTE$"

