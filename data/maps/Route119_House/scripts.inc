Route119_House_MapScripts::
	.byte 0

Route119_House_EventScript_Woman::
	msgbox Route119_House_Text_RumorAboutCaveOfOrigin, MSGBOX_NPC
	end

Route119_House_EventScript_Wingull::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_WINGULL, CRY_MODE_NORMAL
	msgbox Route119_House_Text_Wingull, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Route119_House_Text_RumorAboutCaveOfOrigin:
	.string "Ouvi falar de uma caverna chamada CAVE\n"
	.string "OF ORIGIN.\p"
	.string "Dizem que lá os espíritos dos POKéMON\n"
	.string "revivem. Será que isso pode acontecer?$"

Route119_House_Text_Wingull:
	.string "WINGULL: Pihyoh!$"

