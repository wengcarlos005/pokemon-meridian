.equ REQUIRED_OWNED_MONS, 20

Route10_PokemonCenter_1F_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route10_PokemonCenter_1F_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	.byte 0

Route10_PokemonCenter_1F_OnTransition::
	setworldmapflag FLAG_WORLD_MAP_ROUTE10_POKEMON_CENTER_1F
	setrespawn HEAL_LOCATION_ROUTE10
	end

Route10_PokemonCenter_1F_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

Route10_PokemonCenter_1F_EventScript_FatMan::
	msgbox Route10_PokemonCenter_1F_Text_NuggetUselessSoldFor5000, MSGBOX_NPC
	end

Route10_PokemonCenter_1F_EventScript_Gentleman::
	msgbox Route10_PokemonCenter_1F_Text_EveryTypeStrongerThanOthers, MSGBOX_NPC
	end

Route10_PokemonCenter_1F_EventScript_Youngster::
	msgbox Route10_PokemonCenter_1F_Text_HeardGhostsHauntLavender, MSGBOX_NPC
	end

Route10_PokemonCenter_1F_EventScript_Aide::
	lock
	faceplayer
	call Route10_PokemonCenter_1F_EventScript_GetAideRequestInfo
	goto_if_set FLAG_GOT_EVERSTONE_FROM_OAKS_AIDE, Route10_PokemonCenter_1F_EventScript_AlreadyGotEverstone
	msgbox Route10_PokemonCenter_1F_Text_GiveEverstoneIfCaught20Mons, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Aide_EventScript_DeclineCheckMons
	setvar VAR_0x8004, 0
	specialvar VAR_RESULT, GetFrlgPokedexCount
	buffernumberstring STR_VAR_3, VAR_0x8006
	call Route10_PokemonCenter_1F_EventScript_GetAideRequestInfo
	goto_if_lt VAR_0x8006, REQUIRED_OWNED_MONS, Aide_EventScript_HaventCaughtEnough
	msgbox Route10_PokemonCenter_1F_Text_GreatHereYouGo
	checkitemspace ITEM_EVERSTONE
	goto_if_eq VAR_RESULT, FALSE, Aide_EventScript_NoRoomForItem
	giveitem_msg Route10_PokemonCenter_1F_Text_ReceivedEverstoneFromAide, ITEM_EVERSTONE
	setflag FLAG_GOT_EVERSTONE_FROM_OAKS_AIDE
	msgbox Route10_PokemonCenter_1F_Text_ExplainEverstone
	release
	end

Route10_PokemonCenter_1F_EventScript_AlreadyGotEverstone::
	msgbox Route10_PokemonCenter_1F_Text_ExplainEverstone
	release
	end

Route10_PokemonCenter_1F_EventScript_GetAideRequestInfo::
	buffernumberstring STR_VAR_1, REQUIRED_OWNED_MONS
	bufferitemname STR_VAR_2, ITEM_EVERSTONE
	return

Route10_PokemonCenter_1F_Text_EveryTypeStrongerThanOthers::
	.string "Os tipos de POKéMON se enfrentam de\n"
	.string "formas diferentes.\p"
	.string "Todo tipo é forte contra alguns e fraco\n"
	.string "contra outros.$"

Route10_PokemonCenter_1F_Text_NuggetUselessSoldFor5000::
	.string "Uma NUGGET não serve para nada. Então\n"
	.string "vendi a minha por ¥5000.$"

Route10_PokemonCenter_1F_Text_HeardGhostsHauntLavender::
	.string "Ouvi dizer que fantasmas assombram\n"
	.string "LAVENDER TOWN.$"

Route10_PokemonCenter_1F_Text_GiveEverstoneIfCaught20Mons::
	.string "Ah… {PLAYER}! Eu estava à sua procura!\p"
	.string "Sou eu, um dos AJUDANTES do PROF. OAK,\n"
	.string "que estão por toda parte.\p"
	.string "Se a sua POKéDEX tiver dados completos\n"
	.string "de vinte espécies, devo lhe dar uma\l"
	.string "recompensa do PROF. OAK.\p"
	.string "Ele me confiou esta EVERSTONE.\p"
	.string "Então, {PLAYER}, me diga.\p"
	.string "Já reuniu dados de pelo menos vinte\n"
	.string "tipos de POKéMON?$"

Route10_PokemonCenter_1F_Text_GreatHereYouGo::
	.string "Ótimo! Você já teve {STR_VAR_3} tipos\n"
	.string "de POKéMON!\p"
	.string "Parabéns! Aqui está!$"

Route10_PokemonCenter_1F_Text_ReceivedEverstoneFromAide::
	.string "{PLAYER} recebeu a EVERSTONE do\n"
	.string "AJUDANTE.$"

Route10_PokemonCenter_1F_Text_ExplainEverstone::
	.string "Evoluir POKéMON ajuda a completar a\n"
	.string "POKéDEX.\p"
	.string "Mas às vezes você não quer que um\n"
	.string "POKéMON evolua.\p"
	.string "Nesse caso, dê a EVERSTONE a ele.\p"
	.string "Segundo o PROFESSOR, ela impede a\n"
	.string "evolução.$"

