SilphCo_2F_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, SilphCo_2F_OnLoad
	.byte 0

SilphCo_2F_OnLoad::
	call_if_unset FLAG_SILPH_2F_DOOR_1, EventScript_Close2FDoor1
	call_if_unset FLAG_SILPH_2F_DOOR_2, EventScript_Close2FDoor2
	end

SilphCo_2F_EventScript_ThunderWaveTutor::
	goto EventScript_ThunderWaveTutor
	end

SilphCo_2F_EventScript_FloorSign::
	msgbox SilphCo_2F_Text_FloorSign, MSGBOX_SIGN
	end

SilphCo_2F_EventScript_Connor::
	trainerbattle_single TRAINER_SCIENTIST_CONNOR, SilphCo_2F_Text_ConnorIntro, SilphCo_2F_Text_ConnorDefeat
	msgbox SilphCo_2F_Text_ConnorPostBattle, MSGBOX_AUTOCLOSE
	end

SilphCo_2F_EventScript_Jerry::
	trainerbattle_single TRAINER_SCIENTIST_JERRY, SilphCo_2F_Text_JerryIntro, SilphCo_2F_Text_JerryDefeat
	msgbox SilphCo_2F_Text_JerryPostBattle, MSGBOX_AUTOCLOSE
	end

SilphCo_2F_EventScript_Grunt1::
	trainerbattle_single TRAINER_TEAM_ROCKET_GRUNT_23, SilphCo_2F_Text_Grunt1Intro, SilphCo_2F_Text_Grunt1Defeat
	msgbox SilphCo_2F_Text_Grunt1PostBattle, MSGBOX_AUTOCLOSE
	end

SilphCo_2F_EventScript_Grunt2::
	trainerbattle_single TRAINER_TEAM_ROCKET_GRUNT_24, SilphCo_2F_Text_Grunt2Intro, SilphCo_2F_Text_Grunt2Defeat
	msgbox SilphCo_2F_Text_Grunt2PostBattle, MSGBOX_AUTOCLOSE
	end

SilphCo_2F_Text_ConnorIntro::
	.string "Socorro! Sou funcionário da SILPH.$"

SilphCo_2F_Text_ConnorDefeat::
	.string "Como soube que eu era um ROCKET?$"

SilphCo_2F_Text_ConnorPostBattle::
	.string "Trabalho para a SILPH e para a EQUIPE\n"
	.string "ROCKET.$"

SilphCo_2F_Text_JerryIntro::
	.string "É proibido entrar aqui! Vá para casa!$"

SilphCo_2F_Text_JerryDefeat::
	.string "Você é bom.$"

SilphCo_2F_Text_JerryPostBattle::
	.string "Consegue resolver o labirinto daqui?\n"
	.string "Não é fácil, viu!$"

SilphCo_2F_Text_Grunt1Intro::
	.string "Criança não entra aqui!$"

SilphCo_2F_Text_Grunt1Defeat::
	.string "Que dureza!$"

SilphCo_2F_Text_Grunt1PostBattle::
	.string "As placas em forma de losango são\n"
	.string "blocos de teleporte.\p"
	.string "São o transporte deste prédio de alta\n"
	.string "tecnologia.$"

SilphCo_2F_Text_Grunt2Intro::
	.string "Ei, você! O que está fazendo aqui?$"

SilphCo_2F_Text_Grunt2Defeat::
	.string "Vacilei!$"

SilphCo_2F_Text_Grunt2PostBattle::
	.string "A SILPH CO. será parceira da EQUIPE\n"
	.string "ROCKET!$"

Text_ThunderWaveTeach::
	.string "Aaah! Não! Pare! Socorro!\p"
	.string "Ah, você não é da EQUIPE ROCKET.\n"
	.string "Desculpe, eu pensei…\p"
	.string "Você me perdoa se eu ensinar o golpe\n"
	.string "THUNDER WAVE?$"

Text_ThunderWaveDeclined::
	.string "Ah… Mas THUNDER WAVE é tão útil…$"

Text_ThunderWaveWhichMon::
	.string "Qual POKéMON vai aprender THUNDER\n"
	.string "WAVE?$"

Text_ThunderWaveTaught::
	.string "THUNDER WAVE causa paralisia no alvo.\p"
	.string "Um POKéMON paralisado pode não\n"
	.string "conseguir se mover na batalha.\p"
	.string "É um golpe ELÉTRICO, então não\n"
	.string "funciona em alguns POKéMON.$"

SilphCo_2F_Text_FloorSign::
	.string "SEDE DA SILPH CO. 2A$"

