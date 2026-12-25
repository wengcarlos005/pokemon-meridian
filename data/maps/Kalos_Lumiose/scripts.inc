Kalos_Lumiose_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Kalos_Lumiose_OnTransition
	.byte 0

Kalos_Lumiose_OnTransition::
	call Kalos_Lumiose_ShowLysandreCafe
	call Kalos_Lumiose_ShowAZ
	end

Kalos_Lumiose_EventScript_Locked::
	msgbox Regions_Text_Locked, MSGBOX_SIGN
	end

Kalos_Lumiose_EventScript_Sign1::
	msgbox Kalos_Lumiose_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Kalos_Lumiose_EventScript_Sign1_Text::
	.string "LUMIOSE\p"
	.string "Um só coração, uma só torre.$"

Kalos_Lumiose_EventScript_Sign2::
	msgbox Kalos_Lumiose_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Kalos_Lumiose_EventScript_Sign2_Text::
	.string "TORRE PRISMA E GINÁSIO\p"
	.string "LÍDER: CLEMONT\p"
	.string "O inventor que ilumina KALOS!$"

Kalos_Lumiose_EventScript_GateN::
	lock
	faceplayer
	callnative Saga_CountBadgesHere
	goto_if_ge VAR_RESULT, 4, Kalos_Lumiose_EventScript_GateN_Open
	msgbox Kalos_Lumiose_EventScript_GateN_Text, MSGBOX_DEFAULT
	release
	end

Kalos_Lumiose_EventScript_GateN_Open::
	setflag FLAG_KALOS_GATE_ROTA14
	goto Regions_EventScript_GateOpens

Kalos_Lumiose_EventScript_GateN_Text::
	.string "POKéMON bravos lá na frente!\p"
	.string "Só deixo passar quem tem 4 INSÍGNIAs\n"
	.string "desta região.$"

Kalos_Lumiose_EventScript_GateE::
	msgbox Kalos_Lumiose_EventScript_GateE_Text, MSGBOX_NPC
	end

Kalos_Lumiose_EventScript_GateE_Text::
	.string "FLARE: Rua fechada para gente sem\n"
	.string "estilo. O seu casaco não passou.$"

Kalos_Lumiose_EventScript_Npc1::
	msgbox Kalos_Lumiose_EventScript_Npc1_Text, MSGBOX_NPC
	end

Kalos_Lumiose_EventScript_Npc1_Text::
	.string "Já me perdi três vezes hoje. E eu MORO\n"
	.string "aqui.$"

Kalos_Lumiose_EventScript_Npc2::
	msgbox Kalos_Lumiose_EventScript_Npc2_Text, MSGBOX_NPC
	end

Kalos_Lumiose_EventScript_Npc2_Text::
	.string "Aquele laboratório todo vermelho\n"
	.string "pertence a LYSANDRE, um homem muito\l"
	.string "elegante. Elegante demais.$"

Kalos_Lumiose_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_FURFROU, CRY_MODE_NORMAL
	msgbox Kalos_Lumiose_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Kalos_Lumiose_EventScript_Pet1_Text::
	.string "Fur! (Corte novo. Repare.)$"

Kalos_Lumiose_ShowLysandreCafe::
	goto_if_set FLAG_KALOS_TALE_LYSANDRECAFE, Kalos_Lumiose_HideLysandreCafe
	callnative Saga_CountBadgesHere
	goto_if_lt VAR_RESULT, 1, Kalos_Lumiose_HideLysandreCafe
	clearflag FLAG_TEMP_14
	return

Kalos_Lumiose_HideLysandreCafe::
	setflag FLAG_TEMP_14
	return

Kalos_Lumiose_EventScript_TaleLysandreCafe::
	lock
	faceplayer
	msgbox Kalos_Lumiose_EventScript_TaleLysandreCafe_Text, MSGBOX_DEFAULT
	msgbox Kalos_Lumiose_EventScript_TaleLysandreCafe_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_KALOS_TALE_LYSANDRECAFE
	fadescreen FADE_FROM_BLACK
	release
	end

Kalos_Lumiose_EventScript_TaleLysandreCafe_Text::
	.string "LYSANDRE: Então você é quem o\n"
	.string "professor escolheu. Eu sou LYSANDRE.\l"
	.string "Eu uso o que ganho para melhorar o\l"
	.string "mundo.\p"
	.string "Mas as pessoas só tomam, tomam... Um\n"
	.string "mundo bonito não cabe em mãos tão\l"
	.string "cheias.\p"
	.string "O que você faria, se a beleza fosse\n"
	.string "acabar?$"

Kalos_Lumiose_EventScript_TaleLysandreCafe_After::
	.string "LYSANDRE: Pense com calma. O café é por\n"
	.string "minha conta.$"

Kalos_Lumiose_ShowAZ::
	goto_if_set FLAG_KALOS_TALE_AZ, Kalos_Lumiose_HideAZ
	goto_if_unset FLAG_SYS_GAME_CLEAR, Kalos_Lumiose_HideAZ
	clearflag FLAG_TEMP_15
	return

Kalos_Lumiose_HideAZ::
	setflag FLAG_TEMP_15
	return

Kalos_Lumiose_EventScript_TaleAZ::
	lock
	faceplayer
	msgbox Kalos_Lumiose_EventScript_TaleAZ_Text, MSGBOX_DEFAULT
	goto_if_defeated TRAINER_KALOS_TALE_AZ, Kalos_Lumiose_EventScript_TaleAZ_F1
	trainerbattle_no_intro TRAINER_KALOS_TALE_AZ, Kalos_Lumiose_EventScript_TaleAZ_F1_Lose
Kalos_Lumiose_EventScript_TaleAZ_F1::
	givemon SPECIES_FLOETTE_ETERNAL, 579, ITEM_FLOETTITE
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Regions_EventScript_NoRoom
	playfanfare MUS_OBTAIN_ITEM
	message Kalos_Lumiose_EventScript_TaleAZ_Got0
	waitmessage
	waitfanfare
	msgbox Kalos_Lumiose_EventScript_TaleAZ_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_KALOS_TALE_AZ
	fadescreen FADE_FROM_BLACK
	release
	end

Kalos_Lumiose_EventScript_TaleAZ_Text::
	.string "Um homem muito, muito alto segura uma\n"
	.string "chave no peito.\p"
	.string "AZ: Há três mil anos eu trouxe a minha\n"
	.string "FLOETTE de volta com a ARMA. Ela viu\l"
	.string "quantos pagaram por isso... e foi\l"
	.string "embora.\p"
	.string "Hoje houve um desfile para você. E eu\n"
	.string "quero saber o que é ser um TREINADOR.\l"
	.string "Lute comigo.$"

Kalos_Lumiose_EventScript_TaleAZ_F1_Lose::
	.string "AZ: Que leveza. Eu tinha esquecido.$"

Kalos_Lumiose_EventScript_TaleAZ_After::
	.string "AZ: Agora eu sinto. Obrigado...\p"
	.string "Uma flor desce do céu, devagar.\p"
	.string "AZ: ...É você. Depois de três mil anos.\p"
	.string "AZ: Esta é filha da mesma flor eterna.\n"
	.string "Ela quer ver o mundo com você.$"

Kalos_Lumiose_EventScript_TaleAZ_Got0::
	.string "{PLAYER} recebeu FLOETTE!$"

