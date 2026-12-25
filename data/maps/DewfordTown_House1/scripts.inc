DewfordTown_House1_MapScripts::
	.byte 0

DewfordTown_House1_EventScript_Man::
	msgbox DewfordTown_House1_Text_LotToBeSaidForLivingOnIsland, MSGBOX_NPC
	end

DewfordTown_House1_EventScript_Woman::
	msgbox DewfordTown_House1_Text_LifeGoesSlowlyOnIsland, MSGBOX_NPC
	end

DewfordTown_House1_EventScript_Zigzagoon::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_ZIGZAGOON, CRY_MODE_NORMAL
	msgbox DewfordTown_House1_Text_Zigzagoon, MSGBOX_DEFAULT
	waitmoncry
	release
	end

DewfordTown_House1_Text_LotToBeSaidForLivingOnIsland:
	.string "Há muita coisa boa em viver numa ilhota\n"
	.string "assim, em harmonia com os POKéMON e a\l"
	.string "família.$"

DewfordTown_House1_Text_LifeGoesSlowlyOnIsland:
	.string "Deixei a grande SLATEPORT CITY quando\n"
	.string "me casei com meu marido aqui.\p"
	.string "A vida passa devagar nesta ilhota. Mas\n"
	.string "viver cercada por este mar lindo também\l"
	.string "é felicidade.$"

DewfordTown_House1_Text_Zigzagoon:
	.string "ZIGZAGOON: Guguuh!$"

