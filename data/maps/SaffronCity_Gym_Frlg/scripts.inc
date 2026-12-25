SaffronCity_Gym_Frlg_MapScripts::
	.byte 0

SaffronCity_Gym_EventScript_Sabrina::
	famechecker FAMECHECKER_SABRINA, FCPICKSTATE_COLORED, UpdatePickStateFromSpecialVar8005
	trainerbattle_single TRAINER_LEADER_SABRINA, SaffronCity_Gym_Text_SabrinaIntro, SaffronCity_Gym_Text_SabrinaDefeat, SaffronCity_Gym_EventScript_DefeatedSabrina, NO_MUSIC
	goto_if_unset FLAG_GOT_TM04_FROM_SABRINA, SaffronCity_Gym_EventScript_GiveTM04
	msgbox SaffronCity_Gym_Text_ExplainTM04
	release
	end

SaffronCity_Gym_EventScript_DefeatedSabrina::
	famechecker FAMECHECKER_SABRINA, 2
	famechecker FAMECHECKER_SABRINA, 3
	clearflag FLAG_HIDE_SAFFRON_CITY_POKECENTER_SABRINA_JOURNALS
	setflag FLAG_DEFEATED_SABRINA
	setflag FLAG_BADGE06_GET
	set_gym_trainers_frlg 6
	goto SaffronCity_Gym_EventScript_GiveTM04
	end

SaffronCity_Gym_EventScript_GiveTM04::
	msgbox SaffronCity_Gym_Text_ExplainMarshBadgeTakeThis
	checkitemspace ITEM_TM04
	goto_if_eq VAR_RESULT, FALSE, SaffronCity_Gym_EventScript_NoRoomForTM04
	giveitem_msg SaffronCity_Gym_Text_ReceivedTM04FromSabrina, ITEM_TM04
	setflag FLAG_GOT_TM04_FROM_SABRINA
	msgbox SaffronCity_Gym_Text_SabrinaPostBattle
	release
	end

SaffronCity_Gym_EventScript_NoRoomForTM04::
	msgbox SaffronCity_Gym_Text_BagFullOfOtherItems
	release
	end

SaffronCity_Gym_EventScript_Johan::
	trainerbattle_single TRAINER_PSYCHIC_JOHAN, SaffronCity_Gym_Text_JohanIntro, SaffronCity_Gym_Text_JohanDefeat
	msgbox SaffronCity_Gym_Text_JohanPostBattle, MSGBOX_AUTOCLOSE
	end

SaffronCity_Gym_EventScript_Tyron::
	trainerbattle_single TRAINER_PSYCHIC_TYRON, SaffronCity_Gym_Text_TyronIntro, SaffronCity_Gym_Text_TyronDefeat
	famechecker FAMECHECKER_SABRINA, 5
	msgbox SaffronCity_Gym_Text_TyronPostBattle, MSGBOX_AUTOCLOSE
	end

SaffronCity_Gym_EventScript_Cameron::
	trainerbattle_single TRAINER_PSYCHIC_CAMERON, SaffronCity_Gym_Text_CameronIntro, SaffronCity_Gym_Text_CameronDefeat
	msgbox SaffronCity_Gym_Text_CameronPostBattle, MSGBOX_AUTOCLOSE
	end

SaffronCity_Gym_EventScript_Preston::
	trainerbattle_single TRAINER_PSYCHIC_PRESTON, SaffronCity_Gym_Text_PrestonIntro, SaffronCity_Gym_Text_PrestonDefeat
	msgbox SaffronCity_Gym_Text_PrestonPostBattle, MSGBOX_AUTOCLOSE
	end

SaffronCity_Gym_EventScript_Amanda::
	trainerbattle_single TRAINER_CHANNELER_AMANDA, SaffronCity_Gym_Text_AmandaIntro, SaffronCity_Gym_Text_AmandaDefeat
	msgbox SaffronCity_Gym_Text_AmandaPostBattle, MSGBOX_AUTOCLOSE
	end

SaffronCity_Gym_EventScript_Stacy::
	trainerbattle_single TRAINER_CHANNELER_STACY, SaffronCity_Gym_Text_StacyIntro, SaffronCity_Gym_Text_StacyDefeat
	msgbox SaffronCity_Gym_Text_StacyPostBattle, MSGBOX_AUTOCLOSE
	end

SaffronCity_Gym_EventScript_Tasha::
	trainerbattle_single TRAINER_CHANNELER_TASHA, SaffronCity_Gym_Text_TashaIntro, SaffronCity_Gym_Text_TashaDefeat
	msgbox SaffronCity_Gym_Text_TashaPostBattle, MSGBOX_AUTOCLOSE
	end

SaffronCity_Gym_EventScript_GymGuy::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_SABRINA, SaffronCity_Gym_EventScript_GymGuyPostVictory
	msgbox SaffronCity_Gym_Text_GymGuyAdvice
	release
	end

SaffronCity_Gym_EventScript_GymGuyPostVictory::
	msgbox SaffronCity_Gym_Text_GymGuyPostVictory
	release
	end

SaffronCity_Gym_EventScript_GymStatue::
	lockall
	goto_if_set FLAG_BADGE06_GET, SaffronCity_Gym_EventScript_GymStatuePostVictory
	msgbox SaffronCity_Gym_Text_GymStatue
	releaseall
	end

SaffronCity_Gym_EventScript_GymStatuePostVictory::
	msgbox SaffronCity_Gym_Text_GymStatuePlayerWon
	releaseall
	end

SaffronCity_Gym_Text_SabrinaIntro::
	.string "Tive uma visão da sua chegada.\p"
	.string "Tenho poderes psíquicos desde criança.\p"
	.string "Tudo começou quando entortei uma\n"
	.string "colher sem querer.\p"
	.string "Não gosto de batalhar, mas, se deseja,\n"
	.string "mostrarei meus poderes!{PLAY_BGM}{MUS_RG_ENCOUNTER_GYM_LEADER}$"

SaffronCity_Gym_Text_SabrinaDefeat::
	.string "Esta derrota me choca! Mas derrota é\n"
	.string "derrota.\p"
	.string "Admito que não me esforcei o bastante\n"
	.string "para vencer.\p"
	.string "Sua vitória vale a MARSHBADGE.$"

SaffronCity_Gym_Text_SabrinaPostBattle::
	.string "O poder psíquico não é só de algumas\n"
	.string "pessoas.\p"
	.string "Todo mundo tem. Só que ninguém percebe.$"

SaffronCity_Gym_Text_ExplainMarshBadgeTakeThis::
	.string "Com a MARSHBADGE, POKéMON até o nível\n"
	.string "70 obedecem.\p"
	.string "Os mais fortes ficam rebeldes e ignoram\n"
	.string "suas ordens.\p"
	.string "Para evitar isso, não suba demais o\n"
	.string "nível deles.\p"
	.string "Espere, leve este TM também.$"

SaffronCity_Gym_Text_ReceivedTM04FromSabrina::
	.string "{PLAYER} recebeu o TM04 de SABRINA.$"

SaffronCity_Gym_Text_ExplainTM04::
	.string "O TM04 é CALM MIND.\p"
	.string "O POKéMON se concentra e aumenta o\n"
	.string "ATQ. ESP. e a DEF. ESP.$"

SaffronCity_Gym_Text_BagFullOfOtherItems::
	.string "Sua BOLSA está cheia de outros itens.$"

SaffronCity_Gym_Text_AmandaIntro::
	.string "A SABRINA é bem mais nova que eu, mas\n"
	.string "conquistou meu respeito.$"

SaffronCity_Gym_Text_AmandaDefeat::
	.string "Não foram bons o bastante!$"

SaffronCity_Gym_Text_AmandaPostBattle::
	.string "Entre iguais, vence quem tem mais força\n"
	.string "de vontade.\p"
	.string "Para vencer a SABRINA, concentre-se e\n"
	.string "deseje a vitória.$"

SaffronCity_Gym_Text_JohanIntro::
	.string "Nosso poder invisível assusta você?$"

SaffronCity_Gym_Text_JohanDefeat::
	.string "Isto eu não previ!$"

SaffronCity_Gym_Text_JohanPostBattle::
	.string "POKéMON HPÍQUICOS só temem fantasmas\n"
	.string "e insetos!$"

SaffronCity_Gym_Text_StacyIntro::
	.string "Os POKéMON ficam parecidos com seus\n"
	.string "TREINADORES.\p"
	.string "Então os seus devem ser fortes!$"

SaffronCity_Gym_Text_StacyDefeat::
	.string "Eu sabia!$"

SaffronCity_Gym_Text_StacyPostBattle::
	.string "Ainda tenho muito a aprender…\p"
	.string "Preciso dominar PSYCHIC e ensiná-lo\n"
	.string "aos meus POKéMON…$"

SaffronCity_Gym_Text_TyronIntro::
	.string "Você entende, não é?\p"
	.string "No mundo POKéMON, só a força não basta\n"
	.string "para vencer.$"

SaffronCity_Gym_Text_TyronDefeat::
	.string "Não acredito!$"

SaffronCity_Gym_Text_TyronPostBattle::
	.string "A SABRINA acabou de derrotar o MESTRE\n"
	.string "DE KARATÊ aqui do lado.$"

SaffronCity_Gym_Text_TashaIntro::
	.string "Você e eu, nossos POKéMON vão batalhar!$"

SaffronCity_Gym_Text_TashaDefeat::
	.string "No fim, eu perdi!$"

SaffronCity_Gym_Text_TashaPostBattle::
	.string "Eu sabia que isso ia acontecer.$"

SaffronCity_Gym_Text_CameronIntro::
	.string "A SABRINA é jovem, mas é nossa LÍDER, e\n"
	.string "muito habilidosa.\p"
	.string "Não vai ser fácil chegar até ela!$"

SaffronCity_Gym_Text_CameronDefeat::
	.string "Ai! Fui a nocaute!$"

SaffronCity_Gym_Text_CameronPostBattle::
	.string "Antes havia dois GINÁSIOS POKéMON em\n"
	.string "SAFFRON.\p"
	.string "Mas o DOJÔ DE LUTA, aqui do lado, perdeu\n"
	.string "o título.\p"
	.string "Quando decidimos ficar com um só\n"
	.string "GINÁSIO, acabamos com eles.$"

SaffronCity_Gym_Text_PrestonIntro::
	.string "O GINÁSIO POKéMON de SAFFRON é famoso\n"
	.string "por treinar psíquicos.\p"
	.string "Você quer ver a SABRINA, não é? Eu sei!$"

SaffronCity_Gym_Text_PrestonDefeat::
	.string "Arrrgh!$"

SaffronCity_Gym_Text_PrestonPostBattle::
	.string "Isso mesmo! Li sua mente por telepatia!$"

SaffronCity_Gym_Text_GymGuyAdvice::
	.string "E aí, futuro campeão!\p"
	.string "Os POKéMON da SABRINA usam poder\n"
	.string "psíquico em vez de força.\p"
	.string "POKéMON LUTADORES são fracos contra\n"
	.string "HPÍQUICOS.\p"
	.string "Serão destruídos antes de dar o\n"
	.string "primeiro soco!$"

SaffronCity_Gym_Text_GymGuyPostVictory::
	.string "Poder psíquico, é?\p"
	.string "Com ele, eu faria uma fortuna nos\n"
	.string "caça-níqueis!$"

SaffronCity_Gym_Text_GymStatue::
	.string "GINÁSIO POKéMON DE SAFFRON LÍDER:\n"
	.string "SABRINA\p"
	.string "TREINADORES VENCEDORES: {RIVAL}$"

SaffronCity_Gym_Text_GymStatuePlayerWon::
	.string "GINÁSIO POKéMON DE SAFFRON LÍDER:\n"
	.string "SABRINA\p"
	.string "TREINADORES VENCEDORES: {RIVAL},\n"
	.string "{PLAYER}$"

