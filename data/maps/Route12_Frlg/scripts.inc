Route12_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, Route12_OnResume
	.byte 0

Route12_OnResume::
	call_if_set FLAG_SYS_CTRL_OBJ_DELETE, Route12_EventScript_TryRemoveSnorlax
	end

Route12_EventScript_TryRemoveSnorlax::
	removeobject VAR_LAST_TALKED
	return

Route12_EventScript_Snorlax::
	lock
	faceplayer
	goto_if_unset FLAG_GOT_POKE_FLUTE, Route12_EventScript_SnorlaxNoPokeFlute
	msgbox Text_WantToUsePokeFlute, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Route12_EventScript_DontUsePokeFlute
	call EventScript_AwakenSnorlax
	setwildbattle SPECIES_SNORLAX, 30
	waitse
	playmoncry SPECIES_SNORLAX, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	setflag FLAG_HIDE_ROUTE_12_SNORLAX
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	setflag FLAG_WOKE_UP_ROUTE_12_SNORLAX
	dowildbattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, Route12_EventScript_FoughtSnorlax
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, Route12_EventScript_FoughtSnorlax
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, Route12_EventScript_FoughtSnorlax
	release
	end

Route12_EventScript_DontUsePokeFlute::
	release
	end

Route12_EventScript_FoughtSnorlax::
	msgbox Text_SnorlaxReturnedToMountains
	release
	end

Route12_EventScript_SnorlaxNoPokeFlute::
	msgbox Route12_Text_MonSprawledOutInSlumber
	release
	end

Route12_EventScript_RouteSign::
	msgbox Route12_Text_RouteSign, MSGBOX_SIGN
	end

Route12_EventScript_FishingSign::
	msgbox Route12_Text_SportfishingArea, MSGBOX_SIGN
	end

Route12_Text_MonSprawledOutInSlumber::
	.string "Um POKéMON está esparramado, num sono\n"
	.string "profundo e gostoso.$"

Text_SnorlaxWokeUp::
	.string "SNORLAX acordou!\p"
	.string "Ele atacou, furioso e mal-humorado!$"

Text_SnorlaxReturnedToMountains::
	.string "SNORLAX se acalmou. Deu um enorme\n"
	.string "bocejo… E voltou para as montanhas.$"

Text_WantToUsePokeFlute::
	.string "Quer usar a POKé FLUTE?$"

Text_PlayedPokeFlute::
	.string "{PLAYER} tocou a POKé FLUTE.$"

Route12_Text_NedIntro::
	.string "Isso! Um peixe mordeu!$"

Route12_Text_NedDefeat::
	.string "Tch! Só um peixinho…$"

Route12_Text_NedPostBattle::
	.string "Espere aí! Minha linha enroscou!$"

Route12_Text_ChipIntro::
	.string "Paciência. Pescar é saber esperar.$"

Route12_Text_ChipDefeat::
	.string "Esse escapou!$"

Route12_Text_ChipPostBattle::
	.string "Com uma VARA melhor, eu pegaria POKéMON\n"
	.string "melhores…$"

Route12_Text_JustinIntro::
	.string "Estou atrás de uma MOON STONE. Você\n"
	.string "achou alguma?$"

Route12_Text_JustinDefeat::
	.string "Aiii!$"

Route12_Text_JustinPostBattle::
	.string "Com uma MOON STONE, meu POKéMON teria\n"
	.string "evoluído.\p"
	.string "Aí aposto que eu teria vencido.$"

Route12_Text_LucaIntro::
	.string "Eletricidade é a minha especialidade.\p"
	.string "Mas não sei nada sobre os POKéMON do\n"
	.string "mar.$"

Route12_Text_LucaDefeat::
	.string "Me desligaram!$"

Route12_Text_LucaPostBattle::
	.string "A água conduz eletricidade. Dê choque\n"
	.string "nos POKéMON do mar!$"

Route12_Text_HankIntro::
	.string "O LOUCO POR PESCA contra a CRIANÇA\n"
	.string "POKéMON!$"

Route12_Text_HankDefeat::
	.string "Passei do ponto!$"

Route12_Text_HankPostBattle::
	.string "A gente fica bom naquilo de que gosta.\p"
	.string "Você me vence em POKéMON, mas não na\n"
	.string "pescaria.$"

Route12_Text_ElliotIntro::
	.string "Eu adoro pescar, não me entenda mal.\p"
	.string "Mas seria bom ter mais trabalho também.$"

Route12_Text_ElliotDefeat::
	.string "Não é fácil…$"

Route12_Text_ElliotPostBattle::
	.string "Tudo bem. Perder já não me incomoda.$"

Route12_Text_AndrewIntro::
	.string "O que será que vem?\p"
	.string "Nunca se sabe o que vai morder!$"

Route12_Text_AndrewDefeat::
	.string "Escapou!$"

Route12_Text_AndrewPostBattle::
	.string "O quê, MAGIKARP?\p"
	.string "Pego um monte deles. Mas, puxa, como são\n"
	.string "fracotes.$"

Route12_Text_RouteSign::
	.string "ROTA 12 Norte: LAVENDER$"

Route12_Text_SportfishingArea::
	.string "ÁREA DE PESCA ESPORTIVA$"

Route12_Text_JesIntro::
	.string "JES: Se eu ganhar, vou pedir a GIA em\n"
	.string "casamento.$"

Route12_Text_JesDefeat::
	.string "JES: Ah, por que você não deixou a gente\n"
	.string "ganhar?$"

Route12_Text_JesPostBattle::
	.string "JES: Ah, GIA, me perdoe, meu amor!$"

Route12_Text_JesNotEnoughMons::
	.string "JES: GIA e eu vamos ficar juntos para\n"
	.string "sempre.\p"
	.string "Só batalhamos se você tiver dois\n"
	.string "POKéMON.$"

Route12_Text_GiaIntro::
	.string "GIA: Ei, JES…\p"
	.string "Se a gente ganhar, eu caso com você!$"

Route12_Text_GiaDefeat::
	.string "GIA: Ah, mas por quê?$"

Route12_Text_GiaPostBattle::
	.string "GIA: JES, seu bobo! Você estragou tudo!$"

Route12_Text_GiaNotEnoughMons::
	.string "GIA: Não aguento batalhar sem o meu\n"
	.string "JES!\p"
	.string "Você não tem mais um POKéMON?$"
