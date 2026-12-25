@ Main story of the saga. VAR_SAGA_CHAPTER:
@ 0 start, 1 met Linden (Route 3), 2 beat Vesper at Mt. Moon, 3 beat Vesper in Vermilion

Saga_EventScript_MeetLinden::
	lockall
	playse SE_PIN
	applymovement LOCALID_ROUTE3_LINDEN, Common_Movement_ExclamationMark
	waitmovement 0
	delay 30
	msgbox Saga_Text_Linden1, MSGBOX_DEFAULT
	giveitem ITEM_ANCHOR_COMPASS
	goto_if_eq VAR_RESULT, FALSE, Saga_EventScript_Close
	msgbox Saga_Text_Linden2, MSGBOX_DEFAULT
	giveitem ITEM_EXP_SHARE
	msgbox Saga_Text_Linden3, MSGBOX_DEFAULT
	setflag FLAG_SAGA_MET_LINDEN
	setvar VAR_SAGA_CHAPTER, 1
	goto Saga_EventScript_Close

Saga_EventScript_LindenRoute3::
	msgbox Saga_Text_Linden3, MSGBOX_NPC
	end

Saga_EventScript_VesperMtMoon::
	lockall
	playbgm MUS_ENCOUNTER_COOL, FALSE
	applymovement LOCALID_ROUTE4_VESPER, Common_Movement_ExclamationMark
	waitmovement 0
	delay 30
	msgbox Saga_Text_VesperMoon1, MSGBOX_DEFAULT
	setvar VAR_LAST_TALKED, LOCALID_ROUTE4_VESPER
	trainerbattle_no_intro TRAINER_VESPER_MT_MOON, Saga_Text_VesperMoonLose
	msgbox Saga_Text_VesperMoon2, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_SAGA_VESPER_MT_MOON
	setvar VAR_SAGA_CHAPTER, 2
	fadescreenswapbuffers FADE_TO_BLACK
	setflag FLAG_SAGA_HIDE_VESPER_MT_MOON
	setflag FLAG_SAGA_HIDE_LINDEN_PEWTER
	removeobject LOCALID_ROUTE4_VESPER
	fadescreenswapbuffers FADE_FROM_BLACK
	fadedefaultbgm
	releaseall
	end

@ Called on transition: characters of chapter 3 wait until the S.S. Anne has left.
Saga_EventScript_VermilionTransition::
	setflag FLAG_SAGA_HIDE_VESPER_VERMILION
	setflag FLAG_SAGA_HIDE_LINDEN_VERMILION
	setflag FLAG_SAGA_HIDE_MERIDIAN_SAILOR
	call_if_set FLAG_SAGA_SHIP_UNLOCKED, Saga_EventScript_ShowMeridianSailor
	goto_if_ne VAR_SAGA_CHAPTER, 2, Saga_EventScript_Return
	goto_if_lt VAR_MAP_SCENE_VERMILION_CITY, 2, Saga_EventScript_Return
	clearflag FLAG_SAGA_HIDE_VESPER_VERMILION
	clearflag FLAG_SAGA_HIDE_LINDEN_VERMILION
Saga_EventScript_Return::
	return

Saga_EventScript_ShowMeridianSailor::
	clearflag FLAG_SAGA_HIDE_MERIDIAN_SAILOR
	return

Saga_EventScript_VesperVermilionTrigger::
	goto_if_lt VAR_MAP_SCENE_VERMILION_CITY, 2, Saga_EventScript_End
Saga_EventScript_VesperVermilion::
	lockall
	playbgm MUS_ENCOUNTER_COOL, FALSE
	msgbox Saga_Text_VesperHarbor1, MSGBOX_DEFAULT
	setvar VAR_LAST_TALKED, LOCALID_VERMILION_VESPER
	trainerbattle_no_intro TRAINER_VESPER_VERMILION, Saga_Text_VesperHarborLose
	msgbox Saga_Text_VesperHarbor2, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_SAGA_VESPER_VERMILION
	setflag FLAG_SAGA_SHIP_UNLOCKED
	setvar VAR_SAGA_CHAPTER, 3
	fadescreenswapbuffers FADE_TO_BLACK
	setflag FLAG_SAGA_HIDE_VESPER_VERMILION
	removeobject LOCALID_VERMILION_VESPER
	clearflag FLAG_SAGA_HIDE_MERIDIAN_SAILOR
	fadescreenswapbuffers FADE_FROM_BLACK
	fadedefaultbgm
	msgbox Saga_Text_LindenHarbor, MSGBOX_DEFAULT
	closemessage
	warp MAP_SS_MERIDIAN_DECK, 10, 9
	waitstate
	releaseall
Saga_EventScript_End::
	end

Saga_EventScript_LindenVermilion::
	msgbox Saga_Text_LindenWarns, MSGBOX_NPC
	end

Saga_EventScript_BoardMeridian::
	lock
	faceplayer
	msgbox Saga_Text_Board, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, Saga_EventScript_Close
	closemessage
	warp MAP_SS_MERIDIAN_DECK, 14, 10
	waitstate
	release
	end

@ First arrival in Hoenn. Runs on the transition into Littleroot, so FLAG_SYS_* already
@ resolve to the Hoenn bank. The moving truck intro is skipped: the player came by ship.
Saga_EventScript_StartHoenn::
	call EventScript_ResetAllMapFlags
	setflag FLAG_SAGA_HOENN_STARTED
	setrespawn HEAL_LOCATION_OLDALE_TOWN
	setflag FLAG_SYS_POKEMON_GET
	setflag FLAG_SYS_POKEDEX_GET
	setflag FLAG_SYS_NATIONAL_DEX
	setflag FLAG_SYS_B_DASH
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_TRUCK
	setflag FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_TRUCK
	setflag FLAG_HIDE_LITTLEROOT_TOWN_MOM_OUTSIDE
	setvar VAR_LITTLEROOT_INTRO_STATE, 7
	setvar VAR_LITTLEROOT_HOUSES_STATE_BRENDAN, 2
	setvar VAR_LITTLEROOT_HOUSES_STATE_MAY, 2
	setvar VAR_LITTLEROOT_RIVAL_STATE, 3
	setvar VAR_LITTLEROOT_TOWN_STATE, 1
	return

@ First minutes of a later episode, with the save of the previous one already converted.
@ The region itself sets its own flags when the player lands (see Saga_EventScript_StartHoenn).
Saga_EventScript_StartEpisode::
	setflag FLAG_SYS_POKEMON_GET
	setflag FLAG_SYS_POKEDEX_GET
	setflag FLAG_SYS_NATIONAL_DEX
	setflag FLAG_SYS_B_DASH
	end

Saga_Text_Linden1:
	.string "MULHER: Espere! Não pise na linha!\p"
	.string "…Ah. Você não vê. Ninguém vê. Mas ela se\n"
	.string "mexeu quando você entrou!\p"
	.string "Sou PROF. LINDEN. Estudo os\n"
	.string "MERIDIANOS: os fios que unem as\l"
	.string "regiões.\p"
	.string "Cada um está preso a um POKéMON\n"
	.string "lendário. E eles estão se soltando.\p"
	.string "Esta agulha nunca apontou para uma\n"
	.string "pessoa antes. Por favor, fique com ela.$"
Saga_Text_Linden2:
	.string "LINDEN: Faça amizade com uma lenda e a\n"
	.string "BÚSSOLA dirá o que muda.\p"
	.string "Ah, e isto. A sua equipe vai precisar\n"
	.string "crescer junta.$"
Saga_Text_Linden3:
	.string "LINDEN: Pessoas de casaco cinza\n"
	.string "entraram no MT. MOON com um mapa.\p"
	.string "Elas se chamam CARTÓGRAFOS. Tenha\n"
	.string "cuidado do outro lado.$"
Saga_Text_VesperMoon1:
	.string "???: Essa agulha… Então LINDEN enfim\n"
	.string "achou alguém para carregá-la.\p"
	.string "Eu sou VESPER. Desenho mapas de\n"
	.string "lugares que vão desaparecer.\p"
	.string "Não vou tomá-la de você. Só quero ver\n"
	.string "se você a merece.$"
Saga_Text_VesperMoonLose:
	.string "VESPER: Hum. Ela não apontava para você\n"
	.string "por engano.$"
Saga_Text_VesperMoon2:
	.string "VESPER: As lendas sustentam o mundo,\n"
	.string "ela disse. Ela contou o que acontece\l"
	.string "quando uma delas solta?\p"
	.string "Pergunte sobre a cidade de HOLLOW. Não\n"
	.string "está em nenhum mapa. Eu verifiquei.$"
Saga_Text_VesperHarbor1:
	.string "LINDEN: VESPER, pare! É só uma criança\n"
	.string "com uma bússola!$"
Saga_Text_VesperHarborLose:
	.string "VESPER: …Você luta como quem ainda\n"
	.string "espera vencer.$"
Saga_Text_VesperHarbor2:
	.string "VESPER: Vamos cortar as linhas antes\n"
	.string "que arrebentem, uma região por vez.\p"
	.string "Ninguém mais vai cair com elas. Se tiver\n"
	.string "uma ideia melhor, ande logo.$"
Saga_Text_LindenHarbor:
	.string "LINDEN: Ela foi a minha melhor aluna.\n"
	.string "HOLLOW era o lar dela.\p"
	.string "Construí um navio para seguir as linhas.\n"
	.string "Suba a bordo do S.S. MERIDIAN!$"
Saga_Text_LindenWarns:
	.string "LINDEN: Aquela ali é VESPER… Por favor,\n"
	.string "fale com ela.$"
Saga_EventScript_CatchReward::
	lockall
	playfanfare MUS_LEVEL_UP
	message Saga_Text_CatchReward
	waitmessage
	waitfanfare
	goto Saga_EventScript_GiveReward

Saga_EventScript_BattleReward::
	lockall
	playfanfare MUS_LEVEL_UP
	message Saga_Text_BattleReward
	waitmessage
	waitfanfare
Saga_EventScript_GiveReward::
	waitbuttonpress
	giveitem VAR_0x8004, VAR_0x8005
	closemessage
	releaseall
	end

Saga_Text_CatchReward:
	.string "MARCO DA JORNADA!\n"
	.string "Espécies capturadas: {STR_VAR_1}!$"
Saga_Text_BattleReward:
	.string "MARCO DA JORNADA!\n"
	.string "Batalhas de TREINADOR: {STR_VAR_1}!$"
Saga_Text_Board:
	.string "O S.S. MERIDIAN está ancorado. Quer\n"
	.string "subir a bordo?$"

	.align 2
