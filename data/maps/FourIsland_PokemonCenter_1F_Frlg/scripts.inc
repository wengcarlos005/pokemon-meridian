FourIsland_PokemonCenter_1F_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FourIsland_PokemonCenter_1F_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	.byte 0

FourIsland_PokemonCenter_1F_OnTransition::
	setrespawn HEAL_LOCATION_FOUR_ISLAND
	end

FourIsland_PokemonCenter_1F_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

FourIsland_PokemonCenter_1F_EventScript_Man::
	msgbox FourIsland_PokemonCenter_1F_Text_RareIceMonsInCave, MSGBOX_NPC
	end

FourIsland_PokemonCenter_1F_EventScript_Woman::
	msgbox FourIsland_PokemonCenter_1F_Text_DayCarePeopleFoundEggBefore, MSGBOX_NPC
	end

FourIsland_PokemonCenter_1F_EventScript_Gentleman::
	msgbox FourIsland_PokemonCenter_1F_Text_NewPokemonJournalHasntArrived, MSGBOX_NPC
	end

@ The 5 texts below are supposed to be in FourIsland_House1
Text_BodySlamTeach::
	.string "Pronto? Boing!\p"
	.string "É uma disputa de BODY SLAM para ver\n"
	.string "quem desiste primeiro.\p"
	.string "Se você entrasse, seria esmagado feito\n"
	.string "um inseto…\p"
	.string "Que tal eu ensinar BODY SLAM a um\n"
	.string "POKéMON seu?$"

Text_BodySlamDeclined::
	.string "Volte sempre! Boing!$"

Text_BodySlamWhichMon::
	.string "Qual POKéMON quer aprender BODY SLAM?$"

Text_BodySlamTaught::
	.string "Boioing!$"

FourIsland_House1_Text_FatMan::
	.string "それ　ぼよーん！\n"
	.string "おまえ　おもいなあー！$"

FourIsland_PokemonCenter_1F_Text_RareIceMonsInCave::
	.string "Um POKéMON raro do tipo GELO vive na\n"
	.string "caverna.\p"
	.string "Muita gente vem aqui na esperança de\n"
	.string "vê-lo.$"

FourIsland_PokemonCenter_1F_Text_DayCarePeopleFoundEggBefore::
	.string "Hein? Um OVO POKéMON? …Não faço ideia.\p"
	.string "…Ah, espere. O pessoal da CRECHE\n"
	.string "POKéMON comentou alguma coisa.\p"
	.string "Eles disseram que já encontraram OVOS\n"
	.string "por lá.$"

FourIsland_PokemonCenter_1F_Text_NewPokemonJournalHasntArrived::
	.string "O que é isto?\p"
	.string "O novo JORNAL POKéMON ainda não chegou\n"
	.string "a esta ilha?$"

