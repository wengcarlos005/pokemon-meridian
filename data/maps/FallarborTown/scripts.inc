FallarborTown_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FallarborTown_OnTransition
	.byte 0

FallarborTown_OnTransition:
	setflag FLAG_VISITED_FALLARBOR_TOWN
	setvar VAR_CONTEST_HALL_STATE, 0
	clearflag FLAG_CONTEST_SKETCH_CREATED
	end

FallarborTown_EventScript_ExpertM::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_EVIL_TEAM_MT_CHIMNEY, FallarborTown_EventScript_ExpertMNormal
	msgbox FallarborTown_Text_ShadyCharactersCozmosHome, MSGBOX_DEFAULT
	release
	end

FallarborTown_EventScript_ExpertMNormal::
	msgbox FallarborTown_Text_RegionKnownForMeteors, MSGBOX_DEFAULT
	release
	end

FallarborTown_EventScript_Girl::
	msgbox FallarborTown_Text_MyPreciousAzurill, MSGBOX_NPC
	end

FallarborTown_EventScript_Gentleman::
	msgbox FallarborTown_Text_HaveYouChallengedFlannery, MSGBOX_NPC
	end

FallarborTown_EventScript_Azurill::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_AZURILL, CRY_MODE_NORMAL
	msgbox FallarborTown_Text_Azurill, MSGBOX_DEFAULT
	waitmoncry
	release
	end

FallarborTown_EventScript_BattleTentSign::
	msgbox FallarborTown_Text_BattleTentSign, MSGBOX_SIGN
	end

FallarborTown_EventScript_TownSign::
	msgbox FallarborTown_Text_TownSign, MSGBOX_SIGN
	end

FallarborTown_EventScript_MoveTutorSign::
	msgbox FallarborTown_Text_MoveTutorSign, MSGBOX_SIGN
	end

FallarborTown_Text_ShadyCharactersCozmosHome:
	.string "Tem algo acontecendo, e não gosto\n"
	.string "disso!\p"
	.string "Vi gente suspeita entrando e saindo da\n"
	.string "casa do PROF. COZMO…$"

FallarborTown_Text_RegionKnownForMeteors:
	.string "Esta região é conhecida pelos meteoros\n"
	.string "desde antigamente.\p"
	.string "Dizem que METEOR FALLS foi aberta pela\n"
	.string "queda de um meteorito.$"

FallarborTown_Text_MyPreciousAzurill:
	.string "Olhe! Veja só! É meu precioso AZURILL!\p"
	.string "É lisinho, macio e fofinho!$"

FallarborTown_Text_Azurill:
	.string "AZURILL: Rooreelooo.$"

FallarborTown_Text_HaveYouChallengedFlannery:
	.string "Já desafiou a FLANNERY, LÍDER do\n"
	.string "GINÁSIO de LAVARIDGE?\p"
	.string "O avô dela era famoso. Já foi da ELITE\n"
	.string "DOS QUATRO da LIGA POKéMON.\p"
	.string "Não me surpreenderia se a FLANNERY\n"
	.string "também virasse uma grande TREINADORA.$"

FallarborTown_Text_BattleTentSign:
	.string "TENDA DE BATALHA DE FALLARBOR “Que as\n"
	.string "Maiores Equipes se Reúnam!”$"

FallarborTown_Text_TownSign:
	.string "FALLARBOR TOWN “Uma comunidade\n"
	.string "agrícola com pequenas hortas.”$"

FallarborTown_Text_MoveTutorSign:
	.string "CASA DO TUTOR DE GOLPES “Novos golpes\n"
	.string "para os POKéMON.”$"

