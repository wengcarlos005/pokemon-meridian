PacifidlogTown_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, PacifidlogTown_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, PacifidlogTown_OnResume
	.byte 0

PacifidlogTown_OnTransition:
	setflag FLAG_VISITED_PACIFIDLOG_TOWN
	end

PacifidlogTown_OnResume:
	setstepcallback STEP_CB_PACIFIDLOG_BRIDGE
	end

PacifidlogTown_EventScript_NinjaBoy::
	msgbox PacifidlogTown_Text_NeatHousesOnWater, MSGBOX_NPC
	end

PacifidlogTown_EventScript_Girl::
	msgbox PacifidlogTown_Text_FastRunningCurrent, MSGBOX_NPC
	end

PacifidlogTown_EventScript_Fisherman::
	msgbox PacifidlogTown_Text_SkyPillarTooScary, MSGBOX_NPC
	end

PacifidlogTown_EventScript_TownSign::
	msgbox PacifidlogTown_Text_TownSign, MSGBOX_SIGN
	end

PacifidlogTown_Text_FastRunningCurrent:
	.string "O mar entre PACIFIDLOG e SLATEPORT tem\n"
	.string "uma corrente rápida.\p"
	.string "Se usar SURF, você pode acabar\n"
	.string "arrastado para outro lugar.$"

PacifidlogTown_Text_NeatHousesOnWater:
	.string "Viu que legal? Estas casas ficam na\n"
	.string "água!\p"
	.string "Eu nasci aqui!$"

PacifidlogTown_Text_SkyPillarTooScary:
	.string "O SKY PILLAR?\p"
	.string "…Ah, deve ser aquela torre alta, alta,\n"
	.string "mais adiante.\p"
	.string "Eu é que não subiria. Dá medo ir tão\n"
	.string "alto.\p"
	.string "A vida no nível do mar, em PACIFIDLOG,\n"
	.string "me basta.$"

PacifidlogTown_Text_TownSign:
	.string "PACIFIDLOG TOWN\p"
	.string "“Onde o sol da manhã sorri sobre as\n"
	.string "águas.”$"

