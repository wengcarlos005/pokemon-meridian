MtPyre_2F_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, CaveHole_CheckFallDownHole
	map_script MAP_SCRIPT_ON_TRANSITION, CaveHole_FixCrackedGround
	map_script MAP_SCRIPT_ON_RESUME, MtPyre_2F_SetHoleWarp
	.byte 0

MtPyre_2F_SetHoleWarp:
	setstepcallback STEP_CB_CRACKED_FLOOR
	setholewarp MAP_MT_PYRE_1F
	end

MtPyre_2F_EventScript_Woman::
	msgbox MtPyre_2F_Text_MemoriesOfSkitty, MSGBOX_NPC
	end

MtPyre_2F_EventScript_PokefanM::
	msgbox MtPyre_2F_Text_TumbledFromFloorAbove, MSGBOX_NPC
	end

MtPyre_2F_EventScript_Mark::
	trainerbattle_single TRAINER_MARK, MtPyre_2F_Text_MarkIntro, MtPyre_2F_Text_MarkDefeat
	msgbox MtPyre_2F_Text_MarkPostBattle, MSGBOX_AUTOCLOSE
	end

MtPyre_2F_EventScript_Luke::
	trainerbattle_double TRAINER_DEZ_AND_LUKE, MtPyre_2F_Text_LukeIntro, MtPyre_2F_Text_LukeDefeat, MtPyre_2F_Text_LukeNotEnoughMons
	msgbox MtPyre_2F_Text_LukePostBattle, MSGBOX_AUTOCLOSE
	end

MtPyre_2F_EventScript_Dez::
	trainerbattle_double TRAINER_DEZ_AND_LUKE, MtPyre_2F_Text_DezIntro, MtPyre_2F_Text_DezDefeat, MtPyre_2F_Text_DezNotEnoughMons
	msgbox MtPyre_2F_Text_DezPostBattle, MSGBOX_AUTOCLOSE
	end

MtPyre_2F_EventScript_Leah::
	trainerbattle_single TRAINER_LEAH, MtPyre_2F_Text_LeahIntro, MtPyre_2F_Text_LeahDefeat
	msgbox MtPyre_2F_Text_LeahPostBattle, MSGBOX_AUTOCLOSE
	end

MtPyre_2F_EventScript_Zander::
	trainerbattle_single TRAINER_ZANDER, MtPyre_2F_Text_ZanderIntro, MtPyre_2F_Text_ZanderDefeat
	msgbox MtPyre_2F_Text_ZanderPostBattle, MSGBOX_AUTOCLOSE
	end

MtPyre_2F_Text_MemoriesOfSkitty:
	.string "As lembranças do meu querido SKITTY…\n"
	.string "Meus olhos transbordam só de pensar.$"

MtPyre_2F_Text_TumbledFromFloorAbove:
	.string "Ai, ai… Há buracos no chão aqui e ali.\p"
	.string "Não reparei e caí do andar de cima.$"

MtPyre_2F_Text_MarkIntro:
	.string "Ei! Está procurando POKéMON? Você veio\n"
	.string "atrás de mim! Que falta de educação!$"

MtPyre_2F_Text_MarkDefeat:
	.string "Aiiiii! Desculpe, me perdoe, por favor!$"

MtPyre_2F_Text_MarkPostBattle:
	.string "Pouca gente vem aqui, então achei que\n"
	.string "haveria POKéMON raros.$"

MtPyre_2F_Text_LukeIntro:
	.string "LUKE: Viemos aqui num desafio de\n"
	.string "coragem.\p"
	.string "Heheh, se eu mostrar como sou demais,\n"
	.string "ela se apaixona. Eu sei!\p"
	.string "Já sei! Vou acabar com você para\n"
	.string "impressioná-la!$"

MtPyre_2F_Text_LukeDefeat:
	.string "LUKE: Opaaa!$"

MtPyre_2F_Text_LukePostBattle:
	.string "LUKE: Perdemos, mas tudo bem! Estou\n"
	.string "aqui do seu lado. Vamos vencer este\l"
	.string "desafio!$"

MtPyre_2F_Text_LukeNotEnoughMons:
	.string "LUKE: Se quer me enfrentar, traga mais\n"
	.string "POKéMON.\p"
	.string "Senão, não vou poder me exibir para a\n"
	.string "minha garota!$"

MtPyre_2F_Text_DezIntro:
	.string "DEZ: Vim com meu namorado num desafio\n"
	.string "de coragem.\p"
	.string "Dá muito medo, mas estou com ele. Tudo\n"
	.string "bem.\p"
	.string "Já sei! Vou fazer meu namorado brilhar\n"
	.string "vencendo você!$"

MtPyre_2F_Text_DezDefeat:
	.string "DEZ: Buáááá! Que medo!$"

MtPyre_2F_Text_DezPostBattle:
	.string "DEZ: Estamos tão apaixonados que nem\n"
	.string "ligamos de perder!$"

MtPyre_2F_Text_DezNotEnoughMons:
	.string "DEZ: Se quer nos desafiar, traga pelo\n"
	.string "menos dois POKéMON.\p"
	.string "Meu namorado é forte. Um POKéMON só não\n"
	.string "dá.$"

MtPyre_2F_Text_LeahIntro:
	.string "Nunca vi você por aqui… Vá embora antes\n"
	.string "que algo aconteça!$"

MtPyre_2F_Text_LeahDefeat:
	.string "Hmm… Você é resistente.$"

MtPyre_2F_Text_LeahPostBattle:
	.string "Nossa família treina aqui desde o tempo\n"
	.string "da minha bisavó…\p"
	.string "É meu dever proteger esta montanha…$"

MtPyre_2F_Text_ZanderIntro:
	.string "Kiyaaaaah! Que pavor!$"

MtPyre_2F_Text_ZanderDefeat:
	.string "Nããããão! Perdi a cabeça!$"

MtPyre_2F_Text_ZanderPostBattle:
	.string "Me apavoro sempre que algo se mexe…\p"
	.string "Não devia ter vindo treinar aqui…$"

