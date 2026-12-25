SSAnne_Kitchen_Frlg_MapScripts::
	.byte 0

SSAnne_Kitchen_EventScript_Chef1::
	msgbox SSAnne_Kitchen_Text_BusyOutOfTheWay, MSGBOX_NPC
	end

SSAnne_Kitchen_EventScript_Chef2::
	msgbox SSAnne_Kitchen_Text_SawOddBerryInTrash, MSGBOX_NPC
	end

SSAnne_Kitchen_EventScript_Chef3::
	msgbox SSAnne_Kitchen_Text_SoBusyImDizzy, MSGBOX_NPC
	end

SSAnne_Kitchen_EventScript_Chef4::
	lock
	faceplayer
	msgbox SSAnne_Kitchen_Text_IAmLeChefMainCourseIs
	random 3
	copyvar VAR_0x8008, VAR_RESULT
	call_if_eq VAR_0x8008, 0, SSAnne_Kitchen_EventScript_SalmonDuSalad
	call_if_eq VAR_0x8008, 1, SSAnne_Kitchen_EventScript_EelsAuBarbecue
	call_if_eq VAR_0x8008, 2, SSAnne_Kitchen_EventScript_PrimeBeefsteak
	release
	end

SSAnne_Kitchen_EventScript_SalmonDuSalad::
	msgbox SSAnne_Kitchen_Text_SalmonDuSalad
	return

SSAnne_Kitchen_EventScript_EelsAuBarbecue::
	msgbox SSAnne_Kitchen_Text_EelsAuBarbecue
	return

SSAnne_Kitchen_EventScript_PrimeBeefsteak::
	msgbox SSAnne_Kitchen_Text_PrimeBeefsteak
	return

SSAnne_Kitchen_EventScript_Chef5::
	msgbox SSAnne_Kitchen_Text_PeelSpudsEveryDay, MSGBOX_NPC
	end

SSAnne_Kitchen_EventScript_Chef6::
	msgbox SSAnne_Kitchen_Text_HearAboutSnorlaxItsAGlutton, MSGBOX_NPC
	end

SSAnne_Kitchen_EventScript_Chef7::
	msgbox SSAnne_Kitchen_Text_OnlyGetToPeelOnions, MSGBOX_NPC
	end

SSAnne_Kitchen_Text_BusyOutOfTheWay::
	.string "Você, mon petit! Estamos ocupados! Saia\n"
	.string "da frente!$"

SSAnne_Kitchen_Text_SawOddBerryInTrash::
	.string "Vi uma BERRY estranha no lixo. O que\n"
	.string "será que era?$"

SSAnne_Kitchen_Text_SoBusyImDizzy::
	.string "Estou com tanto trabalho que fico\n"
	.string "tonto! Abra espaço!$"

SSAnne_Kitchen_Text_PeelSpudsEveryDay::
	.string "Hum-hum-hum…\p"
	.string "Descasco batatas todo dia! Hum-hum…$"

SSAnne_Kitchen_Text_HearAboutSnorlaxItsAGlutton::
	.string "Já ouviu falar do SNORLAX? É um comilão.\p"
	.string "Nenhum outro POKéMON come e dorme como\n"
	.string "ele!$"

SSAnne_Kitchen_Text_OnlyGetToPeelOnions::
	.string "Snif… Snif…\p"
	.string "Só me deixam descascar cebolas… Snif…$"

SSAnne_Kitchen_Text_IAmLeChefMainCourseIs::
	.string "Hã-ham! Oui, eu sou le CHEF!\p"
	.string "Le prato principal é$"

SSAnne_Kitchen_Text_SalmonDuSalad::
	.string "Salada du Salmão!\p"
	.string "Mas les convidados podem reclamar que é\n"
	.string "peixe de novo!$"

SSAnne_Kitchen_Text_EelsAuBarbecue::
	.string "Enguias au Churrasco!\p"
	.string "Receio que les convidados façam um\n"
	.string "motim.$"

SSAnne_Kitchen_Text_PrimeBeefsteak::
	.string "Bife de Primeira!\p"
	.string "Mas será que tenho filés du boi\n"
	.string "suficientes?$"

