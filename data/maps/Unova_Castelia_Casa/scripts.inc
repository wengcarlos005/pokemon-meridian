Unova_Castelia_Casa_MapScripts::
	.byte 0

Unova_Castelia_Casa_EventScript_Resident::
	msgbox Unova_Castelia_Casa_EventScript_Resident_Text, MSGBOX_NPC
	end

Unova_Castelia_Casa_EventScript_Resident_Text::
	.string "Daqui de cima, os navios parecem LAPRAS\n"
	.string "de brinquedo.$"

Unova_Castelia_Casa_EventScript_Pet::
	lock
	faceplayer
	playmoncry SPECIES_EMOLGA, CRY_MODE_NORMAL
	msgbox Unova_Castelia_Casa_EventScript_Pet_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Unova_Castelia_Casa_EventScript_Pet_Text::
	.string "EMOLGA: Huuum!$"

