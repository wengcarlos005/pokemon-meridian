Sinnoh_Eterna_Bicicletas_MapScripts::
	.byte 0

Sinnoh_Eterna_Bicicletas_EventScript_Resident::
	msgbox Sinnoh_Eterna_Bicicletas_EventScript_Resident_Text, MSGBOX_NPC
	end

Sinnoh_Eterna_Bicicletas_EventScript_Resident_Text::
	.string "Dizem que o tempo passa mais devagar\n"
	.string "aqui. Por isso eu me atraso.$"

Sinnoh_Eterna_Bicicletas_EventScript_Pet::
	lock
	faceplayer
	playmoncry SPECIES_CHERUBI, CRY_MODE_NORMAL
	msgbox Sinnoh_Eterna_Bicicletas_EventScript_Pet_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Sinnoh_Eterna_Bicicletas_EventScript_Pet_Text::
	.string "CHERUBI: (Ele quer brincar!)$"

