LilycoveCity_House3_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, LilycoveCity_House3_OnTransition
	.byte 0

LilycoveCity_House3_OnTransition:
	random 4
	copyvar VAR_TEMP_1, VAR_RESULT
	end

LilycoveCity_House3_EventScript_PokefanF::
	lock
	faceplayer
	msgbox LilycoveCity_House3_Text_LearnFromMasterOfPokeblocks, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, LilycoveCity_House3_EventScript_DeclinePokeblockLearn
	msgbox LilycoveCity_House3_Text_ExplainPokeblocks, MSGBOX_DEFAULT
	closemessage
	applymovement VAR_LAST_TALKED, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

LilycoveCity_House3_EventScript_DeclinePokeblockLearn::
	msgbox LilycoveCity_House3_Text_OhAreYouSure, MSGBOX_DEFAULT
	closemessage
	applymovement VAR_LAST_TALKED, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

LilycoveCity_House3_EventScript_Man::
	lock
	faceplayer
	msgbox LilycoveCity_House3_Text_HappyToHaveQuadruplets, MSGBOX_DEFAULT
	closemessage
	applymovement VAR_LAST_TALKED, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

LilycoveCity_House3_EventScript_GameBoyKid1::
	lock
	faceplayer
	switch VAR_TEMP_1
	case 0, LilycoveCity_House3_EventScript_WereDoingMultiBattle
	case 1, LilycoveCity_House3_EventScript_WereMixingRecords
	case 2, LilycoveCity_House3_EventScript_WereBlendingBerries
	case 3, LilycoveCity_House3_EventScript_WereDoingContest
	end

LilycoveCity_House3_EventScript_GameBoyKid2::
	lock
	faceplayer
	switch VAR_TEMP_1
	case 0, LilycoveCity_House3_EventScript_WereDoingMultiBattle
	case 1, LilycoveCity_House3_EventScript_WereMixingRecords
	case 2, LilycoveCity_House3_EventScript_WereBlendingBerries
	case 3, LilycoveCity_House3_EventScript_WereDoingContest
	end

LilycoveCity_House3_EventScript_GameBoyKid3::
	lock
	faceplayer
	switch VAR_TEMP_1
	case 0, LilycoveCity_House3_EventScript_WereDoingMultiBattle
	case 1, LilycoveCity_House3_EventScript_WereMixingRecords
	case 2, LilycoveCity_House3_EventScript_WereBlendingBerries
	case 3, LilycoveCity_House3_EventScript_WereDoingContest
	end

LilycoveCity_House3_EventScript_GameBoyKid4::
	lock
	faceplayer
	switch VAR_TEMP_1
	case 0, LilycoveCity_House3_EventScript_WereDoingMultiBattle
	case 1, LilycoveCity_House3_EventScript_WereMixingRecords
	case 2, LilycoveCity_House3_EventScript_WereBlendingBerries
	case 3, LilycoveCity_House3_EventScript_WereDoingContest
	end

LilycoveCity_House3_EventScript_WereDoingMultiBattle::
	msgbox LilycoveCity_House3_Text_GoingToWinMultiBattles, MSGBOX_DEFAULT
	release
	end

LilycoveCity_House3_EventScript_WereMixingRecords::
	msgbox LilycoveCity_House3_Text_LikeMixingAtRecordCorner, MSGBOX_DEFAULT
	release
	end

LilycoveCity_House3_EventScript_WereBlendingBerries::
	msgbox LilycoveCity_House3_Text_MakePokeblocksWithBerryBlender, MSGBOX_DEFAULT
	release
	end

LilycoveCity_House3_EventScript_WereDoingContest::
	msgbox LilycoveCity_House3_Text_GoingToEnterContest, MSGBOX_DEFAULT
	release
	end

LilycoveCity_House3_Text_LearnFromMasterOfPokeblocks:
	.string "Nossa, nossa! Viajando por aí tão\n"
	.string "jovem? Que maravilha!\p"
	.string "Meus filhos podiam aprender uma coisa\n"
	.string "ou duas com você!\p"
	.string "Eu? Sou mestra em {POKEBLOCK}S.\p"
	.string "Se eu levar um pouquinho a sério, faço\n"
	.string "{POKEBLOCK}S ótimos.\p"
	.string "Quer aprender comigo, a mestra dos\n"
	.string "{POKEBLOCK}S?$"

LilycoveCity_House3_Text_OhAreYouSure:
	.string "Ah, é? Tem certeza?\p"
	.string "Não queira fazer tudo por conta\n"
	.string "própria, meu bem!$"

LilycoveCity_House3_Text_ExplainPokeblocks:
	.string "Ah, que bom! Você é inteligente! É meio\n"
	.string "comprido, então preste atenção!\p"
	.string "Preparado?\p"
	.string "Olhando os {POKEBLOCK}S, você vê que eles\n"
	.string "têm uma nota de textura.\p"
	.string "Quanto menor a textura, melhor. Não\n"
	.string "esqueça!\p"
	.string "Um bom {POKEBLOCK} tem textura baixa e\n"
	.string "nível alto.\p"
	.string "E um POKéMON consegue comer mais\n"
	.string "{POKEBLOCK}S bons do que comuns.\p"
	.string "E isto é importante.\p"
	.string "Para fazer {POKEBLOCK}S macios, use\n"
	.string "FRUTAS diferentes.\p"
	.string "Não economize: a variedade de FRUTAS\n"
	.string "muda a maciez.\p"
	.string "E mais uma coisa.\p"
	.string "Quanto mais gente misturando, mais\n"
	.string "macios ficam os {POKEBLOCK}S.\p"
	.string "Por isso, converse com os outros e\n"
	.string "façam {POKEBLOCK}S juntos.\p"
	.string "É tudo o que precisa saber para fazer\n"
	.string "bons {POKEBLOCK}S.\p"
	.string "Se todos tivessem POKéMON queridos,\n"
	.string "{POKEBLOCK}S macios e uma família\l"
	.string "carinhosa, o mundo seria mais feliz.\p"
	.string "Não desista, meu bem!$"

LilycoveCity_House3_Text_HappyToHaveQuadruplets:
	.string "Quando minha esposa teve quadrigêmeos,\n"
	.string "levei um susto e tanto.\p"
	.string "Mas agora fico feliz de vê-los\n"
	.string "brincando juntos.$"

LilycoveCity_House3_Text_GoingToWinMultiBattles:
	.string "Estamos em BATALHAS MÚLTIPLAS, mas sei\n"
	.string "que vou ganhar.$"

LilycoveCity_House3_Text_LikeMixingAtRecordCorner:
	.string "Gostamos de misturar coisas no CANTO\n"
	.string "DOS RECORDES.\p"
	.string "Mas o que é que se mistura?$"

LilycoveCity_House3_Text_MakePokeblocksWithBerryBlender:
	.string "Vamos fazer superblocos {POKEBLOCK} no\n"
	.string "BERRY BLENDER!$"

LilycoveCity_House3_Text_GoingToEnterContest:
	.string "Quero me gabar da força do meu POKéMON,\n"
	.string "então vamos juntos a um CONCURSO.$"

