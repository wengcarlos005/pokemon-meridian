SixIsland_PatternBush_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SixIsland_PatternBush_OnTransition
	.byte 0

SixIsland_PatternBush_OnTransition::
	setworldmapflag FLAG_WORLD_MAP_SIX_ISLAND_PATTERN_BUSH
	getplayerxy VAR_TEMP_1, VAR_TEMP_2
	call_if_ge VAR_TEMP_1, 50, SixIsland_PatternBush_EventScript_SetEscapeRightExit
	call_if_le VAR_TEMP_1, 49, SixIsland_PatternBush_EventScript_SetEscapeLeftExit
	end

SixIsland_PatternBush_EventScript_SetEscapeRightExit::
	setescapewarp MAP_SIX_ISLAND_GREEN_PATH, 255, 64, 10
	return

SixIsland_PatternBush_EventScript_SetEscapeLeftExit::
	setescapewarp MAP_SIX_ISLAND_GREEN_PATH, 255, 45, 10
	return

SixIsland_PatternBush_EventScript_Bethany::
	trainerbattle_single TRAINER_PKMN_BREEDER_BETHANY, SixIsland_PatternBush_Text_BethanyIntro, SixIsland_PatternBush_Text_BethanyDefeat
	msgbox SixIsland_PatternBush_Text_BethanyPostBattle, MSGBOX_AUTOCLOSE
	end

SixIsland_PatternBush_EventScript_Allison::
	trainerbattle_single TRAINER_PKMN_BREEDER_ALLISON, SixIsland_PatternBush_Text_AllisonIntro, SixIsland_PatternBush_Text_AllisonDefeat
	msgbox SixIsland_PatternBush_Text_AllisonPostBattle, MSGBOX_AUTOCLOSE
	end

SixIsland_PatternBush_EventScript_Garret::
	trainerbattle_single TRAINER_BUG_CATCHER_GARRET, SixIsland_PatternBush_Text_GarretIntro, SixIsland_PatternBush_Text_GarretDefeat
	msgbox SixIsland_PatternBush_Text_GarretPostBattle, MSGBOX_AUTOCLOSE
	end

SixIsland_PatternBush_EventScript_Jonah::
	trainerbattle_single TRAINER_BUG_CATCHER_JONAH, SixIsland_PatternBush_Text_JonahIntro, SixIsland_PatternBush_Text_JonahDefeat
	msgbox SixIsland_PatternBush_Text_JonahPostBattle, MSGBOX_AUTOCLOSE
	end

SixIsland_PatternBush_EventScript_Vance::
	trainerbattle_single TRAINER_BUG_CATCHER_VANCE, SixIsland_PatternBush_Text_VanceIntro, SixIsland_PatternBush_Text_VanceDefeat
	msgbox SixIsland_PatternBush_Text_VancePostBattle, MSGBOX_AUTOCLOSE
	end

SixIsland_PatternBush_EventScript_Nash::
	trainerbattle_single TRAINER_YOUNGSTER_NASH, SixIsland_PatternBush_Text_NashIntro, SixIsland_PatternBush_Text_NashDefeat
	msgbox SixIsland_PatternBush_Text_NashPostBattle, MSGBOX_AUTOCLOSE
	end

SixIsland_PatternBush_EventScript_Cordell::
	trainerbattle_single TRAINER_YOUNGSTER_CORDELL, SixIsland_PatternBush_Text_CordellIntro, SixIsland_PatternBush_Text_CordellDefeat
	msgbox SixIsland_PatternBush_Text_CordellPostBattle, MSGBOX_AUTOCLOSE
	end

SixIsland_PatternBush_EventScript_Dalia::
	trainerbattle_single TRAINER_LASS_DALIA, SixIsland_PatternBush_Text_DaliaIntro, SixIsland_PatternBush_Text_DaliaDefeat
	msgbox SixIsland_PatternBush_Text_DaliaPostBattle, MSGBOX_AUTOCLOSE
	end

SixIsland_PatternBush_EventScript_Joana::
	trainerbattle_single TRAINER_LASS_JOANA, SixIsland_PatternBush_Text_JoanaIntro, SixIsland_PatternBush_Text_JoanaDefeat
	msgbox SixIsland_PatternBush_Text_JoanaPostBattle, MSGBOX_AUTOCLOSE
	end

SixIsland_PatternBush_EventScript_Riley::
	trainerbattle_single TRAINER_CAMPER_RILEY, SixIsland_PatternBush_Text_RileyIntro, SixIsland_PatternBush_Text_RileyDefeat
	msgbox SixIsland_PatternBush_Text_RileyPostBattle, MSGBOX_AUTOCLOSE
	end

SixIsland_PatternBush_EventScript_Marcy::
	trainerbattle_single TRAINER_PICNICKER_MARCY, SixIsland_PatternBush_Text_MarcyIntro, SixIsland_PatternBush_Text_MarcyDefeat
	msgbox SixIsland_PatternBush_Text_MarcyPostBattle, MSGBOX_AUTOCLOSE
	end

SixIsland_PatternBush_EventScript_Layton::
	trainerbattle_single TRAINER_RUIN_MANIAC_LAYTON, SixIsland_PatternBush_Text_LaytonIntro, SixIsland_PatternBush_Text_LaytonDefeat
	msgbox SixIsland_PatternBush_Text_LaytonPostBattle, MSGBOX_AUTOCLOSE
	end

SixIsland_PatternBush_Text_BethanyIntro::
	.string "Fiquei curiosa: como você cria seus\n"
	.string "POKéMON?$"

SixIsland_PatternBush_Text_BethanyDefeat::
	.string "Você cria seus POKéMON com muito amor!$"

SixIsland_PatternBush_Text_BethanyPostBattle::
	.string "Crie seus POKéMON com o mesmo amor com\n"
	.string "que sua mãe criou você.$"

SixIsland_PatternBush_Text_AllisonIntro::
	.string "Trabalho para preservar a ecologia\n"
	.string "natural dos POKéMON daqui.$"

SixIsland_PatternBush_Text_AllisonDefeat::
	.string "Ah, para alguém tão jovem, você é\n"
	.string "tremendo!$"

SixIsland_PatternBush_Text_AllisonPostBattle::
	.string "Não digo que você não deva capturar\n"
	.string "POKéMON.\p"
	.string "Só quero que as pessoas os criem com\n"
	.string "responsabilidade.$"

SixIsland_PatternBush_Text_GarretIntro::
	.string "Peguei um POKéMON INSETO que só vive\n"
	.string "por aqui!$"

SixIsland_PatternBush_Text_GarretDefeat::
	.string "Heheh… Meu POKéMON não é incrível?$"

SixIsland_PatternBush_Text_GarretPostBattle::
	.string "Perto do BUSH, tem uma garota que mede\n"
	.string "HERACROSS.$"

SixIsland_PatternBush_Text_JonahIntro::
	.string "Sabe, não me sinto bem se não usar\n"
	.string "POKéMON INSETO.$"

SixIsland_PatternBush_Text_JonahDefeat::
	.string "Tudo bem, perder também faz parte da\n"
	.string "graça dos POKéMON.$"

SixIsland_PatternBush_Text_JonahPostBattle::
	.string "Aliás, “graça” é uma palavra estranha,\n"
	.string "se você pensar.\p"
	.string "É de graça, de engraçado ou de\n"
	.string "agradecer?$"

SixIsland_PatternBush_Text_VanceIntro::
	.string "É isso aí! Veja quantos POKéMON\n"
	.string "INSETO!$"

SixIsland_PatternBush_Text_VanceDefeat::
	.string "Perdi enquanto ainda comemorava!$"

SixIsland_PatternBush_Text_VancePostBattle::
	.string "Da próxima vez, vou trazer meu\n"
	.string "irmãozinho.$"

SixIsland_PatternBush_Text_NashIntro::
	.string "Olha, olha! Tem uns desenhos\n"
	.string "engraçados no chão.$"

SixIsland_PatternBush_Text_NashDefeat::
	.string "Superincrível!$"

SixIsland_PatternBush_Text_NashPostBattle::
	.string "Os desenhos engraçados no chão…\p"
	.string "Parecem os da roupa do meu avô.$"

SixIsland_PatternBush_Text_CordellIntro::
	.string "Aposto que acha que sou um cara\n"
	.string "qualquer, não é?$"

SixIsland_PatternBush_Text_CordellDefeat::
	.string "Aposto que acha que sou fraco, não é?$"

SixIsland_PatternBush_Text_CordellPostBattle::
	.string "Vocês da cidade vêm todos\n"
	.string "arrumadinhos, com esse boné chamativo…\p"
	.string "Que tal me dar ele?$"

SixIsland_PatternBush_Text_DaliaIntro::
	.string "Respire fundo. O ar não é uma delícia?$"

SixIsland_PatternBush_Text_DaliaDefeat::
	.string "Se quiser, ensino você a respirar\n"
	.string "direito.$"

SixIsland_PatternBush_Text_DaliaPostBattle::
	.string "Primeiro, solte o ar. Todo ele.\p"
	.string "Quando não sair mais nada, puxe o ar\n"
	.string "puro!\p"
	.string "Não é refrescante?$"

SixIsland_PatternBush_Text_JoanaIntro::
	.string "Adoro POKéMON INSETO. Por isso vivo\n"
	.string "aqui.\p"
	.string "Será que sou a única garota assim?$"

SixIsland_PatternBush_Text_JoanaDefeat::
	.string "Perdi, mas continuo rindo. Será que sou\n"
	.string "a única garota assim?$"

SixIsland_PatternBush_Text_JoanaPostBattle::
	.string "Vou continuar juntando POKéMON\n"
	.string "INSETO.\p"
	.string "Será que sou a única garota assim?$"

SixIsland_PatternBush_Text_RileyIntro::
	.string "Que lugar bom. Vou armar minha barraca\n"
	.string "aqui.$"

SixIsland_PatternBush_Text_RileyDefeat::
	.string "Amarelei…$"

SixIsland_PatternBush_Text_RileyPostBattle::
	.string "Vou observar o céu noturno daqui.$"

SixIsland_PatternBush_Text_MarcyIntro::
	.string "Ai, que nojo! Acho que um inseto me\n"
	.string "picou!$"

SixIsland_PatternBush_Text_MarcyDefeat::
	.string "Não foi inseto. Cortei a canela no mato.$"

SixIsland_PatternBush_Text_MarcyPostBattle::
	.string "Um cortezinho desses… Um pouco de\n"
	.string "cuspe resolve!$"

SixIsland_PatternBush_Text_LaytonIntro::
	.string "Reparou em algo estranho por aqui?$"

SixIsland_PatternBush_Text_LaytonDefeat::
	.string "Já olhou bem em volta dos seus pés?$"

SixIsland_PatternBush_Text_LaytonPostBattle::
	.string "Em alguns pontos do PATTERN BUSH, a\n"
	.string "grama não cresce.\p"
	.string "Qual seria a causa desse fenômeno?$"

