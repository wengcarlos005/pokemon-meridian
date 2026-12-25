extern const u8 EventScript_FollowerIsShivering[];
extern const u8 EventScript_FollowerNostalgia[];
extern const u8 EventScript_FollowerHopping[];
extern const u8 EventScript_FollowerJumpOnPlayer[];
extern const u8 EventScript_FollowerCuddling[];
extern const u8 EventScript_FollowerShiverCuddling[];
extern const u8 EventScript_FollowerGetCloser[];
extern const u8 EventScript_FollowerPokingPlayer[];
extern const u8 EventScript_FollowerLookAround[];
extern const u8 EventScript_FollowerLookAway[];
extern const u8 EventScript_FollowerLookAwayBark[];
extern const u8 EventScript_FollowerLookAwayPoke[];
extern const u8 EventScript_FollowerPokeGround[];
extern const u8 EventScript_FollowerStartled[];
extern const u8 EventScript_FollowerFastHopping[];
extern const u8 EventScript_FollowerDizzy[];
extern const u8 EventScript_FollowerLookAroundScared[];
extern const u8 EventScript_FollowerDance[];
extern const u8 EventScript_FollowerLookUp[];

// 'Generic', unconditional happy messages
static const u8 sHappyMsg00[] = _("{STR_VAR_1} começou a cutucar\na sua barriga.");
static const u8 sHappyMsg01[] = _("{STR_VAR_1} está feliz, mas tem\nvergonha.");
static const u8 sHappyMsg02[] = _("{STR_VAR_1} acompanha você todo\nfeliz.");
static const u8 sHappyMsg03[] = _("{STR_VAR_1} está tranquilo.");
static const u8 sHappyMsg04[] = _("{STR_VAR_1} parece adorar andar\ncom você!");
static const u8 sHappyMsg05[] = _("{STR_VAR_1} está cheio de saúde.");
static const u8 sHappyMsg06[] = _("{STR_VAR_1} parece muito feliz.");
static const u8 sHappyMsg07[] = _("{STR_VAR_1} está se esforçando.");
static const u8 sHappyMsg08[] = _("{STR_VAR_1} sente os cheiros do\nar em volta.");
static const u8 sHappyMsg09[] = _("{STR_VAR_1} pula de alegria!");
static const u8 sHappyMsg10[] = _("{STR_VAR_1} continua ótimo!");
static const u8 sHappyMsg11[] = _("Seu POKéMON sentiu cheiro de\nfumaça.");
static const u8 sHappyMsg12[] = _("{STR_VAR_1} cutuca a sua barriga.");
static const u8 sHappyMsg13[] = _("Seu POKéMON se espreguiçou e está\nrelaxando.");
static const u8 sHappyMsg14[] = _("{STR_VAR_1} parece querer ir na\nfrente!");
static const u8 sHappyMsg15[] = _("{STR_VAR_1} faz o possível para\nacompanhar você.");
static const u8 sHappyMsg16[] = _("{STR_VAR_1} se aninha em você,\ntodo feliz!");
static const u8 sHappyMsg17[] = _("{STR_VAR_1} está cheio de vida!");
static const u8 sHappyMsg18[] = _("{STR_VAR_1} parece muito feliz!");
static const u8 sHappyMsg19[] = _("{STR_VAR_1} está tão feliz que\nnão para quieto!");
static const u8 sHappyMsg20[] = _("{STR_VAR_1} fez que sim com a\ncabeça, devagar.");
static const u8 sHappyMsg21[] = _("{STR_VAR_1} está muito animado!");
static const u8 sHappyMsg22[] = _("{STR_VAR_1} anda por aí ouvindo\nos sons em volta.");
static const u8 sHappyMsg23[] = _("{STR_VAR_1} parece muito\ninteressado.");
static const u8 sHappyMsg24[] = _("{STR_VAR_1} se força a seguir\nem frente.");
static const u8 sHappyMsg25[] = _("{STR_VAR_1} fez uma cara\nradiante!");
static const u8 sHappyMsg26[] = _("{STR_VAR_1} olha feliz para você\ne sorri.");
static const u8 sHappyMsg27[] = _("Seu POKéMON sente o cheiro das\nflores.");
static const u8 sHappyMsg28[] = _("{STR_VAR_1} parece muito feliz\nem ver você!");
static const u8 sHappyMsg29[] = _("{STR_VAR_1} se virou para você\ne sorriu.");
static const u8 sHappyMsg30[] = _("{STR_VAR_1} se aninhou em você,\ntodo feliz!");
// Conditional messages begin here, index 31
static const u8 sHappyMsg31[] = _("Seu POKéMON parece feliz com o\ntempo bom.");
static const u8 sHappyMsg32[] = _("{STR_VAR_1} está tranquilo e\nseguro de si!");

const struct FollowerMsgInfo gFollowerHappyMessages[] = {
    {sHappyMsg00, EventScript_FollowerPokingPlayer},
    {sHappyMsg01}, {sHappyMsg02}, {sHappyMsg03}, {sHappyMsg04}, {sHappyMsg05}, {sHappyMsg06}, {sHappyMsg07},
    {sHappyMsg08, EventScript_FollowerLookAround},
    {sHappyMsg09, EventScript_FollowerHopping},
    {sHappyMsg10}, {sHappyMsg11},
    {sHappyMsg12, EventScript_FollowerPokingPlayer},
    {sHappyMsg13, EventScript_FollowerLookAround},
    {sHappyMsg14}, {sHappyMsg15},
    {sHappyMsg16, EventScript_FollowerCuddling},
    {sHappyMsg17}, {sHappyMsg18},
    {sHappyMsg19, EventScript_FollowerFastHopping},
    {sHappyMsg20}, {sHappyMsg21}, {sHappyMsg22}, {sHappyMsg23}, {sHappyMsg24}, {sHappyMsg25}, {sHappyMsg26}, {sHappyMsg27}, {sHappyMsg28}, {sHappyMsg29},
    {sHappyMsg30, EventScript_FollowerCuddling},
    {sHappyMsg31}, {sHappyMsg32},
};

// Unconditional neutral messages
static const u8 sNeutralMsg00[] = _("{STR_VAR_1} cutuca o chão sem\nparar.");
static const u8 sNeutralMsg01[] = _("{STR_VAR_1} está de guarda.");
static const u8 sNeutralMsg02[] = _("{STR_VAR_1} olha com paciência\npara o nada.");
static const u8 sNeutralMsg03[] = _("{STR_VAR_1} anda por aí.");
static const u8 sNeutralMsg04[] = _("Seu POKéMON deu um bocejo alto!");
static const u8 sNeutralMsg05[] = _("Seu POKéMON olha em volta,\ninquieto.");
static const u8 sNeutralMsg06[] = _("{STR_VAR_1} olha para você e\nsorri.");
static const u8 sNeutralMsg07[] = _("{STR_VAR_1} olha em volta,\ninquieto.");
static const u8 sNeutralMsg08[] = _("{STR_VAR_1} deu um grito de\nguerra.");
static const u8 sNeutralMsg09[] = _("{STR_VAR_1} fez uma dança\nmaravilhosa!");
static const u8 sNeutralMsg10[] = _("{STR_VAR_1} está muito animado.");
static const u8 sNeutralMsg11[] = _("{STR_VAR_1} olha fixo para o\nhorizonte.");
static const u8 sNeutralMsg12[] = _("{STR_VAR_1} está de olho em tudo!");
static const u8 sNeutralMsg13[] = _("{STR_VAR_1} olhou para longe e\nlatiu!");

const struct FollowerMsgInfo gFollowerNeutralMessages[] = {
    {sNeutralMsg00, EventScript_FollowerPokeGround},
    {sNeutralMsg01},
    {sNeutralMsg02, EventScript_FollowerLookAway},
    {sNeutralMsg03, EventScript_FollowerLookAround},
    {sNeutralMsg04},
    {sNeutralMsg05, EventScript_FollowerLookAround},
    {sNeutralMsg06}, {sNeutralMsg07}, {sNeutralMsg08},
    {sNeutralMsg09, EventScript_FollowerDance},
    {sNeutralMsg10},
    {sNeutralMsg11, EventScript_FollowerLookAway},
    {sNeutralMsg12},
    {sNeutralMsg13, EventScript_FollowerLookAwayBark},
};

// Unconditional sad messages
static const u8 sSadMsg00[] = _("{STR_VAR_1} está tonto.");
static const u8 sSadMsg01[] = _("{STR_VAR_1} está pisando nos\nseus pés!");
static const u8 sSadMsg02[] = _("{STR_VAR_1} parece um pouco\ncansado.");
// Conditional messages begin, index 3
static const u8 sSadMsg03[] = _("{STR_VAR_1} não está contente.");
static const u8 sSadMsg04[] = _("{STR_VAR_1} vai cair!\n");
static const u8 sSadMsg05[] = _("{STR_VAR_1} parece prestes a\ncair!");
static const u8 sSadMsg06[] = _("{STR_VAR_1} se esforça muito\npara acompanhar você…");
static const u8 sSadMsg07[] = _("{STR_VAR_1} está nervoso.");

const struct FollowerMsgInfo gFollowerSadMessages[] = {
    {sSadMsg00, EventScript_FollowerDizzy},
    {sSadMsg01}, {sSadMsg02},
    {sSadMsg03}, {sSadMsg04}, {sSadMsg05}, {sSadMsg06}, {sSadMsg07},
};

// Unconditional upset messages
static const u8 sUpsetMsg00[] = _("{STR_VAR_1} parece triste com\nalguma coisa…");
static const u8 sUpsetMsg01[] = _("{STR_VAR_1} está de cara feia.");
static const u8 sUpsetMsg02[] = _("…Seu POKéMON parece estar com\num pouco de frio.");
// Conditional messages, index 3
static const u8 sUpsetMsg03[] = _("{STR_VAR_1} se protege da chuva\nna grama.");

const struct FollowerMsgInfo gFollowerUpsetMessages[] = {
    {sUpsetMsg00}, {sUpsetMsg01},
    {sUpsetMsg02, EventScript_FollowerIsShivering},
    {sUpsetMsg03},
};

// Unconditional angry messages
static const u8 sAngryMsg00[] = _("{STR_VAR_1} deu um rugido!");
static const u8 sAngryMsg01[] = _("{STR_VAR_1} fez cara de bravo!");
static const u8 sAngryMsg02[] = _("{STR_VAR_1} parece bravo por\nalgum motivo.");
static const u8 sAngryMsg03[] = _("Seu POKéMON virou para o outro\nlado, com ar de desafio.");
static const u8 sAngryMsg04[] = _("{STR_VAR_1} soltou um grito.");

const struct FollowerMsgInfo gFollowerAngryMessages[] = {
    {sAngryMsg00}, {sAngryMsg01}, {sAngryMsg02},
    {sAngryMsg03, EventScript_FollowerLookAway},
    {sAngryMsg04},
};

// Unconditional pensive messages
static const u8 sPensiveMsg00[] = _("{STR_VAR_1} olha fixo para\nbaixo.");
static const u8 sPensiveMsg01[] = _("{STR_VAR_1} examina a área.");
static const u8 sPensiveMsg02[] = _("{STR_VAR_1} espia lá embaixo.");
static const u8 sPensiveMsg03[] = _("{STR_VAR_1} luta contra o sono\ncomo pode…");
static const u8 sPensiveMsg04[] = _("{STR_VAR_1} parece andar sem\nrumo.");
static const u8 sPensiveMsg05[] = _("{STR_VAR_1} olha em volta,\ndistraído.");
static const u8 sPensiveMsg06[] = _("{STR_VAR_1} deu um bocejo bem\nalto!");
static const u8 sPensiveMsg07[] = _("{STR_VAR_1} relaxa, bem à\nvontade.");
static const u8 sPensiveMsg08[] = _("{STR_VAR_1} não tira os olhos\ndo seu rosto.");
static const u8 sPensiveMsg09[] = _("{STR_VAR_1} olha fixo para o\nseu rosto.");
static const u8 sPensiveMsg10[] = _("{STR_VAR_1} presta atenção em\nvocê.");
static const u8 sPensiveMsg11[] = _("{STR_VAR_1} olha para as\nprofundezas.");
static const u8 sPensiveMsg12[] = _("{STR_VAR_1} fareja o chão.");
static const u8 sPensiveMsg13[] = _("Seu POKéMON olha fixo para o\nnada.");
static const u8 sPensiveMsg14[] = _("{STR_VAR_1} se concentrou, com\no olhar afiado!");
static const u8 sPensiveMsg15[] = _("{STR_VAR_1} se concentra.");
static const u8 sPensiveMsg16[] = _("{STR_VAR_1} se virou para você\ne fez que sim.");
static const u8 sPensiveMsg17[] = _("{STR_VAR_1} parece um pouco\nnervoso…");
static const u8 sPensiveMsg18[] = _("{STR_VAR_1} olha as suas\npegadas.");
static const u8 sPensiveMsg19[] = _("{STR_VAR_1} olha bem nos seus\nolhos.");

const struct FollowerMsgInfo gFollowerPensiveMessages[] = {
    {sPensiveMsg00},
    {sPensiveMsg01, EventScript_FollowerLookAround},
    {sPensiveMsg02}, {sPensiveMsg03}, {sPensiveMsg04},
    {sPensiveMsg05, EventScript_FollowerLookAround},
    {sPensiveMsg06}, {sPensiveMsg07}, {sPensiveMsg08}, {sPensiveMsg09}, {sPensiveMsg10},
    {sPensiveMsg11, EventScript_FollowerLookAway},
    {sPensiveMsg12, EventScript_FollowerPokeGround},
    {sPensiveMsg13, EventScript_FollowerLookAway},
    {sPensiveMsg14}, {sPensiveMsg15}, {sPensiveMsg16}, {sPensiveMsg17}, {sPensiveMsg18}, {sPensiveMsg19},
};

// All 'love' messages are unconditional
static const u8 sLoveMsg00[] = _("{STR_VAR_1} de repente começou\na chegar mais perto!");
static const u8 sLoveMsg01[] = _("{STR_VAR_1} está com as\nbochechas coradas!");
static const u8 sLoveMsg02[] = _("Uau! {STR_VAR_1} de repente\nabraçou você!");
static const u8 sLoveMsg03[] = _("Uau! {STR_VAR_1} de repente\nquer brincar!");
static const u8 sLoveMsg04[] = _("{STR_VAR_1} se esfrega nas suas\npernas!");
static const u8 sLoveMsg05[] = _("{STR_VAR_1} ficou corado.");
static const u8 sLoveMsg06[] = _("Ah! {STR_VAR_1} se aninha em\nvocê!");
static const u8 sLoveMsg07[] = _("{STR_VAR_1} olha para você com\nadoração!");
static const u8 sLoveMsg08[] = _("{STR_VAR_1} chegou mais perto\nde você.");
static const u8 sLoveMsg09[] = _("{STR_VAR_1} anda juntinho dos\nseus pés.");

const struct FollowerMsgInfo gFollowerLoveMessages[] = {
    {sLoveMsg00, EventScript_FollowerGetCloser},
    {sLoveMsg01},
    {sLoveMsg02, EventScript_FollowerCuddling},
    {sLoveMsg03},
    {sLoveMsg04, EventScript_FollowerCuddling},
    {sLoveMsg05},
    {sLoveMsg06, EventScript_FollowerCuddling},
    {sLoveMsg07},
    {sLoveMsg08, EventScript_FollowerGetCloser},
    {sLoveMsg09},
};

// Unconditional surprised messages
static const u8 sSurpriseMsg00[] = _("{STR_VAR_1} está quase caindo!");
static const u8 sSurpriseMsg01[] = _("{STR_VAR_1} esbarrou em você!");
static const u8 sSurpriseMsg02[] = _("{STR_VAR_1} parece ainda não ter\nse acostumado com o nome.");
static const u8 sSurpriseMsg03[] = _("{STR_VAR_1} espia lá embaixo.");
static const u8 sSurpriseMsg04[] = _("Seu POKéMON tropeçou e quase\ncaiu!");
static const u8 sSurpriseMsg05[] = _("{STR_VAR_1} sentiu alguma coisa\ne está uivando!");
static const u8 sSurpriseMsg06[] = _("{STR_VAR_1} parece renovado!");
static const u8 sSurpriseMsg07[] = _("{STR_VAR_1} virou de repente e\ncomeçou a latir!");
static const u8 sSurpriseMsg08[] = _("{STR_VAR_1} virou de repente!");
static const u8 sSurpriseMsg09[] = _("Seu POKéMON se assustou quando\nvocê falou com ele!");
static const u8 sSurpriseMsg10[] = _("Snif, snif, que cheiro bom!");
static const u8 sSurpriseMsg11[] = _("{STR_VAR_1} se sente renovado.");
static const u8 sSurpriseMsg12[] = _("{STR_VAR_1} cambaleia e parece\nque vai cair.");
static const u8 sSurpriseMsg13[] = _("{STR_VAR_1} está quase caindo.");
static const u8 sSurpriseMsg14[] = _("{STR_VAR_1} anda com cuidado.");
static const u8 sSurpriseMsg15[] = _("{STR_VAR_1} está ficando tenso\nde nervosismo.");
static const u8 sSurpriseMsg16[] = _("{STR_VAR_1} sentiu algo estranho\ne se assustou!");
static const u8 sSurpriseMsg17[] = _("{STR_VAR_1} está com medo e se\nencostou em você!");
static const u8 sSurpriseMsg18[] = _("{STR_VAR_1} sente uma presença\nestranha…");
static const u8 sSurpriseMsg19[] = _("{STR_VAR_1} está ficando tenso\nde nervosismo.");
// Conditional messages, index 20
static const u8 sSurpriseMsg20[] = _("{STR_VAR_1} parece muito\nsurpreso com a chuva!");

const struct FollowerMsgInfo gFollowerSurpriseMessages[] = {
    {sSurpriseMsg00},
    {sSurpriseMsg01, EventScript_FollowerPokingPlayer},
    {sSurpriseMsg02}, {sSurpriseMsg03}, {sSurpriseMsg04}, {sSurpriseMsg05}, {sSurpriseMsg06},
    {sSurpriseMsg07, EventScript_FollowerLookAwayBark},
    {sSurpriseMsg08, EventScript_FollowerLookAway},
    {sSurpriseMsg09},
    {sSurpriseMsg10, EventScript_FollowerLookAround},
    {sSurpriseMsg11}, {sSurpriseMsg12}, {sSurpriseMsg13}, {sSurpriseMsg14}, {sSurpriseMsg15}, {sSurpriseMsg16},
    {sSurpriseMsg17, EventScript_FollowerCuddling},
    {sSurpriseMsg18},
    {sSurpriseMsg19, EventScript_FollowerLookAround},
    {sSurpriseMsg20},
};

// Unconditional curious messages
static const u8 sCuriousMsg00[] = _("Seu POKéMON procura alguma coisa,\ninquieto.");
static const u8 sCuriousMsg01[] = _("Seu POKéMON não olhava para onde\nia e trombou em você!");
static const u8 sCuriousMsg02[] = _("Snif, snif! Será que há alguma\ncoisa por perto?");
static const u8 sCuriousMsg03[] = _("{STR_VAR_1} brinca de rolar uma\npedrinha.");
static const u8 sCuriousMsg04[] = _("{STR_VAR_1} anda por aí à\nprocura de alguma coisa.");
static const u8 sCuriousMsg05[] = _("{STR_VAR_1} fareja você.");
static const u8 sCuriousMsg06[] = _("{STR_VAR_1} parece hesitar um\npouco…");

const struct FollowerMsgInfo gFollowerCuriousMessages[] = {
    {sCuriousMsg00, EventScript_FollowerLookAround},
    {sCuriousMsg01, EventScript_FollowerPokingPlayer},
    {sCuriousMsg02}, {sCuriousMsg03},
    {sCuriousMsg04, EventScript_FollowerLookAround},
    {sCuriousMsg05}, {sCuriousMsg06},
};

// Unconditional music messages
static const u8 sMusicMsg00[] = _("{STR_VAR_1} exibe a sua\nagilidade!");
static const u8 sMusicMsg01[] = _("{STR_VAR_1} se mexe, todo\nfeliz!");
static const u8 sMusicMsg02[] = _("Uau! {STR_VAR_1} de repente\ncomeçou a dançar de alegria!");
static const u8 sMusicMsg03[] = _("{STR_VAR_1} segue firme no seu\npasso!");
static const u8 sMusicMsg04[] = _("{STR_VAR_1} parece querer\nbrincar com você.");
static const u8 sMusicMsg05[] = _("{STR_VAR_1} saltita, feliz.");
static const u8 sMusicMsg06[] = _("{STR_VAR_1} canta e cantarola.");
static const u8 sMusicMsg07[] = _("{STR_VAR_1} mordisca os seus\npés!");
static const u8 sMusicMsg08[] = _("{STR_VAR_1} se vira e olha para\nvocê.");
static const u8 sMusicMsg09[] = _("{STR_VAR_1} se esforça para\nexibir a sua força!");
static const u8 sMusicMsg10[] = _("Uau! {STR_VAR_1} de repente\ndançou de alegria!");
static const u8 sMusicMsg11[] = _("{STR_VAR_1} está alegre!");
static const u8 sMusicMsg12[] = _("{STR_VAR_1} pula para lá e para\ncá, sem preocupação!");
static const u8 sMusicMsg13[] = _("Seu POKéMON parece sentir um\ncheiro que traz saudade…");
// Conditional music messages, index 14
static const u8 sMusicMsg14[] = _("{STR_VAR_1} está muito feliz com\na chuva.");

const struct FollowerMsgInfo gFollowerMusicMessages[] = {
    {sMusicMsg00, EventScript_FollowerLookAround},
    {sMusicMsg01},
    {sMusicMsg02, EventScript_FollowerDance},
    {sMusicMsg03},
    {sMusicMsg04, EventScript_FollowerHopping},
    {sMusicMsg05, EventScript_FollowerHopping},
    {sMusicMsg06}, {sMusicMsg07}, {sMusicMsg08}, {sMusicMsg09},
    {sMusicMsg10, EventScript_FollowerDance},
    {sMusicMsg11},
    {sMusicMsg12, EventScript_FollowerHopping},
    {sMusicMsg13, EventScript_FollowerNostalgia},
    {sMusicMsg14}
};


static const u8 sPoisonedMsg00[] = _("{STR_VAR_1} treme por causa do\nveneno.");

const struct FollowerMsgInfo gFollowerPoisonedMessages[] = {
    {sPoisonedMsg00, EventScript_FollowerIsShivering},
};
