Hisui_Ginkgo_MapScripts::
	.byte 0

Hisui_Ginkgo_EventScript_Locked::
	msgbox Regions_Text_Locked, MSGBOX_SIGN
	end

Hisui_Ginkgo_EventScript_Sign1::
	msgbox Hisui_Ginkgo_EventScript_Sign1_Text, MSGBOX_SIGN
	end

Hisui_Ginkgo_EventScript_Sign1_Text::
	.string "ENSEADA GINKGO\p"
	.string "Mercadores e marés.$"

Hisui_Ginkgo_EventScript_Sign2::
	msgbox Hisui_Ginkgo_EventScript_Sign2_Text, MSGBOX_SIGN
	end

Hisui_Ginkgo_EventScript_Sign2_Text::
	.string "ALTAR DE ARCANINE\p"
	.string "GUARDIÃ: PALINA\p"
	.string "A mãe da ilha de fogo!$"

Hisui_Ginkgo_EventScript_Npc1::
	msgbox Hisui_Ginkgo_EventScript_Npc1_Text, MSGBOX_NPC
	end

Hisui_Ginkgo_EventScript_Npc1_Text::
	.string "O VOLO vende de tudo. E pergunta de\n"
	.string "tudo. Principalmente de ruínas.$"

Hisui_Ginkgo_EventScript_Npc2::
	msgbox Hisui_Ginkgo_EventScript_Npc2_Text, MSGBOX_NPC
	end

Hisui_Ginkgo_EventScript_Npc2_Text::
	.string "O filhote de ARCANINE chora de noite. A\n"
	.string "PALINA canta para ele.$"

Hisui_Ginkgo_EventScript_Pet1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_GROWLITHE_HISUI, CRY_MODE_NORMAL
	msgbox Hisui_Ginkgo_EventScript_Pet1_Text, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Hisui_Ginkgo_EventScript_Pet1_Text::
	.string "Grr-au! (O pelo cai no olho.)$"

