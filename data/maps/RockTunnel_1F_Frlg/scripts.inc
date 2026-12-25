RockTunnel_1F_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, RockTunnel_1F_OnTransition
	.byte 0

RockTunnel_1F_OnTransition::
	setworldmapflag FLAG_WORLD_MAP_ROCK_TUNNEL_1F
	end

RockTunnel_1F_EventScript_RouteSign::
	msgbox RockTunnel_1F_Text_RouteSign, MSGBOX_SIGN
	end

RockTunnel_1F_EventScript_Lenny::
	trainerbattle_single TRAINER_HIKER_LENNY, RockTunnel_1F_Text_LennyIntro, RockTunnel_1F_Text_LennyDefeat
	msgbox RockTunnel_1F_Text_LennyPostBattle, MSGBOX_AUTOCLOSE
	end

RockTunnel_1F_EventScript_Oliver::
	trainerbattle_single TRAINER_HIKER_OLIVER, RockTunnel_1F_Text_OliverIntro, RockTunnel_1F_Text_OliverDefeat
	msgbox RockTunnel_1F_Text_OliverPostBattle, MSGBOX_AUTOCLOSE
	end

RockTunnel_1F_EventScript_Lucas::
	trainerbattle_single TRAINER_HIKER_LUCAS, RockTunnel_1F_Text_LucasIntro, RockTunnel_1F_Text_LucasDefeat
	msgbox RockTunnel_1F_Text_LucasPostBattle, MSGBOX_AUTOCLOSE
	end

RockTunnel_1F_EventScript_Ashton::
	trainerbattle_single TRAINER_POKEMANIAC_ASHTON, RockTunnel_1F_Text_AshtonIntro, RockTunnel_1F_Text_AshtonDefeat
	msgbox RockTunnel_1F_Text_AshtonPostBattle, MSGBOX_AUTOCLOSE
	end

RockTunnel_1F_EventScript_Leah::
	trainerbattle_single TRAINER_PICNICKER_LEAH, RockTunnel_1F_Text_LeahIntro, RockTunnel_1F_Text_LeahDefeat
	msgbox RockTunnel_1F_Text_LeahPostBattle, MSGBOX_AUTOCLOSE
	end

RockTunnel_1F_EventScript_Ariana::
	trainerbattle_single TRAINER_PICNICKER_ARIANA, RockTunnel_1F_Text_ArianaIntro, RockTunnel_1F_Text_ArianaDefeat
	msgbox RockTunnel_1F_Text_ArianaPostBattle, MSGBOX_AUTOCLOSE
	end

RockTunnel_1F_EventScript_Dana::
	trainerbattle_single TRAINER_PICNICKER_DANA, RockTunnel_1F_Text_DanaIntro, RockTunnel_1F_Text_DanaDefeat
	msgbox RockTunnel_1F_Text_DanaPostBattle, MSGBOX_AUTOCLOSE
	end

RockTunnel_1F_Text_LennyIntro::
	.string "Este túnel é bem comprido, viu!$"

RockTunnel_1F_Text_LennyDefeat::
	.string "Droga! Você venceu!$"

RockTunnel_1F_Text_LennyPostBattle::
	.string "Cuidado com o ONIX. Ele aparece só de\n"
	.string "vez em quando.\p"
	.string "Os de nível alto dão um belo aperto!$"

RockTunnel_1F_Text_OliverIntro::
	.string "Hmm. Acho que me perdi aqui…$"

RockTunnel_1F_Text_OliverDefeat::
	.string "Calma! O que estou fazendo? Onde é a\n"
	.string "saída?$"

RockTunnel_1F_Text_OliverPostBattle::
	.string "Aquele POKéMON dormindo na ROTA 12 me\n"
	.string "obrigou a fazer este desvio.$"

RockTunnel_1F_Text_LucasIntro::
	.string "Gente de fora como você tem que me\n"
	.string "respeitar!$"

RockTunnel_1F_Text_LucasDefeat::
	.string "Desisto!$"

RockTunnel_1F_Text_LucasPostBattle::
	.string "Você leva jeito para as trilhas!$"

RockTunnel_1F_Text_AshtonIntro::
	.string "Batalha POKéMON! Preparar, já!$"

RockTunnel_1F_Text_AshtonDefeat::
	.string "Fim de jogo!$"

RockTunnel_1F_Text_AshtonPostBattle::
	.string "Tudo bem, pego um ZUBAT no caminho!$"

RockTunnel_1F_Text_LeahIntro::
	.string "Ai!\p"
	.string "Nada de gracinhas no escuro!$"

RockTunnel_1F_Text_LeahDefeat::
	.string "Estava escuro demais…$"

RockTunnel_1F_Text_LeahPostBattle::
	.string "Vi um MACHOP neste túnel.$"

RockTunnel_1F_Text_DanaIntro::
	.string "Vim até aqui atrás de POKéMON\n"
	.string "selvagens.$"

RockTunnel_1F_Text_DanaDefeat::
	.string "Acabaram meus POKéMON!$"

RockTunnel_1F_Text_DanaPostBattle::
	.string "Você parecia fofo e inofensivo. Como me\n"
	.string "enganei!$"

RockTunnel_1F_Text_ArianaIntro::
	.string "Você tem POKéMON! Vamos começar!$"

RockTunnel_1F_Text_ArianaDefeat::
	.string "Você joga duro!$"

RockTunnel_1F_Text_ArianaPostBattle::
	.string "Ufa! Fiquei todo suado.$"

RockTunnel_1F_Text_RouteSign::
	.string "ROCK TUNNEL CERULEAN CITY - LAVENDER\n"
	.string "TOWN$"

