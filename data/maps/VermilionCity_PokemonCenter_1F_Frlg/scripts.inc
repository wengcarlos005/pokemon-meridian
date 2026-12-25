VermilionCity_PokemonCenter_1F_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, VermilionCity_PokemonCenter_1F_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	.byte 0

VermilionCity_PokemonCenter_1F_OnTransition::
	setrespawn HEAL_LOCATION_VERMILION_CITY
	end

VermilionCity_PokemonCenter_1F_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

VermilionCity_PokemonCenter_1F_EventScript_Man::
	msgbox VermilionCity_PokemonCenter_1F_Text_PoisonedMonFaintedWhileWalking, MSGBOX_NPC
	end

VermilionCity_PokemonCenter_1F_EventScript_Hiker::
	msgbox VermilionCity_PokemonCenter_1F_Text_TrainerMonsStrongerThanWild, MSGBOX_NPC
	end

VermilionCity_PokemonCenter_1F_EventScript_Youngster::
	msgbox VermilionCity_PokemonCenter_1F_Text_AllMonWeakToSpecificTypes, MSGBOX_NPC
	end

VermilionCity_PokemonCenter_1F_EventScript_VSSeekerWoman::
	lock
	faceplayer
	goto_if_set FLAG_GOT_VS_SEEKER, VermilionCity_PokemonCenter_1F_EventScript_ExplainVSSeeker
	msgbox VermilionCity_PokemonCenter_1F_Text_UrgeToBattleSomeoneAgain
	setflag FLAG_GOT_VS_SEEKER
	giveitem ITEM_VS_SEEKER
	goto_if_eq VAR_RESULT, FALSE, EventScript_BagIsFull
	msgbox VermilionCity_PokemonCenter_1F_Text_UseDeviceForRematches
	release
	end

VermilionCity_PokemonCenter_1F_EventScript_ExplainVSSeeker::
	msgbox VermilionCity_PokemonCenter_1F_Text_ExplainVSSeeker
	release
	end

VermilionCity_PokemonCenter_1F_Text_TrainerMonsStrongerThanWild::
	.string "Mesmo no mesmo nível, dois POKéMON\n"
	.string "podem ter atributos e habilidades bem\l"
	.string "diferentes.\p"
	.string "Um POKéMON criado por um TREINADOR é\n"
	.string "mais forte que um selvagem.$"

VermilionCity_PokemonCenter_1F_Text_PoisonedMonFaintedWhileWalking::
	.string "O meu POKéMON foi envenenado! Ele\n"
	.string "desmaiou no meio do caminho!$"

VermilionCity_PokemonCenter_1F_Text_AllMonWeakToSpecificTypes::
	.string "É verdade que um POKéMON de nível mais\n"
	.string "alto é mais poderoso…\p"
	.string "Mas todos têm fraqueza contra certos\n"
	.string "tipos.\p"
	.string "Pelo jeito, não existe um POKéMON forte\n"
	.string "contra tudo.$"

VermilionCity_PokemonCenter_1F_Text_UrgeToBattleSomeoneAgain::
	.string "A vontade de enfrentar de novo alguém\n"
	.string "com quem você já batalhou…\p"
	.string "Já sentiu isso? Aposto que sim.\p"
	.string "Eu também queria enfrentar certas\n"
	.string "pessoas muitas e muitas vezes.\p"
	.string "Por isso estou distribuindo isto. Fique\n"
	.string "com um!$"

VermilionCity_PokemonCenter_1F_Text_UseDeviceForRematches::
	.string "Com esse aparelho, você acha\n"
	.string "TREINADORES que querem revanche.\p"
	.string "Mas é preciso carregar a bateria antes\n"
	.string "de usar.$"

VermilionCity_PokemonCenter_1F_Text_ExplainVSSeeker::
	.string "Como se usa o VS SEEKER? É muito fácil.\p"
	.string "Ele faz bip-bip-bip, e os TREINADORES\n"
	.string "em volta percebem.\p"
	.string "Se alguém quiser revanche, ele avisa na\n"
	.string "hora.\p"
	.string "Carregue a bateria e use quando estiver\n"
	.string "em uma rota.$"
