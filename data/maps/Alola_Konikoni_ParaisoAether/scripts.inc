Alola_Konikoni_ParaisoAether_MapScripts::
	.byte 0

Alola_Konikoni_ParaisoAether_EventScript_Boss::
	lock
	faceplayer
	msgbox Alola_Konikoni_ParaisoAether_EventScript_Boss_Text, MSGBOX_DEFAULT
	msgbox Alola_Konikoni_ParaisoAether_EventScript_Boss_After, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_ALOLA_TALE_PARAISOAETHER
	fadescreen FADE_FROM_BLACK
	release
	end

Alola_Konikoni_ParaisoAether_EventScript_Boss_Text::
	.string "LUSAMINE: Seja bem-vindo ao PARAÍSO\n"
	.string "AETHER. Eu sou a LUSAMINE.\p"
	.string "Os POKéMON precisam de amor, e eu dou\n"
	.string "todo o meu amor a eles. Só a eles.\p"
	.string "...O que é isso? O chão está tremendo!$"

Alola_Konikoni_ParaisoAether_EventScript_Boss_After::
	.string "O ar se rasga! De um buraco de luz sai\n"
	.string "uma criatura transparente, como uma\l"
	.string "água-viva de vidro.\p"
	.string "Ela olha para todos, parece com medo... e\n"
	.string "some de volta.\p"
	.string "LUSAMINE: Uma ULTRACRIATURA! Que\n"
	.string "linda... Eu PRECISO dela!\p"
	.string "LUSAMINE: Vocês não viram nada. Boa\n"
	.string "viagem.$"

Alola_Konikoni_ParaisoAether_EventScript_P1::
	msgbox Alola_Konikoni_ParaisoAether_EventScript_P1_Text, MSGBOX_NPC
	end

Alola_Konikoni_ParaisoAether_EventScript_P1_Text::
	.string "WICKE: A presidente era tão carinhosa\n"
	.string "antes de o marido sumir num buraco\l"
	.string "daqueles...$"

