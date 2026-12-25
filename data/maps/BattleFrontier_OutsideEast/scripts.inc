BattleFrontier_OutsideEast_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, BattleFrontier_OutsideEast_OnResume
	map_script MAP_SCRIPT_ON_TRANSITION, BattleFrontier_OutsideEast_OnTransition
	.byte 0

BattleFrontier_OutsideEast_OnResume:
	call_if_set FLAG_SYS_CTRL_OBJ_DELETE, BattleFrontier_OutsideEast_EventScript_TryRemoveSudowoodo
	end

BattleFrontier_OutsideEast_EventScript_TryRemoveSudowoodo::
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Common_EventScript_NopReturn
	removeobject VAR_LAST_TALKED
	return

BattleFrontier_OutsideEast_OnTransition:
	setvar VAR_BRAVO_TRAINER_BATTLE_TOWER_ON, 0
	setflag FLAG_HIDE_BATTLE_TOWER_REPORTER
	call_if_unset FLAG_DEFEATED_SUDOWOODO, BattleFrontier_OutsideEast_EventScript_ShowSudowoodo
	end

BattleFrontier_OutsideEast_EventScript_ShowSudowoodo::
	clearflag FLAG_HIDE_BATTLE_FRONTIER_SUDOWOODO
	return

BattleFrontier_OutsideEast_EventScript_BattleTowerSign::
	msgbox BattleFrontier_OutsideEast_Text_BattleTowerSign, MSGBOX_SIGN
	end

BattleFrontier_OutsideEast_EventScript_BattlePalaceSign::
	msgbox BattleFrontier_OutsideEast_Text_BattlePalaceSign, MSGBOX_SIGN
	end

BattleFrontier_OutsideEast_EventScript_BattleArenaSign::
	msgbox BattleFrontier_OutsideEast_Text_BattleArenaSign, MSGBOX_SIGN
	end

BattleFrontier_OutsideEast_EventScript_BattlePyramidSign::
	msgbox BattleFrontier_OutsideEast_Text_BattlePyramidSign, MSGBOX_SIGN
	end

BattleFrontier_OutsideEast_EventScript_NinjaBoy::
	msgbox BattleFrontier_OutsideEast_Text_BattleTowerFeelsSpecial, MSGBOX_NPC
	end

BattleFrontier_OutsideEast_EventScript_Man1::
	msgbox BattleFrontier_OutsideEast_Text_ConquerLeagueAndFrontier, MSGBOX_NPC
	end

BattleFrontier_OutsideEast_EventScript_Hiker::
	msgbox BattleFrontier_OutsideEast_Text_PyramidTooHarsh, MSGBOX_NPC
	end

BattleFrontier_OutsideEast_EventScript_HexManiac::
	msgbox BattleFrontier_OutsideEast_Text_ThriveInDarkness, MSGBOX_NPC
	end

BattleFrontier_OutsideEast_EventScript_BlackBelt1::
	msgbox BattleFrontier_OutsideEast_Text_PutTogetherUltimateTeam, MSGBOX_NPC
	end

BattleFrontier_OutsideEast_EventScript_Cook::
	lock
	msgbox BattleFrontier_OutsideEast_Text_BelieveInYouBuddy, MSGBOX_DEFAULT
	release
	end

BattleFrontier_OutsideEast_EventScript_Zigzagoon::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_ZIGZAGOON, CRY_MODE_NORMAL
	msgbox BattleFrontier_OutsideEast_Text_ZigzagoonLooksVacant, MSGBOX_DEFAULT
	waitmoncry
	release
	end

BattleFrontier_OutsideEast_EventScript_RichBoy::
	msgbox BattleFrontier_OutsideEast_Text_PeopleCallMeBusybody, MSGBOX_NPC
	end

BattleFrontier_OutsideEast_EventScript_ExpertF::
	msgbox BattleFrontier_OutsideEast_Text_OnceBeatGymLeader, MSGBOX_NPC
	end

BattleFrontier_OutsideEast_EventScript_TriathleteF::
	msgbox BattleFrontier_OutsideEast_Text_FastOnBikeAndBattles, MSGBOX_NPC
	end

BattleFrontier_OutsideEast_EventScript_Twin::
	msgbox BattleFrontier_OutsideEast_Text_BetterThanDaddyAtPokemon, MSGBOX_NPC
	end

BattleFrontier_OutsideEast_EventScript_Man2::
	lock
	msgbox BattleFrontier_OutsideEast_Text_GoRackUpSomeWinsForDaddy, MSGBOX_DEFAULT
	release
	end

BattleFrontier_OutsideEast_EventScript_TriathleteM::
	msgbox BattleFrontier_OutsideEast_Text_DidScottBringYouHere, MSGBOX_NPC
	end

BattleFrontier_OutsideEast_EventScript_Sudowoodo::
	lock
	faceplayer
	waitse
	playse SE_SUDOWOODO_SHAKE
	applymovement LOCALID_FRONTIER_SUDOWOODO, BattleFrontier_OutsideEast_Movement_SudowoodoShake
	waitmovement 0
	release
	end

BattleFrontier_OutsideEast_EventScript_WaterSudowoodo::
	lock
	faceplayer
	special DoWateringBerryTreeAnim
	waitse
	playse SE_SUDOWOODO_SHAKE
	applymovement LOCALID_FRONTIER_SUDOWOODO, BattleFrontier_OutsideEast_Movement_SudowoodoShake
	waitmovement 0
	msgbox gText_Sudowoodo_Attacked, MSGBOX_DEFAULT
	closemessage
	waitse
	playmoncry SPECIES_SUDOWOODO, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	setvar VAR_LAST_TALKED, LOCALID_FRONTIER_SUDOWOODO
	setwildbattle SPECIES_SUDOWOODO, 40
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	dowildbattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, BattleFrontier_OutsideEast_EventScript_DefeatedSudowoodo
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, BattleFrontier_OutsideEast_EventScript_DefeatedSudowoodo
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, BattleFrontier_OutsideEast_EventScript_DefeatedSudowoodo
	setflag FLAG_DEFEATED_SUDOWOODO
	release
	end

BattleFrontier_OutsideEast_EventScript_DefeatedSudowoodo::
	setflag FLAG_DEFEATED_SUDOWOODO
	goto Common_EventScript_RemoveStaticPokemon
	end

BattleFrontier_OutsideEast_Movement_SudowoodoShake:
	face_right
	delay_8
	face_down
	delay_8
	face_left
	delay_8
	face_down
	delay_8
	face_right
	delay_8
	face_down
	delay_8
	face_left
	delay_8
	face_down
	step_end

BattleFrontier_OutsideEast_EventScript_Maniac1::
	msgbox BattleFrontier_OutsideEast_Text_HeardPrettyGirlAtBattleArena, MSGBOX_NPC
	end

BattleFrontier_OutsideEast_EventScript_Girl::
	msgbox BattleFrontier_OutsideEast_Text_SometimesImportantOldManInThere, MSGBOX_NPC
	end

BattleFrontier_OutsideEast_EventScript_PsychicM::
	msgbox BattleFrontier_OutsideEast_Text_LegendOfBattlePyramid, MSGBOX_NPC
	end

BattleFrontier_OutsideEast_EventScript_Man3::
	msgbox BattleFrontier_OutsideEast_Text_GotWipedOut, MSGBOX_NPC
	end

BattleFrontier_OutsideEast_EventScript_Woman1::
	msgbox BattleFrontier_OutsideEast_Text_ToughTrainerInBattleTower, MSGBOX_NPC
	end

BattleFrontier_OutsideEast_EventScript_Woman2::
	msgbox BattleFrontier_OutsideEast_Text_EnoughBattlePointsForDoll, MSGBOX_NPC
	end

BattleFrontier_OutsideEast_EventScript_BlackBelt2::
	msgbox BattleFrontier_OutsideEast_Text_LikeToHaveNameRecordedHere, MSGBOX_NPC
	end

BattleFrontier_OutsideEast_EventScript_Maniac2::
	lock
	msgbox BattleFrontier_OutsideEast_Text_CanDoAnythingWithYou, MSGBOX_DEFAULT
	release
	end

BattleFrontier_OutsideEast_EventScript_Woman3::
	lock
	msgbox BattleFrontier_OutsideEast_Text_PowerOfOurLoveWillOvercome, MSGBOX_DEFAULT
	release
	end

BattleFrontier_OutsideEast_EventScript_RankingHallSign::
	msgbox BattleFrontier_OutsideEast_Text_RankingHallSign, MSGBOX_SIGN
	end

BattleFrontier_OutsideEast_EventScript_ExchangeCornerSign::
	msgbox BattleFrontier_OutsideEast_Text_ExchangeCornerSign, MSGBOX_SIGN
	end

BattleFrontier_OutsideEast_EventScript_Gentleman::
	msgbox BattleFrontier_OutsideEast_Text_FrontierNotExclusivelyForToughTrainers, MSGBOX_NPC
	end

BattleFrontier_OutsideEast_EventScript_OldWoman::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_SUDOWOODO, BattleFrontier_OutsideEast_EventScript_OldWomanSudowoodoGone
	msgbox BattleFrontier_OutsideEast_Text_OddTreeHereSeemsToWiggle, MSGBOX_DEFAULT
	release
	end

BattleFrontier_OutsideEast_EventScript_OldWomanSudowoodoGone::
	msgbox BattleFrontier_OutsideEast_Text_OnceAnOddTreePastHere, MSGBOX_DEFAULT
	release
	end

BattleFrontier_OutsideEast_EventScript_Camper::
	msgbox BattleFrontier_OutsideEast_Text_StickyMonWithLongTail, MSGBOX_NPC
	end

BattleFrontier_OutsideEast_Text_BattleTowerSign:
	.string "Esta é a TORRE DE BATALHA! Mantenha as\n"
	.string "vitórias e seja o TREINADOR mais forte!$"

BattleFrontier_OutsideEast_Text_BattlePalaceSign:
	.string "Este é o PALÁCIO DE BATALHA! Fique de\n"
	.string "olho nas batalhas POKéMON!$"

BattleFrontier_OutsideEast_Text_BattleArenaSign:
	.string "Esta é a ARENA DE BATALHA! Que se\n"
	.string "reúnam as equipes mais fortes!$"

BattleFrontier_OutsideEast_Text_BattlePyramidSign:
	.string "Esta é a PIRÂMIDE DE BATALHA! Avance\n"
	.string "na Expedição de Batalha!$"

BattleFrontier_OutsideEast_Text_RankingHallSign:
	.string "HALL DE CLASSIFICAÇÃO DA FRENTE Mire\n"
	.string "em novos recordes!$"

BattleFrontier_OutsideEast_Text_ExchangeCornerSign:
	.string "CANTO DE TROCA DE PONTOS Troque seus\n"
	.string "Pontos de Batalha!$"

BattleFrontier_OutsideEast_Text_BattleTowerFeelsSpecial:
	.string "Uau! É enorme!\p"
	.string "A TORRE DE BATALHA parece especial. É\n"
	.string "diferente das outras.$"

BattleFrontier_OutsideEast_Text_ConquerLeagueAndFrontier:
	.string "Minha grande ambição é conquistar a\n"
	.string "FRENTE DE BATALHA e a LIGA POKéMON.\p"
	.string "E, se meu sonho se realizar…\p"
	.string "Eu… Eu vou perguntar à MIMI, minha\n"
	.string "vizinha, se ela quer ser minha amiga!$"

BattleFrontier_OutsideEast_Text_PyramidTooHarsh:
	.string "A PIRÂMIDE DE BATALHA é dura demais!\n"
	.string "Não consigo chegar ao topo!\p"
	.string "Já que não tenho mais opções, talvez eu\n"
	.string "possa escalar por fora…$"

BattleFrontier_OutsideEast_Text_ThriveInDarkness:
	.string "Eu floresço na escuridão… Sim… O que é\n"
	.string "digno de mim? Só a PIRÂMIDE DE\l"
	.string "BATALHA…\p"
	.string "O que me diz de vagar na escuridão e no\n"
	.string "mais completo desespero?$"

BattleFrontier_OutsideEast_Text_PutTogetherUltimateTeam:
	.string "Passei uma semana sem dormir, mas\n"
	.string "montei a equipe suprema!\p"
	.string "Não me vejo perdendo, é sério. Vamos\n"
	.string "invadir a ARENA DE BATALHA!$"

BattleFrontier_OutsideEast_Text_DidScottBringYouHere:
	.string "O SCOTT também trouxe você para cá?\n"
	.string "Qual é a daquele cara?\p"
	.string "Parece que ele sabe mesmo achar\n"
	.string "TREINADORES de talento, mas…\p"
	.string "Nunca o vi batalhar em pessoa.$"

BattleFrontier_OutsideEast_Text_BelieveInYouBuddy:
	.string "ZIGG! Acredito em você, amiguinho!\p"
	.string "Se vencer, faço para o meu ZIGG todas\n"
	.string "as guloseimas que ele quiser!$"

BattleFrontier_OutsideEast_Text_ZigzagoonLooksVacant:
	.string "O ZIGZAGOON está com o olhar perdido…$"

BattleFrontier_OutsideEast_Text_PeopleCallMeBusybody:
	.string "Me chamam de intrometida, mas não\n"
	.string "consigo evitar.\p"
	.string "Seu boné está torto! Oh, não, lixo no\n"
	.string "chão! Opa, está quase na hora do\l"
	.string "jantar!\p"
	.string "Não sei se aguento só assistir no\n"
	.string "PALÁCIO DE BATALHA…$"

BattleFrontier_OutsideEast_Text_OnceBeatGymLeader:
	.string "Agora não pareço grande coisa, mas já\n"
	.string "venci um LÍDER DE GINÁSIO.\p"
	.string "Quem sabe eu não tente a glória de novo.$"

BattleFrontier_OutsideEast_Text_FastOnBikeAndBattles:
	.string "Sou rápido na BICICLETA, e isso vale\n"
	.string "também para o meu jeito de batalhar.\p"
	.string "Venço partidas num piscar de olhos!$"

BattleFrontier_OutsideEast_Text_BetterThanDaddyAtPokemon:
	.string "Sou melhor que meu papai com os\n"
	.string "POKéMON.$"

BattleFrontier_OutsideEast_Text_GoRackUpSomeWinsForDaddy:
	.string "Vai lá, meu docinho! Vá conseguir umas\n"
	.string "vitórias para o papai!\p"
	.string "Você é igualzinha à sua mãe, então vai\n"
	.string "dominar!$"

BattleFrontier_OutsideEast_Text_HeardPrettyGirlAtBattleArena:
	.string "Não foi fácil chegar aqui, mas ouvi falar\n"
	.string "de uma moça lindíssima na ARENA DE\l"
	.string "BATALHA.\p"
	.string "Sabe o que encontrei no lugar dela?\p"
	.string "Uma multidão de lutadores suados,\n"
	.string "fedidos e primitivos!$"

BattleFrontier_OutsideEast_Text_SometimesImportantOldManInThere:
	.string "Às vezes vejo um senhor com cara de\n"
	.string "muito importante entrar ali.\p"
	.string "Ele tem uns POKéMON incríveis. Mas\n"
	.string "parece muito bonzinho.$"

BattleFrontier_OutsideEast_Text_LegendOfBattlePyramid:
	.string "Conhece a lenda da PIRÂMIDE DE\n"
	.string "BATALHA?\p"
	.string "Quando vier um TREINADOR confiante em\n"
	.string "busca do cume dourado, surgirá um homem\l"
	.string "entre os homens.\p"
	.string "Não conhece essa lenda? Claro que não!\n"
	.string "Acabei de inventar!\p"
	.string "O que ela quer dizer? Isso, meu amigo,\n"
	.string "não sei dizer!$"

BattleFrontier_OutsideEast_Text_GotWipedOut:
	.string "Puxa! Puxa vida! Eu nunca tinha perdido\n"
	.string "antes!\p"
	.string "Mas fui arrasado sem dó nem piedade!\p"
	.string "E ainda me dizem que não tenho\n"
	.string "talento?! Puxa!$"

BattleFrontier_OutsideEast_Text_ToughTrainerInBattleTower:
	.string "Este rapaz topou com um TREINADOR\n"
	.string "terrivelmente forte no desafio da\l"
	.string "TORRE DE BATALHA.\p"
	.string "Agora, olhe para ele…\p"
	.string "Tome cuidado se um dia resolver ir à\n"
	.string "TORRE DE BATALHA.$"

BattleFrontier_OutsideEast_Text_EnoughBattlePointsForDoll:
	.string "Sim! Finalmente tenho Pontos de\n"
	.string "Batalha suficientes!\p"
	.string "Acho que vou trocar por mais um BONECO\n"
	.string "gigante de pelúcia!$"

BattleFrontier_OutsideEast_Text_LikeToHaveNameRecordedHere:
	.string "Oh, é, certo! Então este é o HALL DE\n"
	.string "CLASSIFICAÇÃO!\p"
	.string "Eu queria entrar para a história como\n"
	.string "supercampeão e ter meu nome gravado\l"
	.string "aqui para sempre.$"

BattleFrontier_OutsideEast_Text_CanDoAnythingWithYou:
	.string "Com você ao meu lado, posso fazer\n"
	.string "qualquer coisa.$"

BattleFrontier_OutsideEast_Text_PowerOfOurLoveWillOvercome:
	.string "Ooh, querido, você é tão maravilhoso!\p"
	.string "Ooh, não aguento mais esperar!\p"
	.string "Vamos a uma SALA DE BATALHA MULTI\n"
	.string "neste instante!\p"
	.string "Se nos juntarmos no SALÃO DE BATALHA, a\n"
	.string "força do nosso amor vencerá todos.\p"
	.string "Ora, diante de nós, querido, tudo vai\n"
	.string "cair como dominó!$"

BattleFrontier_OutsideEast_Text_FrontierNotExclusivelyForToughTrainers:
	.string "A FRENTE DE BATALHA não é só para\n"
	.string "TREINADORES fortes.\p"
	.string "Parece que muita gente com habilidades\n"
	.string "especiais foi convidada.\p"
	.string "Aquele homem, SCOTT…\p"
	.string "Ele pode ter construído este lugar com\n"
	.string "um objetivo maior…$"

BattleFrontier_OutsideEast_Text_OddTreeHereSeemsToWiggle:
	.string "Com licença, juventude. Você enxerga\n"
	.string "bem?\p"
	.string "Há uma árvore estranha adiante, e, para\n"
	.string "os meus olhos cansados, ela parece se\l"
	.string "mexer.$"

BattleFrontier_OutsideEast_Text_OnceAnOddTreePastHere:
	.string "Com licença, juventude. Você tem boa\n"
	.string "memória?\p"
	.string "Tenho a sensação de que havia uma\n"
	.string "árvore estranha adiante.$"

BattleFrontier_OutsideEast_Text_StickyMonWithLongTail:
	.string "Eu… Eu vi!\p"
	.string "Tinha um POKéMON meio grudento, de\n"
	.string "cauda comprida, ali na frente!\p"
	.string "Estava escondido debaixo de uma pedra\n"
	.string "e não parava de me encarar!$"
