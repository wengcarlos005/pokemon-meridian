Hisui_Jubileu_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Hisui_Jubileu_OnTransition
	.byte 0

Hisui_Jubileu_EventScript_Sign1::
	msgbox Hisui_Jubileu_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Hisui_Jubileu_EventScript_Sign1_Text::
	.string "VILA JUBILEU\p"
	.string "Fundada há dois anos. Fique dentro da\n"
	.string "cerca!$"

Hisui_Jubileu_EventScript_Sign2::
	msgbox Hisui_Jubileu_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Hisui_Jubileu_EventScript_Sign2_Text::
	.string "EQUIPE GALÁXIA\p"
	.string "Pesquisa, Segurança e muito medo.$"

Hisui_Jubileu_OnTransition::
	setflag FLAG_HISUI_STARTED
	setrespawn HEAL_LOCATION_HISUI_JUBILEU
	end

Hisui_Jubileu_EventScript_Npc1::
	msgbox Hisui_Jubileu_EventScript_Npc1_Text, MSGBOX_NPC
	end

Hisui_Jubileu_EventScript_Npc1_Text::
	.string "Aqui vai nascer uma cidade grande, você\n"
	.string "vai ver. Eu já escolhi o meu terreno.$"

Hisui_Jubileu_EventScript_Npc2::
	msgbox Hisui_Jubileu_EventScript_Npc2_Text, MSGBOX_NPC
	end

Hisui_Jubileu_EventScript_Npc2_Text::
	.string "Um BIDOOF comeu a cerca. A CERCA!$"

Hisui_Jubileu_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_BIDOOF, CRY_MODE_NORMAL
	msgbox Hisui_Jubileu_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Hisui_Jubileu_EventScript_Pet1_Text::
	.string "Bi. (Mastiga o portão.)$"

