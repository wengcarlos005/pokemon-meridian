PewterCity_House1_Frlg_MapScripts::
	.byte 0

PewterCity_House1_EventScript_BaldingMan::
	msgbox PewterCity_House1_Text_TradeMonsAreFinicky, MSGBOX_NPC
	end

PewterCity_House1_EventScript_LittleBoy::
	lock
	msgbox PewterCity_House1_Text_NidoranSit
	call PewterCity_House1_EventScript_DoNidoranCry
	release
	end

PewterCity_House1_EventScript_Nidoran::
	lock
	faceplayer
	call PewterCity_House1_EventScript_DoNidoranCry
	applymovement LOCALID_PEWTER_HOUSE_NIDORAN, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

PewterCity_House1_EventScript_DoNidoranCry::
	textcolor NPC_TEXT_COLOR_NEUTRAL
	waitse
	playmoncry SPECIES_NIDORAN_M, CRY_MODE_NORMAL
	msgbox PewterCity_House1_Text_Nidoran
	waitmoncry
	call EventScript_RestorePrevTextColor
	return

PewterCity_House1_Text_Nidoran::
	.string "NIDORAN♂: Bau-bau!$"

PewterCity_House1_Text_NidoranSit::
	.string "NIDORAN, senta!$"

PewterCity_House1_Text_TradeMonsAreFinicky::
	.string "O nosso POKéMON é forasteiro, por isso\n"
	.string "é teimoso.\p"
	.string "Forasteiro é o POKéMON que você recebe\n"
	.string "em uma troca.\p"
	.string "Ele cresce rápido, mas pode ignorar um\n"
	.string "TREINADOR sem experiência.\p"
	.string "Se ao menos a gente tivesse INSÍGNIAS…$"

