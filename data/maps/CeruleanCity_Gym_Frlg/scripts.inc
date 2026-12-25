CeruleanCity_Gym_Frlg_MapScripts::
	.byte 0

CeruleanCity_Gym_EventScript_Misty::
	famechecker FAMECHECKER_MISTY, FCPICKSTATE_COLORED, UpdatePickStateFromSpecialVar8005
	trainerbattle_single TRAINER_LEADER_MISTY, CeruleanCity_Gym_Text_MistyIntro, CeruleanCity_Gym_Text_MistyDefeat, CeruleanCity_Gym_EventScript_MistyDefeated, NO_MUSIC
	goto_if_unset FLAG_GOT_TM03_FROM_MISTY, CeruleanCity_Gym_EventScript_GiveTM03
	msgbox CeruleanCity_Gym_Text_ExplainTM03
	release
	end

CeruleanCity_Gym_EventScript_MistyDefeated::
	famechecker FAMECHECKER_MISTY, 1
	setflag FLAG_DEFEATED_MISTY
	setflag FLAG_BADGE02_GET
	setrespawn HEAL_LOCATION_CERULEAN_CITY
	set_gym_trainers_frlg 2
	goto CeruleanCity_Gym_EventScript_GiveTM03
	end

CeruleanCity_Gym_EventScript_GiveTM03::
	msgbox CeruleanCity_Gym_Text_ExplainCascadeBadge
	checkitemspace ITEM_TM03
	goto_if_eq VAR_RESULT, FALSE, CeruleanCity_Gym_EventScript_NoRoomForTM03
	giveitem_msg CeruleanCity_Gym_Text_ReceivedTM03FromMisty, ITEM_TM03
	setflag FLAG_GOT_TM03_FROM_MISTY
	msgbox CeruleanCity_Gym_Text_ExplainTM03
	release
	end

CeruleanCity_Gym_EventScript_NoRoomForTM03::
	msgbox CeruleanCity_Gym_Text_BetterMakeRoomForThis
	release
	end

CeruleanCity_Gym_EventScript_Diana::
	trainerbattle_single TRAINER_PICNICKER_DIANA, CeruleanCity_Gym_Text_DianaIntro, CeruleanCity_Gym_Text_DianaDefeat
	msgbox CeruleanCity_Gym_Text_DianaPostBattle, MSGBOX_AUTOCLOSE
	end

CeruleanCity_Gym_EventScript_Luis::
	trainerbattle_single TRAINER_SWIMMER_MALE_LUIS, CeruleanCity_Gym_Text_LuisIntro, CeruleanCity_Gym_Text_LuisDefeat
	famechecker FAMECHECKER_MISTY, 2
	msgbox CeruleanCity_Gym_Text_LuisPostBattle, MSGBOX_AUTOCLOSE
	end

CeruleanCity_Gym_EventScript_GymGuy::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_MISTY, CeruleanCity_Gym_EventScript_GymGuyPostVictory
	msgbox CeruleanCity_Gym_Text_GymGuyAdvice
	release
	end

CeruleanCity_Gym_EventScript_GymGuyPostVictory::
	msgbox CeruleanCity_Gym_Text_WeMakePrettyGoodTeam
	release
	end

CeruleanCity_Gym_EventScript_GymStatue::
	lockall
	goto_if_set FLAG_BADGE02_GET, CeruleanCity_Gym_EventScript_GymStatuePostVictory
	msgbox CeruleanCity_Gym_Text_GymStatue
	releaseall
	end

CeruleanCity_Gym_EventScript_GymStatuePostVictory::
	msgbox CeruleanCity_Gym_Text_GymStatuePlayerWon
	releaseall
	end

CeruleanCity_Gym_Text_MistyIntro::
	.string "Oi, você é um rosto novo!\p"
	.string "Só vira profissional o TREINADOR que\n"
	.string "tem uma filosofia sobre POKéMON.\p"
	.string "Como você captura e treina os seus?\p"
	.string "A minha é ataque total com POKéMON do\n"
	.string "tipo WATER!{PLAY_BGM}{MUS_RG_ENCOUNTER_GYM_LEADER}$"

CeruleanCity_Gym_Text_ExplainTM03::
	.string "A TM03 ensina WATER PULSE.\p"
	.string "Use em um POKéMON aquático!$"

CeruleanCity_Gym_Text_ExplainCascadeBadge::
	.string "A CASCADEBADGE faz todos os POKéMON\n"
	.string "até o nível 30 obedecerem.\p"
	.string "Até os forasteiros, que vieram de\n"
	.string "trocas.\p"
	.string "E tem mais: agora você pode usar CUT a\n"
	.string "qualquer hora, fora da batalha.\p"
	.string "Com CUT, você corta arvorezinhas e abre\n"
	.string "caminhos.\p"
	.string "Leve também a minha TM favorita.$"

CeruleanCity_Gym_Text_ReceivedTM03FromMisty::
	.string "{PLAYER} recebeu a TM03 de MISTY.$"

CeruleanCity_Gym_Text_BetterMakeRoomForThis::
	.string "Melhor abrir espaço para isto!$"

CeruleanCity_Gym_Text_MistyDefeat::
	.string "Uau! Você é demais!\p"
	.string "Certo!\p"
	.string "Fique com a CASCADEBADGE, para mostrar\n"
	.string "que me venceu.$"

CeruleanCity_Gym_Text_DianaIntro::
	.string "Quê? Você? Eu dou conta de você sem\n"
	.string "esforço!\p"
	.string "Nem precisa incomodar MISTY.$"

CeruleanCity_Gym_Text_DianaDefeat::
	.string "Você me atropelou!$"

CeruleanCity_Gym_Text_DianaPostBattle::
	.string "Só enfrentando outros TREINADORES\n"
	.string "você descobre o quanto é bom.$"

CeruleanCity_Gym_Text_LuisIntro::
	.string "Splash!\p"
	.string "Eu sou o primeiro! Vamos lá!$"

CeruleanCity_Gym_Text_LuisDefeat::
	.string "Não pode ser!$"

CeruleanCity_Gym_Text_LuisPostBattle::
	.string "MISTY é uma TREINADORA que não para de\n"
	.string "melhorar.\p"
	.string "Ela não vai perder para você!$"

CeruleanCity_Gym_Text_GymGuyAdvice::
	.string "Opa! Aí vem um futuro CAMPEÃO!\p"
	.string "Vou lhe dar um conselho!\p"
	.string "A LÍDER, MISTY, é profissional e usa\n"
	.string "POKéMON do tipo WATER.\p"
	.string "Você pode secar a água deles com\n"
	.string "POKéMON do tipo GRASS.\p"
	.string "Ou dar um choque com os do tipo\n"
	.string "ELECTRIC!$"

CeruleanCity_Gym_Text_WeMakePrettyGoodTeam::
	.string "Você venceu MISTY! Viu só, o que foi que\n"
	.string "eu disse?\p"
	.string "Nós dois formamos uma bela dupla!$"

CeruleanCity_Gym_Text_GymStatue::
	.string "GINÁSIO POKéMON DE CERULEAN LÍDER:\n"
	.string "MISTY\p"
	.string "QUEM JÁ VENCEU: {RIVAL}$"

CeruleanCity_Gym_Text_GymStatuePlayerWon::
	.string "GINÁSIO POKéMON DE CERULEAN LÍDER:\n"
	.string "MISTY\p"
	.string "QUEM JÁ VENCEU: {RIVAL}, {PLAYER}$"

