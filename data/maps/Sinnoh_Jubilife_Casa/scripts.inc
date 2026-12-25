Sinnoh_Jubilife_Casa_MapScripts::
	.byte 0

Sinnoh_Jubilife_Casa_EventScript_Resident::
	msgbox Sinnoh_Jubilife_Casa_EventScript_Resident_Text, MSGBOX_NPC
	end

Sinnoh_Jubilife_Casa_EventScript_Resident_Text::
	.string "De noite dá para ver as luzes da torre\n"
	.string "lá de SANDGEM.$"

Sinnoh_Jubilife_Casa_EventScript_Pet::
	lock
	faceplayer
	playmoncry SPECIES_CHATOT, CRY_MODE_NORMAL
	msgbox Sinnoh_Jubilife_Casa_EventScript_Pet_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Sinnoh_Jubilife_Casa_EventScript_Pet_Text::
	.string "CHATOT: (Ele abana o rabo.)$"

