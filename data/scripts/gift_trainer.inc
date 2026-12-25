MysteryGiftScript_VisitingTrainer::
	setvaddress MysteryGiftScript_VisitingTrainer
	special ValidateEReaderTrainer
	vgoto_if_eq VAR_RESULT, 0, MysteryGiftScript_VisitingTrainerArrived
	lock
	faceplayer
	vmessage sText_MysteryGiftVisitingTrainerInstructions
	waitmessage
	waitbuttonpress
	release
	end

MysteryGiftScript_VisitingTrainerArrived:
	lock
	faceplayer
	vmessage sText_MysteryGiftVisitingTrainerArrived
	waitmessage
	waitbuttonpress
	release
	end

sText_MysteryGiftVisitingTrainerInstructions:
	.string "Obrigado por usar o Sistema PRESENTE\n"
	.string "MISTERIOSO.\p"
	.string "Com este WONDER CARD, você pode\n"
	.string "responder a uma pesquisa num MERCADO\l"
	.string "POKéMON.\p"
	.string "Use essas pesquisas para convidar\n"
	.string "TREINADORES a SOOTOPOLIS CITY.\p"
	.string "…Vou lhe dar uma senha secreta para a\n"
	.string "pesquisa:\p"
	.string "“GIVE ME AWESOME TRAINER”\p"
	.string "Escreva isso numa pesquisa e mande ao\n"
	.string "SISTEMA DE COMUNICAÇÃO SEM FIO.$"

sText_MysteryGiftVisitingTrainerArrived:
	.string "Obrigado por usar o Sistema PRESENTE\n"
	.string "MISTERIOSO.\p"
	.string "Um TREINADOR chegou a SOOTOPOLIS CITY\n"
	.string "procurando você.\p"
	.string "Esperamos que goste de batalhar com\n"
	.string "esse visitante.\p"
	.string "Você pode convidar outros TREINADORES\n"
	.string "usando outras senhas.\p"
	.string "Procure outras senhas que funcionem.$"
