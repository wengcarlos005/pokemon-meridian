SevenIsland_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SevenIsland_OnTransition
	.byte 0

SevenIsland_OnTransition::
	setworldmapflag FLAG_WORLD_MAP_SEVEN_ISLAND
	end

SevenIsland_EventScript_IslandSign::
	msgbox SevenIsland_Text_IslandSign, MSGBOX_SIGN
	end

SevenIsland_EventScript_OldWoman::
	msgbox SevenIsland_Text_IslandsMadeInSevenDays, MSGBOX_NPC
	end

SevenIsland_EventScript_Scientist::
	msgbox SevenIsland_Text_IslandVirtuallyUntouched, MSGBOX_NPC
	end

Text_SwordsDanceTeach::
	.string "Pouca gente vem até aqui.\p"
	.string "Se eu treinar neste lugar, vou ficar\n"
	.string "cada vez mais forte.\p"
	.string "É, cada vez mais forte…\p"
	.string "Quer aprender um golpe assim? É SWORDS\n"
	.string "DANCE.$"

Text_SwordsDanceDeclined::
	.string "Bom, tudo bem também.$"

Text_SwordsDanceWhichMon::
	.string "Certo, escolha o POKéMON que vai\n"
	.string "aprender.$"

Text_SwordsDanceTaught::
	.string "Quem dera pudéssemos ficar cada vez\n"
	.string "mais fortes, hein?$"

SevenIsland_Text_IslandSign::
	.string "SEVEN ISLAND Ilha Quest, da Busca\n"
	.string "Infinita$"

SevenIsland_Text_IslandsMadeInSevenDays::
	.string "As SEVII ISLANDS têm esse nome porque\n"
	.string "são sete.\p"
	.string "…Ou pelo menos é o que os jovens\n"
	.string "pensam.\p"
	.string "Na verdade, é porque dizem que foram\n"
	.string "criadas em sete dias.$"

SevenIsland_Text_IslandVirtuallyUntouched::
	.string "Esta ilha foi deixada quase intocada,\n"
	.string "ao natural.\p"
	.string "Por isso pode ser meio difícil andar por\n"
	.string "aqui.$"

