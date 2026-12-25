FourIsland_LoreleisHouse_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FourIsland_LoreleisHouse_OnTransition
	.byte 0

FourIsland_LoreleisHouse_OnTransition::
	special UpdateLoreleiDollCollection
	end

FourIsland_LoreleisHouse_EventScript_Lorelei::
	lock
	faceplayer
	goto_if_set FLAG_TALKED_TO_LORELEI_AFTER_WAREHOUSE, FourIsland_LoreleisHouse_EventScript_Lorelei3
	goto_if_set FLAG_DEFEATED_ROCKETS_IN_WAREHOUSE, FourIsland_LoreleisHouse_EventScript_Lorelei2
	msgbox FourIsland_LoreleisHouse_Text_IfAnythingWereToHappenToIsland
	release
	end

FourIsland_LoreleisHouse_EventScript_Lorelei2::
	setflag FLAG_TALKED_TO_LORELEI_AFTER_WAREHOUSE
	msgbox FourIsland_LoreleisHouse_Text_IllReturnToLeagueInShortWhile
	release
	end

FourIsland_LoreleisHouse_EventScript_Lorelei3::
	msgbox FourIsland_LoreleisHouse_Text_WillDoWhatICanHereAndNow
	release
	end

FourIsland_LoreleisHouse_EventScript_Doll::
	lock
	msgbox FourIsland_LoreleisHouse_Text_StuffedMonDollsGalore
	release
	end

FourIsland_LoreleisHouse_Text_IfAnythingWereToHappenToIsland::
	.string "LORELEI: Há algo que pesa no meu\n"
	.string "coração.\p"
	.string "Se acontecesse alguma coisa na ilha em\n"
	.string "que nasci…\p"
	.string "Eu nem ficaria sabendo, lá na LIGA\n"
	.string "POKéMON.\p"
	.string "Será que isso me faz irresponsável com\n"
	.string "o meu lar?$"

FourIsland_LoreleisHouse_Text_IllReturnToLeagueInShortWhile::
	.string "LORELEI: Então você resolveu todos os\n"
	.string "problemas daqui?\p"
	.string "Que maravilha.\p"
	.string "Quer dizer que não preciso ficar aqui o\n"
	.string "tempo todo.\p"
	.string "Obrigada…\p"
	.string "Logo vou voltar para a LIGA POKéMON.$"

FourIsland_LoreleisHouse_Text_WillDoWhatICanHereAndNow::
	.string "Não sei o que o futuro reserva, mas…\p"
	.string "Vou fazer o que posso, aqui e agora. É\n"
	.string "tudo que posso fazer.$"

FourIsland_LoreleisHouse_Text_StuffedMonDollsGalore::
	.string "Bichos de pelúcia POKéMON por toda\n"
	.string "parte!$"

