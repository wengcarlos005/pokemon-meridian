CeladonCity_Condominiums_3F_Frlg_MapScripts::
	.byte 0

CeladonCity_Condominiums_3F_EventScript_Programmer::
	msgbox CeladonCity_Condominiums_3F_Text_ImTheProgrammer, MSGBOX_NPC
	end

CeladonCity_Condominiums_3F_EventScript_GraphicArtist::
	msgbox CeladonCity_Condominiums_3F_Text_ImTheGraphicArtist, MSGBOX_NPC
	end

CeladonCity_Condominiums_3F_EventScript_Writer::
	msgbox CeladonCity_Condominiums_3F_Text_IWroteTheStory, MSGBOX_NPC
	end

CeladonCity_Condominiums_3F_EventScript_Designer::
	lock
	faceplayer
	specialvar VAR_RESULT, HasAllKantoMons
	goto_if_eq VAR_RESULT, TRUE, CeladonCity_Condominiums_3F_EventScript_CompletedPokedex
	msgbox CeladonCity_Condominiums_3F_Text_ImGameDesignerShowMeFinishedPokedex
	release
	end

CeladonCity_Condominiums_3F_EventScript_CompletedPokedex::
	goto CeladonCity_Condominiums_3F_EventScript_ShowDiploma
	end

CeladonCity_Condominiums_3F_EventScript_ShowDiploma::
	message CeladonCity_Condominiums_3F_Text_CompletedPokedexCongratulations
	waitmessage
	delay 60
	special Special_ShowDiploma
	release
	end

CeladonCity_Condominiums_3F_EventScript_DevelopmentRoomSign::
	msgbox CeladonCity_Condominiums_3F_Text_GameFreakDevelopmentRoom, MSGBOX_SIGN
	end

CeladonCity_Condominiums_3F_EventScript_Computer1::
	msgbox CeladonCity_Condominiums_3F_Text_ItsTheGameProgram, MSGBOX_SIGN
	end

CeladonCity_Condominiums_3F_EventScript_Computer2::
	msgbox CeladonCity_Condominiums_3F_Text_SomeonesPlayingGame, MSGBOX_SIGN
	end

CeladonCity_Condominiums_3F_EventScript_Computer3::
	msgbox CeladonCity_Condominiums_3F_Text_ItsScriptBetterNotLookAtEnding, MSGBOX_SIGN
	end

CeladonCity_Condominiums_3F_Text_ImTheProgrammer::
	.string "Eu? Sou o programador!$"

CeladonCity_Condominiums_3F_Text_ImTheGraphicArtist::
	.string "Sou o artista gráfico! Fui eu que\n"
	.string "desenhei você!$"

CeladonCity_Condominiums_3F_Text_IWroteTheStory::
	.string "Eu escrevi a história! A ERIKA não é uma\n"
	.string "graça?\p"
	.string "Também gosto muito da MISTY! Ah, e da\n"
	.string "SABRINA!$"

CeladonCity_Condominiums_3F_Text_ImGameDesignerShowMeFinishedPokedex::
	.string "É mesmo?\p"
	.string "Eu sou o designer do jogo!\p"
	.string "Completar a POKéDEX é difícil, mas não\n"
	.string "desista!\p"
	.string "Quando terminar, venha me contar!$"

CeladonCity_Condominiums_3F_Text_CompletedPokedexCongratulations::
	.string "Uau! Excelente! Você completou a\n"
	.string "POKéDEX! Parabéns! …$"

CeladonCity_Condominiums_3F_Text_ItsTheGameProgram::
	.string "É o programa do jogo! Mexer nele pode\n"
	.string "causar bugs!$"

CeladonCity_Condominiums_3F_Text_SomeonesPlayingGame::
	.string "Alguém está jogando em vez de\n"
	.string "trabalhar!$"

CeladonCity_Condominiums_3F_Text_ItsScriptBetterNotLookAtEnding::
	.string "É o roteiro! Melhor não olhar o final!$"

CeladonCity_Condominiums_3F_Text_GameFreakDevelopmentRoom::
	.string "GAME FREAK Sala de Desenvolvimento$"

