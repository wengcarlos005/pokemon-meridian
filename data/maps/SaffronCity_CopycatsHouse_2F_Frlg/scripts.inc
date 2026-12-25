SaffronCity_CopycatsHouse_2F_Frlg_MapScripts::
	.byte 0

SaffronCity_CopycatsHouse_2F_EventScript_Doduo::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_DODUO, CRY_MODE_NORMAL
	msgbox SaffronCity_CopycatsHouse_2F_Text_Doduo
	waitmoncry
	release
	end

SaffronCity_CopycatsHouse_2F_EventScript_Doll::
	lock
	msgbox SaffronCity_CopycatsHouse_2F_Text_RareMonOnlyDoll
	release
	end

SaffronCity_CopycatsHouse_2F_EventScript_Copycat::
	lock
	faceplayer
	checkitem ITEM_POKE_DOLL
	goto_if_eq VAR_RESULT, TRUE, EventScript_MimicTutor
	checkplayergender
	call_if_eq VAR_RESULT, MALE, SaffronCity_CopycatsHouse_2F_EventScript_MimicPlayerMale
	call_if_eq VAR_RESULT, FEMALE, SaffronCity_CopycatsHouse_2F_EventScript_MimicPlayerFemale
	release
	end

SaffronCity_CopycatsHouse_2F_EventScript_MimicPlayerMale::
	msgbox SaffronCity_CopycatsHouse_2F_Text_MimickingFavoriteHobbyMale
	return

SaffronCity_CopycatsHouse_2F_EventScript_MimicPlayerFemale::
	msgbox SaffronCity_CopycatsHouse_2F_Text_MimickingFavoriteHobbyFemale
	return

SaffronCity_CopycatsHouse_2F_EventScript_Computer::
	msgbox SaffronCity_CopycatsHouse_2F_Text_MySecrets, MSGBOX_SIGN
	end

SaffronCity_CopycatsHouse_2F_EventScript_Game::
	msgbox SaffronCity_CopycatsHouse_2F_Text_MarioWearingABucket, MSGBOX_SIGN
	end

SaffronCity_CopycatsHouse_2F_Text_MimickingFavoriteHobbyMale::
	.string "{PLAYER}: Oi! Você gosta de POKéMON?\p"
	.string "{PLAYER}: Hã, não, fui eu que perguntei.\p"
	.string "{PLAYER}: Hein? Você é estranha!\p"
	.string "IMITADORA: Hum? Parar de imitar? Mas é\n"
	.string "meu passatempo favorito!$"

SaffronCity_CopycatsHouse_2F_Text_MimickingFavoriteHobbyFemale::
	.string "{PLAYER}: Oi! Você gosta de POKéMON?\p"
	.string "{PLAYER}: Hã, não, fui eu que perguntei.\p"
	.string "{PLAYER}: Como é? Que esquisita!\n"
	.string "IMITADORA: Hum? Parar de imitar? Mas é\l"
	.string "meu passatempo favorito!$"

Text_MimicTeach::
	.string "Uau! Um POKé DOLL!\p"
	.string "Para mim? Obrigada!\p"
	.string "Quer saber? Posso ensinar o golpe\n"
	.string "MIMIC.$"

Text_MimicDeclined::
	.string "Não gosta de MIMIC?$"

Text_MimicWhichMon::
	.string "Eu adoro MIMIC! Quem vai aprender?$"

Text_MimicTaughtMale::
	.string "{PLAYER}: Oi! Obrigado por antes!\p"
	.string "{PLAYER}: Como é?\p"
	.string "{PLAYER}: É tão divertido assim imitar\n"
	.string "tudo que eu faço?\p"
	.string "IMITADORA: Pode apostar! É hilário!$"

Text_MimicTaughtFemale::
	.string "{PLAYER}: Oi! Obrigada por antes!\p"
	.string "{PLAYER}: Como é?\p"
	.string "{PLAYER}: É tão divertido assim imitar\n"
	.string "tudo que eu faço?\p"
	.string "IMITADORA: Pode apostar! É hilário!$"

SaffronCity_CopycatsHouse_2F_Text_Doduo::
	.string "DODUO: Giiih!\p"
	.string "ESPELHO, ESPELHO MEU, EXISTE ALGUÉM\n"
	.string "MAIS BONITO DO QUE EU?$"

SaffronCity_CopycatsHouse_2F_Text_RareMonOnlyDoll::
	.string "É um POKéMON raro! Hein? É só um boneco!$"

SaffronCity_CopycatsHouse_2F_Text_MarioWearingABucket::
	.string "Um jogo com o MARIO usando um balde na\n"
	.string "cabeça!$"

SaffronCity_CopycatsHouse_2F_Text_MySecrets::
	.string "…\p"
	.string "Meus Segredos!\p"
	.string "Talento: Imitação! Passatempo:\n"
	.string "Colecionar bonecos! POKéMON favorito:\l"
	.string "CLEFAIRY!$"

