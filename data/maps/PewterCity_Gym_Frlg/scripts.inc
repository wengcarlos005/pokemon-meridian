PewterCity_Gym_Frlg_MapScripts::
	.byte 0

PewterCity_Gym_EventScript_Brock::
	famechecker FAMECHECKER_BROCK, FCPICKSTATE_COLORED, UpdatePickStateFromSpecialVar8005
	trainerbattle_single TRAINER_LEADER_BROCK, PewterCity_Gym_Text_BrockIntro, PewterCity_Gym_Text_BrockDefeat, PewterCity_Gym_EventScript_DefeatedBrock, NO_MUSIC
	goto_if_unset FLAG_GOT_TM39_FROM_BROCK, PewterCity_Gym_EventScript_GiveTM39
	msgbox PewterCity_Gym_Text_BrockPostBattle
	release
	end

PewterCity_Gym_EventScript_DefeatedBrock::
	famechecker FAMECHECKER_BROCK, 1
	setflag FLAG_DEFEATED_BROCK
	setflag FLAG_BADGE01_GET
	setvar VAR_MAP_SCENE_PEWTER_CITY, 1
	setflag FLAG_HIDE_PEWTER_CITY_GYM_GUIDE
	clearflag FLAG_HIDE_PEWTER_CITY_RUNNING_SHOES_GUY
	set_gym_trainers_frlg 1
	goto PewterCity_Gym_EventScript_GiveTM39
	end

PewterCity_Gym_EventScript_GiveTM39::
	msgbox PewterCity_Gym_Text_TakeThisWithYou
	checkitemspace ITEM_TM39
	goto_if_eq VAR_RESULT, FALSE, PewterCity_Gym_EventScript_NoRoomForTM39
	giveitem_msg PewterCity_Gym_Text_ReceivedTM39FromBrock, ITEM_TM39
	setflag FLAG_GOT_TM39_FROM_BROCK
	msgbox PewterCity_Gym_Text_ExplainTM39
	release
	end

PewterCity_Gym_EventScript_NoRoomForTM39::
	msgbox PewterCity_Gym_Text_DontHaveRoomForThis
	release
	end

PewterCity_Gym_EventScript_Liam::
	trainerbattle_single TRAINER_CAMPER_LIAM, PewterCity_Gym_Text_LiamIntro, PewterCity_Gym_Text_LiamDefeat
	msgbox PewterCity_Gym_Text_LiamPostBattle, MSGBOX_AUTOCLOSE
	end

PewterCity_Gym_EventScript_GymGuy::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_BROCK, PewterCity_Gym_EventScript_GymGuyPostVictory
	msgbox PewterCity_Gym_Text_LetMeTakeYouToTheTop, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, PewterCity_Gym_EventScript_GymGuyTakeMeToTop
	goto_if_eq VAR_RESULT, NO, PewterCity_Gym_EventScript_GymGuyDontTakeMeToTop
	end

PewterCity_Gym_EventScript_GymGuyPostVictory::
	msgbox PewterCity_Gym_Text_YoureChampMaterial
	release
	end

PewterCity_Gym_EventScript_GymGuyTakeMeToTop::
	msgbox PewterCity_Gym_Text_LetsGetHappening
	goto PewterCity_Gym_EventScript_GymGuyAdvice
	end

PewterCity_Gym_EventScript_GymGuyDontTakeMeToTop::
	msgbox PewterCity_Gym_Text_ItsFreeLetsGetHappening
	goto PewterCity_Gym_EventScript_GymGuyAdvice
	end

PewterCity_Gym_EventScript_GymGuyAdvice::
	msgbox PewterCity_Gym_Text_TryDifferentPartyOrders
	release
	end

PewterCity_Gym_EventScript_GymStatue::
	lockall
	goto_if_set FLAG_BADGE01_GET, PewterCity_Gym_EventScript_GymStatuePostVictory
	msgbox PewterCity_Gym_Text_GymStatue
	releaseall
	end

PewterCity_Gym_EventScript_GymStatuePostVictory::
	msgbox PewterCity_Gym_Text_GymStatuePlayerWon
	releaseall
	end

PewterCity_Gym_Text_BrockIntro::
	.string "Então você veio. Eu sou BROCK, o LÍDER\n"
	.string "DO GINÁSIO de PEWTER.\p"
	.string "A minha vontade, dura como rocha,\n"
	.string "aparece até nos meus POKéMON.\p"
	.string "Eles são firmes e têm determinação de\n"
	.string "verdade.\p"
	.string "Isso mesmo: todos os meus POKéMON são\n"
	.string "do tipo ROCK!\p"
	.string "Fuhaha! Vai me desafiar sabendo que vai\n"
	.string "perder?\p"
	.string "É a honra de TREINADOR que obriga você\n"
	.string "a me desafiar.\p"
	.string "Pois bem! Mostre o seu melhor!{PLAY_BGM}{MUS_RG_ENCOUNTER_GYM_LEADER}$"

PewterCity_Gym_Text_BrockDefeat::
	.string "Subestimei você, e por isso perdi.\p"
	.string "Como prova da sua vitória, eu lhe\n"
	.string "concedo a… BOULDERBADGE oficial da\l"
	.string "LIGA POKéMON.\p"
	.string "{FONT_NORMAL}{PLAYER} recebeu a BOULDERBADGE de\n"
	.string "BROCK!{PAUSE_MUSIC}{PLAY_BGM}{MUS_OBTAIN_BADGE}{PAUSE 0xFE}{PAUSE 0x56}{RESUME_MUSIC}\p"
	.string "{FONT_MALE}Só de ter a BOULDERBADGE, os seus\n"
	.string "POKéMON ficam mais poderosos.\p"
	.string "Ela também permite usar o golpe FLASH\n"
	.string "fora da batalha.\p"
	.string "É claro que um POKéMON precisa saber\n"
	.string "FLASH para isso.$"

PewterCity_Gym_Text_TakeThisWithYou::
	.string "Espere! Leve isto com você.$"

PewterCity_Gym_Text_ReceivedTM39FromBrock::
	.string "{PLAYER} recebeu a TM39 de BROCK.$"

PewterCity_Gym_Text_ExplainTM39::
	.string "Uma TM, Máquina Técnica, guarda uma\n"
	.string "técnica para POKéMON.\p"
	.string "Ao usá-la, você ensina o golpe a um\n"
	.string "POKéMON.\p"
	.string "Escolha com cuidado quem vai aprender.\p"
	.string "Bom… a TM39 contém ROCK TOMB.\p"
	.string "Ele joga rochas no oponente e diminui a\n"
	.string "VELOCIDADE dele.$"

PewterCity_Gym_Text_BrockPostBattle::
	.string "Há TREINADORES de todo tipo neste\n"
	.string "mundo imenso.\p"
	.string "Você parece ter muito talento para\n"
	.string "isso.\p"
	.string "Então deixe-me dar uma sugestão.\p"
	.string "Vá ao GINÁSIO de CERULEAN e teste as\n"
	.string "suas habilidades.$"

PewterCity_Gym_Text_DontHaveRoomForThis::
	.string "Você não tem espaço para isto.$"

PewterCity_Gym_Text_LiamIntro::
	.string "Pare aí mesmo!\p"
	.string "Você está a dez mil anos-luz de\n"
	.string "enfrentar BROCK!$"

PewterCity_Gym_Text_LiamDefeat::
	.string "Droga!\p"
	.string "Ano-luz não é tempo… É distância!$"

PewterCity_Gym_Text_LiamPostBattle::
	.string "Você manda bem. …Mas não tão bem\n"
	.string "quanto BROCK!$"

PewterCity_Gym_Text_LetMeTakeYouToTheTop::
	.string "Olá! Você quer sonhar alto?\p"
	.string "Tem coragem de sonhar em ser CAMPEÃO\n"
	.string "POKéMON?\p"
	.string "Eu não sou TREINADOR, mas posso\n"
	.string "ensinar como vencer.\p"
	.string "Vou levar você ao topo!$"

PewterCity_Gym_Text_LetsGetHappening::
	.string "Isso! Vamos nessa!$"

PewterCity_Gym_Text_TryDifferentPartyOrders::
	.string "O primeiro POKéMON a entrar é o que está\n"
	.string "à esquerda na LISTA DE POKéMON.\p"
	.string "Mudar a ordem pode dar vantagem.\p"
	.string "Teste ordens diferentes para cada\n"
	.string "oponente.$"

PewterCity_Gym_Text_ItsFreeLetsGetHappening::
	.string "É de graça! Vamos nessa!$"

PewterCity_Gym_Text_YoureChampMaterial::
	.string "Bem que eu falei! Você tem futuro de\n"
	.string "CAMPEÃO!$"

PewterCity_Gym_Text_GymStatue::
	.string "GINÁSIO POKéMON DE PEWTER LÍDER:\n"
	.string "BROCK\p"
	.string "QUEM JÁ VENCEU: {RIVAL}$"

PewterCity_Gym_Text_GymStatuePlayerWon::
	.string "GINÁSIO POKéMON DE PEWTER LÍDER:\n"
	.string "BROCK\p"
	.string "QUEM JÁ VENCEU: {RIVAL}, {PLAYER}$"

