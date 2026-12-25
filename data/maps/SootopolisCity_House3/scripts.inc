SootopolisCity_House3_MapScripts::
	.byte 0

SootopolisCity_House3_EventScript_Woman::
	lock
	faceplayer
	msgbox SootopolisCity_House3_Text_JuanHasManyFansDoYou, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, SootopolisCity_House3_EventScript_HaveFans
	msgbox SootopolisCity_House3_Text_LonesomeTryWorkingHarder, MSGBOX_DEFAULT
	release
	end

SootopolisCity_House3_EventScript_HaveFans::
	msgbox SootopolisCity_House3_Text_YouMustBePrettyStrong, MSGBOX_DEFAULT
	release
	end

SootopolisCity_House3_EventScript_Girl::
	msgbox SootopolisCity_House3_Text_TrainerFanClubWasWild, MSGBOX_NPC
	end

SootopolisCity_House3_Text_JuanHasManyFansDoYou:
	.string "Você é TREINADOR POKéMON, não é?\p"
	.string "O JUAN, de SOOTOPOLIS, tem muitos fãs.\n"
	.string "Até mais que WALLACE, seu aluno!\p"
	.string "Você tem algum?$"

SootopolisCity_House3_Text_YouMustBePrettyStrong:
	.string "Oh, então você deve ser bem forte.$"

SootopolisCity_House3_Text_LonesomeTryWorkingHarder:
	.string "Ah, puxa… Isso é meio solitário.\p"
	.string "Tente se esforçar um pouco mais para\n"
	.string "ter fãs.$"

SootopolisCity_House3_Text_TrainerFanClubWasWild:
	.string "Fãs dedicados vêm até de fora de HOENN.\p"
	.string "Foi uma loucura quando fui ao FÃ-CLUBE\n"
	.string "DE TREINADORES em LILYCOVE.$"

