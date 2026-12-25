Orange_Pomelo_MapScripts::
	.byte 0

Orange_Pomelo_EventScript_Sign1::
	msgbox Orange_Pomelo_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Orange_Pomelo_EventScript_Sign1_Text::
	.string "ILHA POMELO\p"
	.string "ESTÁDIO DOS VENTOS\p"
	.string "Só entra quem tem as quatro INSÍGNIAS.$"

Orange_Pomelo_EventScript_Npc1::
	msgbox Orange_Pomelo_EventScript_Npc1_Text, MSGBOX_NPC
	end

Orange_Pomelo_EventScript_Npc1_Text::
	.string "Já vi trinta desafiantes entrarem. Os\n"
	.string "trinta saíram calados.$"

Orange_Pomelo_EventScript_Npc2::
	msgbox Orange_Pomelo_EventScript_Npc2_Text, MSGBOX_NPC
	end

Orange_Pomelo_EventScript_Npc2_Text::
	.string "O DRAGONITE do DRAKE me deu tchau! Ele\n"
	.string "é tão grandão!$"

Orange_Pomelo_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_CHARIZARD, CRY_MODE_NORMAL
	msgbox Orange_Pomelo_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Orange_Pomelo_EventScript_Pet1_Text::
	.string "Graaar!$"

