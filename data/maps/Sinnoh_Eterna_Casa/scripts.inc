Sinnoh_Eterna_Casa_MapScripts::
	.byte 0

Sinnoh_Eterna_Casa_EventScript_Resident::
	lock
	faceplayer
	goto_if_set FLAG_SINNOH_GIFT_ETERNA_CASA, Sinnoh_Eterna_Casa_EventScript_Resident_Done
	msgbox Sinnoh_Eterna_Casa_EventScript_Resident_Text, MSGBOX_DEFAULT
	giveitem ITEM_GRASSIUM_Z
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_SINNOH_GIFT_ETERNA_CASA
Sinnoh_Eterna_Casa_EventScript_Resident_Done::
	msgbox Sinnoh_Eterna_Casa_EventScript_Resident_After, MSGBOX_DEFAULT
	release
	end

Sinnoh_Eterna_Casa_EventScript_Resident_Text::
	.string "O dono da loja de bicicletas ganhou\n"
	.string "este cristal numa aposta.\p"
	.string "Não sabe usar. Você sabe!$"

Sinnoh_Eterna_Casa_EventScript_Resident_After::
	.string "Pose, brilho e BUM! Foi assim que ele me\n"
	.string "explicou.$"

