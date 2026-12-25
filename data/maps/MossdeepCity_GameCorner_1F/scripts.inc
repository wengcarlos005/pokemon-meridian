MossdeepCity_GameCorner_1F_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, MossdeepCity_GameCorner_1F_OnFrame
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, MossdeepCity_GameCorner_1F_OnWarp
	map_script MAP_SCRIPT_ON_LOAD, CableClub_OnLoad
	.byte 0

MossdeepCity_GameCorner_1F_OnWarp:
	map_script_2 VAR_CABLE_CLUB_STATE, USING_MINIGAME, CableClub_EventScript_CheckTurnAttendant
	.2byte 0

MossdeepCity_GameCorner_1F_OnFrame:
	map_script_2 VAR_CABLE_CLUB_STATE, USING_MINIGAME, CableClub_EventScript_ExitMinigameRoom
	.2byte 0

@ Script is redundant, the label in the goto also does lock and faceplayer
MossdeepCity_GameCorner_1F_EventScript_InfoMan::
	lock
	faceplayer
	goto MossdeepCity_GameCorner_1F_EventScript_InfoMan2
	release
	end

@ Script is redundant, the label in the goto also does lock and faceplayer
MossdeepCity_GameCorner_1F_EventScript_OldMan::
	lock
	faceplayer
	goto MossdeepCity_GameCorner_1F_EventScript_OldMan2
	release
	end


@ Everything below is leftover from RS
@ The house that was here in RS was moved to Sootopolis and replaced by the Game Corner
@ The text below is unused and duplicated in its replacement in Sootopolis City
@ And the BG Door event was moved inaccessibly into a wall

RS_MysteryEventsHouse_EventScript_Door::
	msgbox RS_MysteryEventsHouse_Text_DoorIsLocked, MSGBOX_SIGN
	end

RS_MysteryEventsHouse_Text_OldManGreeting:
	.string "Quando jovem, viajei o mundo como\n"
	.string "TREINADOR POKéMON.\p"
	.string "Agora que sou um velho rabugento, minha\n"
	.string "única diversão é ver os jovens\l"
	.string "batalharem.$"

RS_MysteryEventsHouse_Text_DoorIsLocked:
	.string "A porta parece trancada.$"

RS_MysteryEventsHouse_Text_ChallengeVisitingTrainer:
	.string "{STR_VAR_1}, um TREINADOR, está de\n"
	.string "visita na minha casa.\p"
	.string "Quer desafiar {STR_VAR_1}?$"

RS_MysteryEventsHouse_Text_YouWontBattle:
	.string "Não vai batalhar? Que pena que não vou\n"
	.string "poder assistir…$"

RS_MysteryEventsHouse_Text_KeepItToA3On3:
	.string "Ah, ótimo, ótimo!\p"
	.string "Mas minha casa não é muito resistente.\p"
	.string "Posso pedir que seja só de 3 contra 3?$"

RS_MysteryEventsHouse_Text_SaveYourProgress:
	.string "Antes da batalha, salve seu progresso.$"

RS_MysteryEventsHouse_Text_HopeToSeeAGoodMatch:
	.string "Espero ver uma boa luta!$"

RS_MysteryEventsHouse_Text_BattleTie:
	.string "Então deu empate.\p"
	.string "Foi uma luta brilhante, em que ninguém\n"
	.string "cedeu um passo!$"

RS_MysteryEventsHouse_Text_BattleWon:
	.string "Foi magnífico!\p"
	.string "Ora, foi como me ver de novo na\n"
	.string "juventude!$"

RS_MysteryEventsHouse_Text_BattleLost:
	.string "Ah, que pena!\p"
	.string "Mas foi uma boa luta. Espero que vença\n"
	.string "da próxima vez.$"
