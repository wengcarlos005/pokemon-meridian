ThreeIsland_Port_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, ThreeIsland_Port_OnTransition
	.byte 0

ThreeIsland_Port_OnTransition::
	clearflag FLAG_SYS_PC_STORAGE_DISABLED
	setflag FLAG_SEVII_DETOUR_FINISHED
	end

ThreeIsland_Port_EventScript_Woman::
	lock
	faceplayer
	goto_if_ge VAR_MAP_SCENE_TWO_ISLAND_JOYFUL_GAME_CORNER, 2, ThreeIsland_Port_EventScript_WomanLostelleFound
	goto_if_ge VAR_MAP_SCENE_THREE_ISLAND, 4, ThreeIsland_Port_EventScript_WomanBikersGone
	msgbox ThreeIsland_Port_Text_IllCallThePolice
	release
	end

ThreeIsland_Port_EventScript_WomanLostelleFound::
	msgbox ThreeIsland_Port_Text_EverythingTurnedOutForBest
	release
	end

ThreeIsland_Port_EventScript_WomanBikersGone::
	msgbox ThreeIsland_Port_Text_ThankGoodnessBikersGone
	release
	end

ThreeIsland_Port_EventScript_Biker1::
	msgbox ThreeIsland_Port_Text_WereKantoRiderFederation, MSGBOX_NPC
	end

ThreeIsland_Port_EventScript_Biker2::
	lock
	msgbox ThreeIsland_Port_Text_ForkOverMoney
	release
	end

ThreeIsland_Port_Text_WereKantoRiderFederation::
	.string "Somos a FEDERAÇÃO DE MOTOQUEIROS DE\n"
	.string "KANTO! Vrum! Vavavavrum! Vrum!\p"
	.string "Minha moto é fraquinha, então faço o\n"
	.string "barulho com a boca!$"

ThreeIsland_Port_Text_ForkOverMoney::
	.string "Ei, ei, moça! Passe uma grana para cá!$"

ThreeIsland_Port_Text_IllCallThePolice::
	.string "Aiii!\p"
	.string "Q-quem são vocês?! V-vou chamar a\n"
	.string "polícia!$"

ThreeIsland_Port_Text_ThankGoodnessBikersGone::
	.string "Aqueles MOTOQUEIROS… Já foram?\p"
	.string "Ah, ainda bem! Eu estava apavorada!$"

ThreeIsland_Port_Text_EverythingTurnedOutForBest::
	.string "Os MOTOQUEIROS fugiram e a LOSTELLE\n"
	.string "apareceu, sã e salva.\p"
	.string "Tudo acabou bem!$"

