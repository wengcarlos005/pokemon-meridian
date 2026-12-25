Alola_Iki_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Alola_Iki_OnTransition
	.byte 0

Alola_Iki_EventScript_Sign1::
	msgbox Alola_Iki_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Alola_Iki_EventScript_Sign1_Text::
	.string "IKI\p"
	.string "ALOLA! Bem-vindo a MELEMELE.$"

Alola_Iki_OnTransition::
	call Alola_Iki_ShowLillie
	call Alola_Iki_ShowCosmogLago
	setflag FLAG_ALOLA_STARTED
	setrespawn HEAL_LOCATION_ALOLA_IKI
	end

Alola_Iki_EventScript_Npc1::
	msgbox Alola_Iki_EventScript_Npc1_Text, MSGBOX_NPC
	end

Alola_Iki_EventScript_Npc1_Text::
	.string "O TAPU KOKO escolhe os corajosos. Ou os\n"
	.string "distraídos. Ele é meio imprevisível.$"

Alola_Iki_EventScript_Npc2::
	msgbox Alola_Iki_EventScript_Npc2_Text, MSGBOX_NPC
	end

Alola_Iki_EventScript_Npc2_Text::
	.string "O festival é de noite. O meu POKéMON\n"
	.string "dança melhor que eu.$"

Alola_Iki_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_ROCKRUFF, CRY_MODE_NORMAL
	msgbox Alola_Iki_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Alola_Iki_EventScript_Pet1_Text::
	.string "Au! Au! (Esfrega as pedrinhas na sua\n"
	.string "perna.)$"

Alola_Iki_ShowLillie::
	goto_if_set FLAG_ALOLA_TALE_LILLIE, Alola_Iki_HideLillie
	clearflag FLAG_TEMP_14
	return

Alola_Iki_HideLillie::
	setflag FLAG_TEMP_14
	return

Alola_Iki_EventScript_TaleLillie::
	lock
	faceplayer
	msgbox Alola_Iki_EventScript_TaleLillie_Text, MSGBOX_DEFAULT
	playmoncry SPECIES_COSMOG, CRY_MODE_ENCOUNTER
	msgbox Alola_Iki_EventScript_TaleLillie_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_ALOLA_TALE_LILLIE
	fadescreen FADE_FROM_BLACK
	release
	end

Alola_Iki_EventScript_TaleLillie_Text::
	.string "LILLIE: Por favor, não olhe para a minha\n"
	.string "bolsa! Ela não se mexeu!\p"
	.string "...Tá bom. Aqui dentro está o NEBBY. Ele\n"
	.string "sabe abrir buracos no céu, e gente ruim\l"
	.string "quer isso.\p"
	.string "Eu não luto. Mas você luta tão bonito!\n"
	.string "Posso ir com vocês?$"

Alola_Iki_EventScript_TaleLillie_After::
	.string "LILLIE: O professor KUKUI me deu um\n"
	.string "quarto no telhado do laboratório. Eu\l"
	.string "gosto. Dá para ver as estrelas.$"

Alola_Iki_ShowCosmogLago::
	goto_if_set FLAG_ALOLA_TALE_COSMOGLAGO, Alola_Iki_HideCosmogLago
	goto_if_unset FLAG_SYS_GAME_CLEAR, Alola_Iki_HideCosmogLago
	clearflag FLAG_TEMP_15
	return

Alola_Iki_HideCosmogLago::
	setflag FLAG_TEMP_15
	return

Alola_Iki_EventScript_TaleCosmogLago::
	lock
	faceplayer
	msgbox Alola_Iki_EventScript_TaleCosmogLago_Text, MSGBOX_DEFAULT
	givemon SPECIES_COSMOG, 679
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Regions_EventScript_NoRoom
	playfanfare MUS_OBTAIN_ITEM
	message Alola_Iki_EventScript_TaleCosmogLago_Got0
	waitmessage
	waitfanfare
	msgbox Alola_Iki_EventScript_TaleCosmogLago_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_ALOLA_TALE_COSMOGLAGO
	fadescreen FADE_FROM_BLACK
	release
	end

Alola_Iki_EventScript_TaleCosmogLago_Text::
	.string "BURNET: O KUKUI me contou tudo! Eu\n"
	.string "estudo o ULTRAESPAÇO.\p"
	.string "Hoje, no lago, um pedacinho de nebulosa\n"
	.string "caiu do céu e se escondeu no meu\l"
	.string "cabelo.\p"
	.string "É igualzinho ao NEBBY. Você sabe cuidar\n"
	.string "de um, não sabe?$"

Alola_Iki_EventScript_TaleCosmogLago_After::
	.string "BURNET: A LILLIE vai dar pulos quando\n"
	.string "ler a sua carta!$"

Alola_Iki_EventScript_TaleCosmogLago_Got0::
	.string "{PLAYER} recebeu COSMOG!$"

