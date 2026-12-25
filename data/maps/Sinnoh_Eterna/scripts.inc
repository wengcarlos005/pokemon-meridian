Sinnoh_Eterna_MapScripts::
	.byte 0

Sinnoh_Eterna_EventScript_Sign1::
	msgbox Sinnoh_Eterna_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Sinnoh_Eterna_EventScript_Sign1_Text::
	.string "ETERNA\p"
	.string "Cidade da história viva.$"

Sinnoh_Eterna_EventScript_Sign2::
	msgbox Sinnoh_Eterna_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Sinnoh_Eterna_EventScript_Sign2_Text::
	.string "GINÁSIO DE ETERNA\p"
	.string "LÍDER: GARDENIA\p"
	.string "A mestra das plantas vívidas!$"

Sinnoh_Eterna_EventScript_GateN::
	msgbox Sinnoh_Eterna_EventScript_GateN_Text, MSGBOX_NPC
	end

Sinnoh_Eterna_EventScript_GateN_Text::
	.string "Caiu uma pedra enorme no caminho.\p"
	.string "Estamos tirando! Com 6 INSÍGNIAs você\n"
	.string "ajuda a gente.$"

Sinnoh_Eterna_EventScript_Npc1::
	msgbox Sinnoh_Eterna_EventScript_Npc1_Text, MSGBOX_NPC
	end

Sinnoh_Eterna_EventScript_Npc1_Text::
	.string "A estátua do parque é de um deus. Ou de\n"
	.string "dois. Ninguém concorda.$"

Sinnoh_Eterna_EventScript_Npc2::
	msgbox Sinnoh_Eterna_EventScript_Npc2_Text, MSGBOX_NPC
	end

Sinnoh_Eterna_EventScript_Npc2_Text::
	.string "A GARDENIA tem medo da mansão do\n"
	.string "bosque. Eu também!$"

Sinnoh_Eterna_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_ROSERADE, CRY_MODE_NORMAL
	msgbox Sinnoh_Eterna_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Sinnoh_Eterna_EventScript_Pet1_Text::
	.string "Rose! (Ela oferece um buquê.)$"

