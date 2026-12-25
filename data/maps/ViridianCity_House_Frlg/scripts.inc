ViridianCity_House_Frlg_MapScripts::
	.byte 0

ViridianCity_House_EventScript_BaldingMan::
	msgbox ViridianCity_House_Text_NicknamingIsFun, MSGBOX_NPC
	end

ViridianCity_House_EventScript_LittleGirl::
	msgbox ViridianCity_House_Text_MyDaddyLovesMonsToo, MSGBOX_NPC
	end

ViridianCity_House_EventScript_Speary::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_SPEAROW, CRY_MODE_NORMAL
	msgbox ViridianCity_House_Text_Speary
	waitmoncry
	release
	end

ViridianCity_House_EventScript_NicknameSign::
	msgbox ViridianCity_House_Text_SpearowNameSpeary, MSGBOX_SIGN
	end

ViridianCity_House_Text_NicknamingIsFun::
	.string "Inventar apelidos é divertido, mas não\n"
	.string "é tão fácil.\p"
	.string "Nomes criativos são legais, mas os\n"
	.string "simples são mais fáceis de lembrar.$"

ViridianCity_House_Text_MyDaddyLovesMonsToo::
	.string "Meu papai também adora POKéMON.$"

ViridianCity_House_Text_Speary::
	.string "SPEARY: Piu-piu!$"

ViridianCity_House_Text_SpearowNameSpeary::
	.string "SPEAROW Nome: SPEARY$"

