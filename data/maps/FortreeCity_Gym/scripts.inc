FortreeCity_Gym_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FortreeCity_Gym_OnTransition
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, FortreeCity_Gym_OnWarp
	.byte 0

FortreeCity_Gym_OnTransition:
	special RotatingGate_InitPuzzle
	setflag FLAG_TEMP_HIDE_FOLLOWER @ Hide follower bc of rotating gates
	end

FortreeCity_Gym_OnWarp:
	map_script_2 VAR_TEMP_0, VAR_TEMP_0, FortreeCity_Gym_EventScript_InitRotatingGates
	.2byte 0

@ NOTE: This rotating gate puzzle makes use of VAR_TEMP_0 - VAR_TEMP_3
FortreeCity_Gym_EventScript_InitRotatingGates::
	special RotatingGate_InitPuzzleAndGraphics
	end

FortreeCity_Gym_EventScript_Winona::
	trainerbattle_single TRAINER_WINONA_1, FortreeCity_Gym_Text_WinonaIntro, FortreeCity_Gym_Text_WinonaDefeat, FortreeCity_Gym_EventScript_WinonaDefeated, NO_MUSIC
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, FortreeCity_Gym_EventScript_WinonaRematch
	goto_if_unset FLAG_RECEIVED_TM_AERIAL_ACE, FortreeCity_Gym_EventScript_GiveAerialAce2
	msgbox FortreeCity_Gym_Text_WinonaPostBattle, MSGBOX_DEFAULT
	release
	end

FortreeCity_Gym_EventScript_WinonaDefeated::
	message FortreeCity_Gym_Text_ReceivedFeatherBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	msgbox FortreeCity_Gym_Text_ExplainFeatherBadgeTakeThis, MSGBOX_DEFAULT
	setflag FLAG_DEFEATED_FORTREE_GYM
	setflag FLAG_BADGE06_GET
	setvar VAR_0x8008, 6
	call Common_EventScript_SetGymTrainers
	call FortreeCity_Gym_EventScript_GiveAerialAce
	closemessage
	delay 30
	playfanfare MUS_REGISTER_MATCH_CALL
	msgbox FortreeCity_Gym_Text_RegisteredWinona, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	delay 30
	setflag FLAG_ENABLE_WINONA_MATCH_CALL
	setvar VAR_SCOTT_FORTREE_CALL_STEP_COUNTER, 0
	setflag FLAG_SCOTT_CALL_FORTREE_GYM
	release
	end

FortreeCity_Gym_EventScript_GiveAerialAce2::
	giveitem ITEM_TM_AERIAL_ACE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox FortreeCity_Gym_Text_ExplainAerialAce, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_TM_AERIAL_ACE
	release
	end

FortreeCity_Gym_EventScript_GiveAerialAce::
	giveitem ITEM_TM_AERIAL_ACE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_BagIsFull
	msgbox FortreeCity_Gym_Text_ExplainAerialAce, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_TM_AERIAL_ACE
	return

FortreeCity_Gym_EventScript_WinonaRematch::
	trainerbattle_rematch_double TRAINER_WINONA_1, FortreeCity_Gym_Text_WinonaPreRematch, FortreeCity_Gym_Text_WinonaRematchDefeat, FortreeCity_Gym_Text_WinonaRematchNeedTwoMons
	msgbox FortreeCity_Gym_Text_WinonaPostRematch, MSGBOX_AUTOCLOSE
	end

FortreeCity_Gym_EventScript_Jared::
	trainerbattle_single TRAINER_JARED, FortreeCity_Gym_Text_JaredIntro, FortreeCity_Gym_Text_JaredDefeat
	msgbox FortreeCity_Gym_Text_JaredPostBattle, MSGBOX_AUTOCLOSE
	end

FortreeCity_Gym_EventScript_Edwardo::
	trainerbattle_single TRAINER_EDWARDO, FortreeCity_Gym_Text_EdwardoIntro, FortreeCity_Gym_Text_EdwardoDefeat
	msgbox FortreeCity_Gym_Text_EdwardoPostBattle, MSGBOX_AUTOCLOSE
	end

FortreeCity_Gym_EventScript_Flint::
	trainerbattle_single TRAINER_FLINT, FortreeCity_Gym_Text_FlintIntro, FortreeCity_Gym_Text_FlintDefeat
	msgbox FortreeCity_Gym_Text_FlintPostBattle, MSGBOX_AUTOCLOSE
	end

FortreeCity_Gym_EventScript_Ashley::
	trainerbattle_single TRAINER_ASHLEY, FortreeCity_Gym_Text_AshleyIntro, FortreeCity_Gym_Text_AshleyDefeat
	msgbox FortreeCity_Gym_Text_AshleyPostBattle, MSGBOX_AUTOCLOSE
	end

FortreeCity_Gym_EventScript_Humberto::
	trainerbattle_single TRAINER_HUMBERTO, FortreeCity_Gym_Text_HumbertoIntro, FortreeCity_Gym_Text_HumbertoDefeat
	msgbox FortreeCity_Gym_Text_HumbertoPostBattle, MSGBOX_AUTOCLOSE
	end

FortreeCity_Gym_EventScript_Darius::
	trainerbattle_single TRAINER_DARIUS, FortreeCity_Gym_Text_DariusIntro, FortreeCity_Gym_Text_DariusDefeat
	msgbox FortreeCity_Gym_Text_DariusPostBattle, MSGBOX_AUTOCLOSE
	end

FortreeCity_Gym_EventScript_GymGuide::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_FORTREE_GYM, FortreeCity_Gym_EventScript_GymGuidePostVictory
	msgbox FortreeCity_Gym_Text_GymGuideAdvice, MSGBOX_DEFAULT
	release
	end

FortreeCity_Gym_EventScript_GymGuidePostVictory::
	msgbox FortreeCity_Gym_Text_GymGuidePostVictory, MSGBOX_DEFAULT
	release
	end

FortreeCity_Gym_EventScript_LeftGymStatue::
	lockall
	goto_if_set FLAG_BADGE06_GET, FortreeCity_Gym_EventScript_GymStatueCertified
	goto FortreeCity_Gym_EventScript_GymStatue
	end

FortreeCity_Gym_EventScript_RightGymStatue::
	lockall
	goto_if_set FLAG_BADGE06_GET, FortreeCity_Gym_EventScript_GymStatueCertified
	goto FortreeCity_Gym_EventScript_GymStatue
	end

FortreeCity_Gym_EventScript_GymStatueCertified::
	msgbox FortreeCity_Gym_Text_GymStatueCertified, MSGBOX_DEFAULT
	releaseall
	end

FortreeCity_Gym_EventScript_GymStatue::
	msgbox FortreeCity_Gym_Text_GymStatue, MSGBOX_DEFAULT
	releaseall
	end

FortreeCity_Gym_Text_GymGuideAdvice:
	.string "E aí, tudo bem, futuro CAMPEÃO\n"
	.string "{PLAYER}?\p"
	.string "WINONA, a LÍDER do GINÁSIO de FORTREE,\n"
	.string "é mestra em POKéMON VOADORES.\p"
	.string "Ela espera no fundo do GINÁSIO, atrás\n"
	.string "das portas giratórias.\p"
	.string "Espera por novos desafiantes que\n"
	.string "queiram alçar voo!\p"
	.string "Certo, vá com tudo!$"

FortreeCity_Gym_Text_GymGuidePostVictory:
	.string "Você conseguiu! Decolou!$"

FortreeCity_Gym_Text_JaredIntro:
	.string "Contemple o elegante estilo de batalha\n"
	.string "dos POKéMON pássaros!$"

FortreeCity_Gym_Text_JaredDefeat:
	.string "Você… Você é forte…$"

FortreeCity_Gym_Text_JaredPostBattle:
	.string "Um TREINADOR precisa de esperteza para\n"
	.string "lidar com imprevistos.\p"
	.string "Você tem esperteza para chegar à nossa\n"
	.string "LÍDER?$"

FortreeCity_Gym_Text_EdwardoIntro:
	.string "Quem ama POKéMON pássaros sonha\n"
	.string "entrar neste GINÁSIO.\p"
	.string "Como membro do GINÁSIO de FORTREE, não\n"
	.string "posso perder!$"

FortreeCity_Gym_Text_EdwardoDefeat:
	.string "Foi um peso grande demais para mim…$"

FortreeCity_Gym_Text_EdwardoPostBattle:
	.string "O mundo é enorme, e há incontáveis\n"
	.string "TREINADORES fortes.\p"
	.string "Vou continuar treinando para ficar\n"
	.string "ainda mais forte.$"

FortreeCity_Gym_Text_FlintIntro:
	.string "A WINONA, nossa LÍDER, nem precisa\n"
	.string "cuidar de você!\p"
	.string "Eu já basto!$"

FortreeCity_Gym_Text_FlintDefeat:
	.string "WINONA, eu… perdi!$"

FortreeCity_Gym_Text_FlintPostBattle:
	.string "A WINONA é linda e forte. É a LÍDER\n"
	.string "perfeita!\p"
	.string "Fiquei vermelho…$"

FortreeCity_Gym_Text_AshleyIntro:
	.string "A WINONA me ensinou em pessoa! Não vai\n"
	.string "me vencer fácil!$"

FortreeCity_Gym_Text_AshleyDefeat:
	.string "Fui derrotado…$"

FortreeCity_Gym_Text_AshleyPostBattle:
	.string "Graças à WINONA, o povo de FORTREE vive\n"
	.string "sem medo.$"

FortreeCity_Gym_Text_HumbertoIntro:
	.string "Quando a WINONA batalha, seu rosto\n"
	.string "brilha com uma linda determinação…\p"
	.string "Não vou deixar você ver essa cena tão\n"
	.string "bela!$"

FortreeCity_Gym_Text_HumbertoDefeat:
	.string "Urk! Não consegui parar você.$"

FortreeCity_Gym_Text_HumbertoPostBattle:
	.string "Cuidado! Se ficar distraído olhando a\n"
	.string "WINONA, vai despencar!$"

FortreeCity_Gym_Text_DariusIntro:
	.string "Saiba que existem POKéMON VOADORES de\n"
	.string "todo tipo.\p"
	.string "Você sabe disso, certo?$"

FortreeCity_Gym_Text_DariusDefeat:
	.string "Parece que você entende do assunto!$"

FortreeCity_Gym_Text_DariusPostBattle:
	.string "Tá, você me venceu. Mas cuidado! Os\n"
	.string "POKéMON da nossa LÍDER WINONA não\l"
	.string "brincam em serviço.$"

FortreeCity_Gym_Text_WinonaIntro:
	.string "Eu sou WINONA, a LÍDER do GINÁSIO\n"
	.string "POKéMON de FORTREE.\p"
	.string "Tornei-me uma só com os POKéMON\n"
	.string "pássaros e voei pelos céus…\p"
	.string "Por mais dura que fosse a batalha,\n"
	.string "vencemos com graça…\p"
	.string "Contemple a elegante coreografia dos\n"
	.string "POKéMON pássaros e minha!$"

FortreeCity_Gym_Text_WinonaDefeat:
	.string "Nunca vi um TREINADOR comandar\n"
	.string "POKéMON com mais graça do que eu…\p"
	.string "Em reconhecimento ao seu talento,\n"
	.string "ofereço esta INSÍGNIA.$"

FortreeCity_Gym_Text_ReceivedFeatherBadge:
	.string "{PLAYER} recebeu a FEATHER BADGE de\n"
	.string "WINONA.$"

FortreeCity_Gym_Text_ExplainFeatherBadgeTakeThis:
	.string "Com a FEATHER BADGE, todos os POKéMON\n"
	.string "até o nível 70 obedecem, mesmo os de\l"
	.string "troca.\p"
	.string "Você também pode usar o golpe de HM FLY\n"
	.string "fora de batalha.\p"
	.string "E isto… É um presente meu.$"

FortreeCity_Gym_Text_ExplainAerialAce:
	.string "O TM40 contém AERIAL ACE.\p"
	.string "A velocidade dele… Nenhum POKéMON\n"
	.string "consegue desviar.\p"
	.string "… … … … … …$"

FortreeCity_Gym_Text_RegisteredWinona:
	.string "A LÍDER WINONA foi registrada no\n"
	.string "POKéNAV.$"

FortreeCity_Gym_Text_WinonaPostBattle:
	.string "Embora eu tenha caído diante de você,\n"
	.string "seguirei fiel aos POKéMON pássaros.$"

FortreeCity_Gym_Text_GymStatue:
	.string "GINÁSIO POKéMON DE FORTREE CITY$"

FortreeCity_Gym_Text_GymStatueCertified:
	.string "GINÁSIO POKéMON DE FORTREE CITY\p"
	.string "TREINADORES APROVADOS POR WINONA:\n"
	.string "{PLAYER}$"

FortreeCity_Gym_Text_WinonaPreRematch:
	.string "WINONA: Nós, humanos, nunca escapamos\n"
	.string "da gravidade.\p"
	.string "Mas, buscando a excelência, temos o\n"
	.string "poder de voar!\p"
	.string "Você alcançou o topo como CAMPEÃO.\p"
	.string "Por favor, deixe-me ver seu poder em\n"
	.string "pleno voo!$"

FortreeCity_Gym_Text_WinonaRematchDefeat:
	.string "De novo não alcancei a sua altura…$"

FortreeCity_Gym_Text_WinonaPostRematch:
	.string "WINONA: Mesmo derrotada, as asas do meu\n"
	.string "coração não se quebraram.\p"
	.string "Posso me erguer e voar de novo, e de\n"
	.string "novo.\p"
	.string "Tenho certeza disso!$"

FortreeCity_Gym_Text_WinonaRematchNeedTwoMons:
	.string "WINONA: Nós, humanos, nunca escapamos\n"
	.string "da gravidade.\p"
	.string "Mas, buscando a excelência, temos o\n"
	.string "poder de voar!\p"
	.string "Você alcançou o topo como CAMPEÃO.\p"
	.string "Por favor, deixe-me ver seu poder em\n"
	.string "pleno voo!\p"
	.string "Ah, não… Você só tem um POKéMON?\p"
	.string "Volte com pelo menos dois, por favor.$"
