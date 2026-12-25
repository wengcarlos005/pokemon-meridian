RustboroCity_DevonCorp_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, RustboroCity_DevonCorp_1F_OnTransition
	.byte 0

RustboroCity_DevonCorp_1F_OnTransition:
	call_if_unset FLAG_RETURNED_DEVON_GOODS, RustboroCity_DevonCorp_1F_EventScript_BlockStairs
	end

RustboroCity_DevonCorp_1F_EventScript_BlockStairs::
	setobjectxyperm LOCALID_DEVON_CORP_STAIR_GUARD, 14, 2
	setobjectmovementtype LOCALID_DEVON_CORP_STAIR_GUARD, MOVEMENT_TYPE_FACE_DOWN
	return

RustboroCity_DevonCorp_1F_EventScript_Employee::
	lock
	faceplayer
	goto_if_set FLAG_RETURNED_DEVON_GOODS, RustboroCity_DevonCorp_1F_EventScript_GoodsRecovered
	goto_if_set FLAG_DEVON_GOODS_STOLEN, RustboroCity_DevonCorp_1F_EventScript_RobberWasntBright
	msgbox RustboroCity_DevonCorp_1F_Text_ThoseShoesAreOurProduct, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_1F_EventScript_RobberWasntBright::
	msgbox RustboroCity_DevonCorp_1F_Text_RobberWasntVeryBright, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_1F_EventScript_GoodsRecovered::
	msgbox RustboroCity_DevonCorp_1F_Text_SoundsLikeStolenGoodsRecovered, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_1F_EventScript_StairGuard::
	lock
	faceplayer
	goto_if_set FLAG_RETURNED_DEVON_GOODS, RustboroCity_DevonCorp_1F_EventScript_AlwaysWelcome
	goto_if_set FLAG_RECOVERED_DEVON_GOODS, RustboroCity_DevonCorp_1F_EventScript_GotRobbed
	goto_if_set FLAG_DEVON_GOODS_STOLEN, RustboroCity_DevonCorp_1F_EventScript_GotRobbed
	msgbox RustboroCity_DevonCorp_1F_Text_OnlyAuthorizedPeopleEnter, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_1F_EventScript_AlwaysWelcome::
	msgbox RustboroCity_DevonCorp_1F_Text_YoureAlwaysWelcomeHere, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_1F_EventScript_GotRobbed::
	msgbox RustboroCity_DevonCorp_1F_Text_HowCouldWeGetRobbed, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_1F_EventScript_Greeter::
	lock
	faceplayer
	goto_if_set FLAG_RETURNED_DEVON_GOODS, RustboroCity_DevonCorp_1F_EventScript_WelcomeToDevonCorp
	goto_if_set FLAG_RECOVERED_DEVON_GOODS, RustboroCity_DevonCorp_1F_EventScript_StaffGotRobbed
	goto_if_set FLAG_DEVON_GOODS_STOLEN, RustboroCity_DevonCorp_1F_EventScript_StaffGotRobbed
	msgbox RustboroCity_DevonCorp_1F_Text_WelcomeToDevonCorp, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_1F_EventScript_WelcomeToDevonCorp::
	msgbox RustboroCity_DevonCorp_1F_Text_WelcomeToDevonCorp, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_1F_EventScript_StaffGotRobbed::
	msgbox RustboroCity_DevonCorp_1F_Text_StaffGotRobbed, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_1F_EventScript_RocksMetalDisplay::
	msgbox RustboroCity_DevonCorp_1F_Text_RocksMetalDisplay, MSGBOX_SIGN
	end

RustboroCity_DevonCorp_1F_EventScript_ProductsDisplay::
	msgbox RustboroCity_DevonCorp_1F_Text_ProductDisplay, MSGBOX_SIGN
	end

RustboroCity_DevonCorp_1F_Text_WelcomeToDevonCorp:
	.string "Olá, boas-vindas à CORPORAÇÃO DEVON.\p"
	.string "Temos orgulho de fazer itens e remédios\n"
	.string "que melhoram sua vida.$"

RustboroCity_DevonCorp_1F_Text_StaffGotRobbed:
	.string "Um dos nossos pesquisadores foi bobo e\n"
	.string "roubaram dele um pacote importante.$"

RustboroCity_DevonCorp_1F_Text_ThoseShoesAreOurProduct:
	.string "Ei, esses TÊNIS DE CORRIDA! São nossos!\p"
	.string "Fico feliz de ver alguém usando algo que\n"
	.string "fizemos.$"

RustboroCity_DevonCorp_1F_Text_RobberWasntVeryBright:
	.string "Aquele pacote roubado…\p"
	.string "Claro que é importante, mas não é algo\n"
	.string "que qualquer um saiba usar.\p"
	.string "Acho que o ladrão não era muito\n"
	.string "inteligente.$"

RustboroCity_DevonCorp_1F_Text_SoundsLikeStolenGoodsRecovered:
	.string "Parece que recuperaram as PEÇAS DEVON\n"
	.string "roubadas.$"

RustboroCity_DevonCorp_1F_Text_OnlyAuthorizedPeopleEnter:
	.string "Desculpe, só pessoas autorizadas podem\n"
	.string "entrar aqui.$"

RustboroCity_DevonCorp_1F_Text_HowCouldWeGetRobbed:
	.string "É muita burrice. Como nos deixamos\n"
	.string "roubar?$"

RustboroCity_DevonCorp_1F_Text_YoureAlwaysWelcomeHere:
	.string "Oi! Você é sempre bem-vindo aqui!$"

RustboroCity_DevonCorp_1F_Text_RocksMetalDisplay:
	.string "Há amostras de rochas e metais na\n"
	.string "vitrine.\p"
	.string "Um painel diz o seguinte…\p"
	.string "“A CORPORAÇÃO DEVON começou extraindo\n"
	.string "pedras em pedreiras.\p"
	.string "“Também produzia ferro a partir de\n"
	.string "grãos na areia.\p"
	.string "“Desse começo humilde, a DEVON cresceu.\p"
	.string "“Hoje fabrica uma grande variedade de\n"
	.string "produtos industriais.”$"

RustboroCity_DevonCorp_1F_Text_ProductDisplay:
	.string "Protótipos e produtos em teste enchem\n"
	.string "a vitrine.\p"
	.string "Há um painel com uma descrição…\p"
	.string "“Além de produtos industriais, a DEVON\n"
	.string "agora vende artigos diversos e\l"
	.string "remédios para uma vida melhor.\p"
	.string "“Há pouco, começou a vender\n"
	.string "ferramentas para TREINADORES POKéMON,\l"
	.string "como POKé BOLAS e sistemas POKéNAV.”$"

