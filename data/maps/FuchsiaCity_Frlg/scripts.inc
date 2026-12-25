FuchsiaCity_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FuchsiaCity_OnTransition
	.byte 0

FuchsiaCity_OnTransition::
	setworldmapflag FLAG_WORLD_MAP_FUCHSIA_CITY
	call_if_set FLAG_GOT_DOME_FOSSIL, FuchsiaCity_EventScript_SetOmanyteGfx
	call_if_unset FLAG_GOT_DOME_FOSSIL, FuchsiaCity_EventScript_SetKabutoGfx
	end

FuchsiaCity_EventScript_SetOmanyteGfx::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_OMANYTE
	return

FuchsiaCity_EventScript_SetKabutoGfx::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_KABUTO
	return

FuchsiaCity_EventScript_LittleBoy::
	msgbox FuchsiaCity_Text_DidYouTrySafariGame, MSGBOX_NPC
	end

FuchsiaCity_EventScript_OldMan::
	msgbox FuchsiaCity_Text_SafariZoneZooInFront, MSGBOX_NPC
	end

FuchsiaCity_EventScript_Erik::
	msgbox FuchsiaCity_Text_WheresSara, MSGBOX_NPC
	end

FuchsiaCity_EventScript_Youngster::
	msgbox FuchsiaCity_Text_ItemBallInThere, MSGBOX_NPC
	end

FuchsiaCity_EventScript_Lass::
	lock
	faceplayer
	famechecker FAMECHECKER_KOGA, 3
	msgbox FuchsiaCity_Text_MyFatherIsGymLeader
	release
	end

FuchsiaCity_EventScript_CitySign::
	msgbox FuchsiaCity_Text_CitySign, MSGBOX_SIGN
	end

FuchsiaCity_EventScript_SafariZoneSign::
	msgbox FuchsiaCity_Text_SafariZoneSign, MSGBOX_SIGN
	end

FuchsiaCity_EventScript_SafariGameSign::
	msgbox FuchsiaCity_Text_SafariGameSign, MSGBOX_SIGN
	end

FuchsiaCity_EventScript_WardensHomeSign::
	msgbox FuchsiaCity_Text_WardensHomeSign, MSGBOX_SIGN
	end

@ Unused
FuchsiaCity_EventScript_SafariZoneOfficeSign::
	msgbox FuchsiaCity_Text_SafariZoneOfficeSign, MSGBOX_SIGN
	end

FuchsiaCity_EventScript_GymSign::
	lockall
	famechecker FAMECHECKER_KOGA, 0
	msgbox FuchsiaCity_Text_GymSign
	releaseall
	end

FuchsiaCity_EventScript_ChanseySign::
	lockall
	setvar VAR_0x8004, SPECIES_CHANSEY
	special SetSeenMon
	showmonpic SPECIES_CHANSEY, 10, 3
	msgbox FuchsiaCity_Text_ChanseySign
	hidemonpic
	releaseall
	end

FuchsiaCity_EventScript_VoltorbSign::
	lockall
	setvar VAR_0x8004, SPECIES_VOLTORB
	special SetSeenMon
	showmonpic SPECIES_VOLTORB, 10, 3
	msgbox FuchsiaCity_Text_VoltorbSign
	hidemonpic
	releaseall
	end

FuchsiaCity_EventScript_KangaskhanSign::
	lockall
	setvar VAR_0x8004, SPECIES_KANGASKHAN
	special SetSeenMon
	showmonpic SPECIES_KANGASKHAN, 10, 3
	msgbox FuchsiaCity_Text_KangaskhanSign
	hidemonpic
	releaseall
	end

FuchsiaCity_EventScript_SlowpokeSign::
	lockall
	setvar VAR_0x8004, SPECIES_SLOWPOKE
	special SetSeenMon
	showmonpic SPECIES_SLOWPOKE, 10, 3
	msgbox FuchsiaCity_Text_SlowpokeSign
	hidemonpic
	releaseall
	end

FuchsiaCity_EventScript_LaprasSign::
	lockall
	setvar VAR_0x8004, SPECIES_LAPRAS
	special SetSeenMon
	showmonpic SPECIES_LAPRAS, 10, 3
	msgbox FuchsiaCity_Text_LaprasSign
	hidemonpic
	releaseall
	end

FuchsiaCity_EventScript_FossilMonSign::
	lockall
	goto_if_set FLAG_GOT_DOME_FOSSIL, FuchsiaCity_EventScript_OmanyteSign
	setvar VAR_0x8004, SPECIES_KABUTO
	special SetSeenMon
	showmonpic SPECIES_KABUTO, 10, 3
	msgbox FuchsiaCity_Text_KabutoSign
	hidemonpic
	releaseall
	end

FuchsiaCity_EventScript_OmanyteSign::
	setvar VAR_0x8004, SPECIES_OMANYTE
	special SetSeenMon
	showmonpic SPECIES_OMANYTE, 10, 3
	msgbox FuchsiaCity_Text_OmanyteSign
	hidemonpic
	releaseall
	end

FuchsiaCity_Text_DidYouTrySafariGame::
	.string "Já experimentou o JOGO SAFARI?\p"
	.string "Alguns POKéMON raros só podem ser\n"
	.string "capturados lá.$"

FuchsiaCity_Text_SafariZoneZooInFront::
	.string "A SAFARI ZONE tem um zoológico na\n"
	.string "entrada.\p"
	.string "Nos fundos fica o JOGO SAFARI, para\n"
	.string "capturar POKéMON.$"

FuchsiaCity_Text_WheresSara::
	.string "ERIK: Cadê a SARA? Marquei com ela aqui.$"

FuchsiaCity_Text_ItemBallInThere::
	.string "Aquela POKé BOLA ali… Você queria\n"
	.string "pegar?\p"
	.string "Eu também! …Hein? É um POKéMON?$"

FuchsiaCity_Text_CitySign::
	.string "FUCHSIA CITY Contemple! É a Paixão\n"
	.string "Rosa!$"

FuchsiaCity_Text_SafariZoneSign::
	.string "PARAÍSO POKéMON SAFARI ZONE$"

FuchsiaCity_Text_SafariGameSign::
	.string "JOGO SAFARI CAPTURE SEU POKéMON!$"

FuchsiaCity_Text_WardensHomeSign::
	.string "CASA DO GUARDA DA SAFARI ZONE$"

FuchsiaCity_Text_SafariZoneOfficeSign::
	.string "PARAÍSO POKéMON! Boas-vindas à SAFARI\n"
	.string "ZONE! ESCRITÓRIO DA SAFARI ZONE$"

FuchsiaCity_Text_GymSign::
	.string "GINÁSIO POKéMON DE FUCHSIA CITY\n"
	.string "LÍDER: KOGA O Mestre Ninja Venenoso$"

FuchsiaCity_Text_ChanseySign::
	.string "Nome: CHANSEY Capturar uma é questão\n"
	.string "de sorte.$"

FuchsiaCity_Text_VoltorbSign::
	.string "Nome: VOLTORB A cara de uma POKé BOLA.$"

FuchsiaCity_Text_KangaskhanSign::
	.string "Nome: KANGASKHAN\p"
	.string "Um POKéMON maternal que cria o filhote\n"
	.string "na bolsa da barriga.$"

FuchsiaCity_Text_SlowpokeSign::
	.string "Nome: SLOWPOKE Amigável e bem lerdinho.$"

FuchsiaCity_Text_LaprasSign::
	.string "Nome: LAPRAS O rei dos mares.$"

FuchsiaCity_Text_OmanyteSign::
	.string "Nome: OMANYTE Um POKéMON raríssimo,\n"
	.string "regenerado de um fóssil.$"

FuchsiaCity_Text_KabutoSign::
	.string "Nome: KABUTO Um POKéMON raríssimo,\n"
	.string "regenerado de um fóssil.$"

@ Unused. May have been meant to be the placeholder text for the zoo mons, similar to RB's "!" text
FuchsiaCity_Text_Ellipsis::
	.string "……$"

Text_SubstituteTeach::
	.string "Ai, eu queria ser um bebê KANGASKHAN.\p"
	.string "Adoraria substituir o bebê…\p"
	.string "E me aconchegar na bolsa da mamãe\n"
	.string "KANGASKHAN.\p"
	.string "Mas só POKéMON podem usar SUBSTITUTE…\p"
	.string "Quer que eu ensine SUBSTITUTE a um dos\n"
	.string "seus POKéMON?$"

Text_SubstituteDeclined::
	.string "Ah, não? SUBSTITUTE parece tão\n"
	.string "divertido…$"

Text_SubstituteWhichMon::
	.string "Qual POKéMON quer aprender\n"
	.string "SUBSTITUTE?$"

Text_SubstituteTaught::
	.string "Puxa, o que eu não daria para entrar na\n"
	.string "bolsa de um KANGASKHAN…$"

FuchsiaCity_Text_MyFatherIsGymLeader::
	.string "Meu pai é o LÍDER do GINÁSIO desta\n"
	.string "cidade.\p"
	.string "Estou treinando para usar POKéMON de\n"
	.string "VENENO tão bem quanto ele.$"

