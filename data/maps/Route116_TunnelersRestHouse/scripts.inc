Route116_TunnelersRestHouse_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route116_TunnelersRestHouse_OnTransition
	.byte 0

Route116_TunnelersRestHouse_OnTransition:
	setflag FLAG_LANDMARK_TUNNELERS_REST_HOUSE
	end

Route116_TunnelersRestHouse_EventScript_Tunneler1::
	msgbox Route116_TunnelersRestHouse_Text_WeHadToStopBoring, MSGBOX_NPC
	end

Route116_TunnelersRestHouse_EventScript_Tunneler2::
	msgbox Route116_TunnelersRestHouse_Text_ManDiggingHisWayToVerdanturf, MSGBOX_NPC
	end

Route116_TunnelersRestHouse_EventScript_Tunneler3::
	lock
	faceplayer
	goto_if_set FLAG_RUSTURF_TUNNEL_OPENED, Route116_TunnelersRestHouse_EventScript_TunnelOpened
	msgbox Route116_TunnelersRestHouse_Text_GetToVerdanturfWithoutTunnel, MSGBOX_DEFAULT
	release
	end

Route116_TunnelersRestHouse_EventScript_TunnelOpened::
	msgbox Route116_TunnelersRestHouse_Text_TunnelHasGoneThrough, MSGBOX_DEFAULT
	release
	end

Route116_TunnelersRestHouse_Text_WeHadToStopBoring:
	.string "Aquele RUSTURF TUNNEL ali…\p"
	.string "No começo, uma equipe enorme furava a\n"
	.string "rocha com máquinas modernas. Mas\l"
	.string "tivemos que parar.\p"
	.string "Íamos prejudicar os POKéMON selvagens\n"
	.string "da área.\p"
	.string "Então só nos resta ficar aqui à toa.$"

Route116_TunnelersRestHouse_Text_ManDiggingHisWayToVerdanturf:
	.string "Há um homem cavando sozinho até\n"
	.string "VERDANTURF. Está desesperado para\l"
	.string "chegar lá.\p"
	.string "Ele diz que, cavando aos poucos e sem\n"
	.string "máquinas, não incomoda os POKéMON nem\l"
	.string "faz mal à natureza.\p"
	.string "Será que já conseguiu?$"

Route116_TunnelersRestHouse_Text_GetToVerdanturfWithoutTunnel:
	.string "Para ir a VERDANTURF sem este TÚNEL,\n"
	.string "seria preciso cruzar o mar até DEWFORD,\l"
	.string "navegar até SLATEPORT e passar por\l"
	.string "MAUVILLE.$"

Route116_TunnelersRestHouse_Text_TunnelHasGoneThrough:
	.string "Soube? O TÚNEL até VERDANTURF ficou\n"
	.string "pronto!\p"
	.string "Às vezes, se a gente deseja com força,\n"
	.string "os sonhos se realizam.$"

