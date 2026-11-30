#include "organic.h"
#include <stdbool.h>


enum {
    Methane, Ethane, Propane, Butane, Methylpropane,
    Ethene, Propene, Butene, Pentene, Dibromoethane,
    Methanol, Ethanol, Propan1ol, Butan1ol, Propan2ol, Pentan1ol, Methylbutanol,
    Methanoic, Ethanoic, Propanoic, Butanoic,
    EthylEthanoate, MethylEthanoate, MethylMethanoate, EthylMethanoate,
    MethylPropanoate, EthylPropanoate, PropylEthanoate, ButylEthanoate,
    Ethanediol, Propanediol, Butanediol, Pentanediol, Hexanediol,
    Ethanedioic, Propanedioic, Butanedioic, Pentanedioic, Hexanedioic,
    Water, Oxygen, CarbonDioxide, CarbonMonoxide, Bromine, OxidisingOxygen, Glucose,
    FirstJoin, SecondJoin, Polyester, TwoRepeats, SecondPolyester, Polyethene, Polypropene
};

const char *const organic_topic_titles[] = {
    [OrganicAlkanes] = "Crude oil and alkanes",
    [OrganicAlkenes] = "Alkene structures",
    [OrganicAlkeneReactions] = "Alkene reactions",
    [OrganicAlcohols] = "Alcohols",
    [OrganicAcids] = "Carboxylic acids and esters",
    [OrganicAddition] = "Addition polymers",
    [OrganicCondensation] = "Condensation polymers (higher only)",
    [OrganicCracking] = "Cracking and alkenes",
    [OrganicBurning] = "Hydrocarbon trends and burning",
    [OrganicWeakAcid] = "Carboxylic acid ionisation (higher only)"
};

const char *const organic_topic_sections[] = {
    [OrganicAlkanes] = "4.7.1.1", [OrganicAlkenes] = "4.7.2.1",
    [OrganicAlkeneReactions] = "4.7.2.2", [OrganicAlcohols] = "4.7.2.3",
    [OrganicAcids] = "4.7.2.4", [OrganicAddition] = "4.7.3.1",
    [OrganicCondensation] = "4.7.3.2", [OrganicCracking] = "4.7.1.4",
    [OrganicBurning] = "4.7.1.3", [OrganicWeakAcid] = "4.7.2.4"
};

#define M(name, formula, condensed, chain, above, bonds, topic) \
    {name, formula, condensed, chain, above, bonds, 0, 0, topic}
#define POLY(name, condensed, chain, above, ends, acid) \
    {name, "", condensed, chain, above, 0, ends, acid, OrganicNoTopic}

const OrganicMolecule organic_molecules[] = {
    [Methane] = M("Methane", "CH_{4}", "", "C", "", 0, OrganicAlkanes),
    [Ethane] = M("Ethane", "C_{2}H_{6}", "CH_{3}CH_{3}", "CC", "", 0, OrganicAlkanes),
    [Propane] = M("Propane", "C_{3}H_{8}", "CH_{3}CH_{2}CH_{3}", "CCC", "", 0, OrganicAlkanes),
    [Butane] = M("Butane", "C_{4}H_{10}", "CH_{3}(CH_{2})_{2}CH_{3}", "CCCC", "", 0, OrganicAlkanes),
    [Methylpropane] = M("Methylpropane", "C_{4}H_{10}", "CH(CH_{3})_{3}", "CCC", " C", 0, OrganicAlkanes),

    [Ethene] = M("Ethene", "C_{2}H_{4}", "CH_{2}=CH_{2}", "CC", "", "2", OrganicAlkenes),
    [Propene] = M("Propene", "C_{3}H_{6}", "CH_{2}=CHCH_{3}", "CCC", "", "2", OrganicAlkenes),
    [Butene] = M("But-1-ene", "C_{4}H_{8}", "CH_{2}=CHCH_{2}CH_{3}", "CCCC", "", "2", OrganicAlkenes),
    [Pentene] = M("Pent-1-ene", "C_{5}H_{10}", "CH_{2}=CH(CH_{2})_{2}CH_{3}", "CCCCC", "", "2", OrganicAlkenes),
    [Dibromoethane] = M("1,2-Dibromoethane", "C_{2}H_{4}Br_{2}", "BrCH_{2}CH_{2}Br", "BCCB", "", 0, OrganicAlkeneReactions),

    [Methanol] = M("Methanol", "CH_{4}O", "CH_{3}OH", "COH", "", 0, OrganicAlcohols),
    [Ethanol] = M("Ethanol", "C_{2}H_{6}O", "CH_{3}CH_{2}OH", "CCOH", "", 0, OrganicAlcohols),
    [Propan1ol] = M("Propan-1-ol", "C_{3}H_{8}O", "CH_{3}CH_{2}CH_{2}OH", "CCCOH", "", 0, OrganicAlcohols),
    [Butan1ol] = M("Butan-1-ol", "C_{4}H_{10}O", "CH_{3}(CH_{2})_{3}OH", "CCCCOH", "", 0, OrganicAlcohols),
    [Propan2ol] = M("Propan-2-ol", "C_{3}H_{8}O", "CH_{3}CH(OH)CH_{3}", "CCC", " O", 0, OrganicAlcohols),
    [Pentan1ol] = M("Pentan-1-ol", "C_{5}H_{12}O", "CH_{3}(CH_{2})_{4}OH", "CCCCCOH", "", 0, OrganicAlcohols),
    [Methylbutanol] = M("2-Methylbutan-1-ol", "C_{5}H_{12}O", "HOCH_{2}CH(CH_{3})CH_{2}CH_{3}", "HOCCCC", "   C", 0, OrganicAlcohols),

    [Methanoic] = M("Methanoic acid", "CH_{2}O_{2}", "HCOOH", "COH", "o", 0, OrganicAcids),
    [Ethanoic] = M("Ethanoic acid", "C_{2}H_{4}O_{2}", "CH_{3}COOH", "CCOH", " o", 0, OrganicAcids),
    [Propanoic] = M("Propanoic acid", "C_{3}H_{6}O_{2}", "CH_{3}CH_{2}COOH", "CCCOH", "  o", 0, OrganicAcids),
    [Butanoic] = M("Butanoic acid", "C_{4}H_{8}O_{2}", "CH_{3}(CH_{2})_{2}COOH", "CCCCOH", "   o", 0, OrganicAcids),

    [EthylEthanoate] = M("Ethyl ethanoate", "C_{4}H_{8}O_{2}", "CH_{3}C(=O)OCH_{2}CH_{3}", "CCOCC", " o", 0, OrganicAcids),
    [MethylEthanoate] = M("Methyl ethanoate", "C_{3}H_{6}O_{2}", "CH_{3}C(=O)OCH_{3}", "CCOC", " o", 0, OrganicAcids),
    [MethylMethanoate] = M("Methyl methanoate", "C_{2}H_{4}O_{2}", "HC(=O)OCH_{3}", "COC", "o", 0, OrganicAcids),
    [EthylMethanoate] = M("Ethyl methanoate", "C_{3}H_{6}O_{2}", "HC(=O)OCH_{2}CH_{3}", "COCC", "o", 0, OrganicAcids),
    [MethylPropanoate] = M("Methyl propanoate", "C_{4}H_{8}O_{2}", "CH_{3}CH_{2}C(=O)OCH_{3}", "CCCOC", "  o", 0, OrganicAcids),
    [EthylPropanoate] = M("Ethyl propanoate", "C_{5}H_{10}O_{2}", "CH_{3}CH_{2}C(=O)OCH_{2}CH_{3}", "CCCOCC", "  o", 0, OrganicAcids),
    [PropylEthanoate] = M("Propan-1-yl ethanoate", "C_{5}H_{10}O_{2}", "CH_{3}C(=O)O(CH_{2})_{2}CH_{3}", "CCOCCC", " o", 0, OrganicAcids),
    [ButylEthanoate] = M("Butan-1-yl ethanoate", "C_{6}H_{12}O_{2}", "CH_{3}C(=O)O(CH_{2})_{3}CH_{3}", "CCOCCCC", " o", 0, OrganicAcids),

    [Ethanediol] = M("Ethane-1,2-diol", "C_{2}H_{6}O_{2}", "HOCH_{2}CH_{2}OH", "HOCCOH", "", 0, OrganicCondensation),
    [Propanediol] = M("Propane-1,3-diol", "C_{3}H_{8}O_{2}", "HO(CH_{2})_{3}OH", "HOCCCOH", "", 0, OrganicCondensation),
    [Butanediol] = M("Butane-1,4-diol", "C_{4}H_{10}O_{2}", "HO(CH_{2})_{4}OH", "HOCCCCOH", "", 0, OrganicCondensation),
    [Pentanediol] = M("Pentane-1,5-diol", "C_{5}H_{12}O_{2}", "HO(CH_{2})_{5}OH", "HOCCCCCOH", "", 0, OrganicCondensation),
    [Hexanediol] = M("Hexane-1,6-diol", "C_{6}H_{14}O_{2}", "HO(CH_{2})_{6}OH", "HOCCCCCCOH", "", 0, OrganicCondensation),

    [Ethanedioic] = M("Ethanedioic acid", "C_{2}H_{2}O_{4}", "HOOC-C(=O)OH", "HOCCOH", "  oo", 0, OrganicCondensation),
    [Propanedioic] = M("Propanedioic acid", "C_{3}H_{4}O_{4}", "HOOCCH_{2}COOH", "HOCCCOH", "  o o", 0, OrganicCondensation),
    [Butanedioic] = M("Butanedioic acid", "C_{4}H_{6}O_{4}", "HOOC(CH_{2})_{2}COOH", "HOCCCCOH", "  o  o", 0, OrganicCondensation),
    [Pentanedioic] = M("Pentanedioic acid", "C_{5}H_{8}O_{4}", "HOOC(CH_{2})_{3}COOH", "HOCCCCCOH", "  o   o", 0, OrganicCondensation),
    [Hexanedioic] = M("Hexanedioic acid", "C_{6}H_{10}O_{4}", "HOOC(CH_{2})_{4}COOH", "HOCCCCCCOH", "  o    o", 0, OrganicCondensation),

    [Water] = M("Water", "H_{2}O", "H-O-H", "HOH", "", 0, OrganicNoTopic),
    [Oxygen] = M("Oxygen", "O_{2}", "O=O", "OO", "", "2", OrganicNoTopic),
    [CarbonDioxide] = M("Carbon dioxide", "CO_{2}", "O=C=O", "OCO", "", "22", OrganicNoTopic),
    [CarbonMonoxide] = M("Carbon monoxide", "CO", "", "CO", "", "3", OrganicNoTopic),
    [Bromine] = M("Bromine", "Br_{2}", "Br-Br", "BB", "", 0, OrganicNoTopic),
    [OxidisingOxygen] = M("Oxygen supplied by an oxidising agent", "[O]", "", "O", "", 0, OrganicNoTopic),
    [Glucose] = M("Glucose (open-chain form)", "C_{6}H_{12}O_{6}",
                  "O=CH[CH(OH)]_{4}CH_{2}OH", "CCCCCCOH", "oOOOO", 0, OrganicNoTopic),
    [FirstJoin] = M("One ester link", "C_{4}H_{6}O_{5}", "HOCH_{2}CH_{2}OC(=O)COOH",
                    "HOCCOCCOH", "     oo", 0, OrganicNoTopic),
    [SecondJoin] = M("Two ester links", "C_{6}H_{10}O_{6}", "",
                     "HOCCOCCOCCOH", "     oo", 0, OrganicNoTopic),
    [Polyester] = POLY("Polyester repeat unit", "[-OCH_{2}CH_{2}OC(=O)C(=O)-]_{n}",
                       "OCCOCC", "    oo", 1, 5),
    [TwoRepeats] = POLY("Two adjacent repeat units", "", "OCCOCCOCCOCC", "    oo    oo", 2, 5),
    [SecondPolyester] = POLY("Second polyester repeat unit", "[-O(CH_{2})_{3}OC(=O)(CH_{2})_{2}C(=O)-]_{n}",
                             "OCCCOCCCC", "     o  o", 1, 6),
    [Polyethene] = POLY("Poly(ethene) repeat unit", "[-CH_{2}CH_{2}-]_{n}", "CC", "", 1, 0),
    [Polypropene] = POLY("Poly(propene) repeat unit", "[-CH_{2}CH(CH_{3})-]_{n}", "CC", " C", 1, 0)
};

#define ST(label, molecule, note) {label, molecule, note, 0}
#define HIGHLIGHT(label, molecule, note, accent) {label, molecule, note, accent}
#define ESTER_STAGES(id, acid, alcohol, ester) \
    static const OrganicStage id[] = { \
        HIGHLIGHT("Reactant 1", acid, "The acid gives the second part of the ester name.", 2), \
        HIGHLIGHT("Reactant 2", alcohol, "The alcohol gives the first part of the ester name.", 1), \
        HIGHLIGHT("Product 1", ester, "Find the ester link: -C(=O)-O-.", 3), \
        ST("Product 2", Water, "The acid's OH and the alcohol's H form water.") \
    }

ESTER_STAGES(ethyl_ethanoate, Ethanoic, Ethanol, EthylEthanoate);
ESTER_STAGES(methyl_ethanoate, Ethanoic, Methanol, MethylEthanoate);
ESTER_STAGES(methyl_methanoate, Methanoic, Methanol, MethylMethanoate);
ESTER_STAGES(ethyl_methanoate, Methanoic, Ethanol, EthylMethanoate);
ESTER_STAGES(methyl_propanoate, Propanoic, Methanol, MethylPropanoate);
ESTER_STAGES(ethyl_propanoate, Propanoic, Ethanol, EthylPropanoate);
ESTER_STAGES(propyl_ethanoate, Ethanoic, Propan1ol, PropylEthanoate);
ESTER_STAGES(butyl_ethanoate, Ethanoic, Butan1ol, ButylEthanoate);

static const OrganicStage combustion[] = {
    ST("Reactant 1", Butan1ol, ""), ST("Reactant 2 (x6)", Oxygen, ""),
    ST("Product 1 (x4)", CarbonDioxide, ""), ST("Product 2 (x5)", Water, "")
};
static const OrganicStage incomplete[] = {
    ST("Reactant 1", Butan1ol, ""), ST("Reactant 2 (x4)", Oxygen, ""),
    ST("Product 1 (x4)", CarbonMonoxide, "CO has a triple bond."), ST("Product 2 (x5)", Water, "")
};
static const OrganicStage oxidation[] = {
    ST("Reactant 1", Ethanol, ""), ST("Reactant 2 (x2)", OxidisingOxygen, "[O] is shorthand for supplied oxygen."),
    HIGHLIGHT("Product 1", Ethanoic, "The end carbon is now part of -COOH.", 2), ST("Product 2", Water, "")
};
static const OrganicStage hydration[] = {
    ST("Reactant 1", Ethene, ""), ST("Reactant 2", Water, ""),
    HIGHLIGHT("Product", Ethanol, "H and OH add across the former C=C bond.", 1)
};
static const OrganicStage fermentation[] = {
    ST("Reactant", Glucose, ""), ST("Product 1 (x2)", Ethanol, ""), ST("Product 2 (x2)", CarbonDioxide, "")
};
static const OrganicStage bromination[] = {
    ST("Reactant 1", Ethene, ""), ST("Reactant 2", Bromine, ""),
    ST("Product", Dibromoethane, "Each former alkene carbon gains one Br.")
};
static const OrganicStage ethene_polymer[] = {
    ST("Monomer", Ethene, "Locate the C=C bond that will open."),
    ST("Product", Polyethene, "Bonds cross both brackets to adjacent units.")
};
static const OrganicStage propene_polymer[] = {
    ST("Monomer", Propene, "The methyl group remains attached."),
    ST("Product", Polypropene, "Restore C=C between the two backbone carbons to find the monomer.")
};
static const OrganicStage polyester[] = {
    HIGHLIGHT("Monomer 1", Ethanediol, "The two alcohol groups supply H at the joins.", 1),
    HIGHLIGHT("Monomer 2", Ethanedioic, "The two acid groups supply OH at the joins.", 2),
    HIGHLIGHT("Join 1 (+ H2O)", FirstJoin, "One ester link forms. The acid OH and alcohol H form water.", 3),
    ST("By-product per join", Water, "One water molecule forms for each ester link."),
    HIGHLIGHT("Join 2 (+ H2O)", SecondJoin, "The other acid end joins another diol. Two links have made two H2O.", 3),
    ST("Continuing chain", TwoRepeats, "Blue marks diol atoms. Red marks acid atoms. Each fragment repeats."),
    ST("Product repeat unit", Polyester, "Follow the ester link through the brackets. End groups are omitted.")
};
static const OrganicStage polyester_practice[] = {
    HIGHLIGHT("Monomer 1", Propanediol, "Locate both alcohol OH groups.", 1),
    HIGHLIGHT("Monomer 2", Butanedioic, "Count the two carbons inside the acid chain as well as both carbonyl carbons.", 2),
    ST("Product repeat unit", SecondPolyester, "To recover the monomers, split the ester links and restore OH and COOH."),
    ST("By-product per join", Water, "One water molecule leaves per link.")
};

#define R(name, left, right, rule, stages, topic, reversible, practice) \
    {name, left, right, rule, stages, (int)(sizeof(stages) / sizeof(*stages)), topic, reversible, practice}
#define ESTER(name, left, right, stages, practice) \
    R(name, left, right " + H_{2}O", "Acid + alcohol makes an ester and water.", stages, OrganicAcids, 1, practice)

enum { EsterReaction, CombustionReaction = 8, HydrationReaction = 11,
       AdditionReaction = 14, CondensationReaction = 16, ReactionCount = 18 };

const OrganicReaction organic_reactions[] = {
    ESTER("Making ethyl ethanoate", "CH_{3}COOH + CH_{3}CH_{2}OH", "CH_{3}COOCH_{2}CH_{3}", ethyl_ethanoate, 0),
    ESTER("Making methyl ethanoate", "CH_{3}COOH + CH_{3}OH", "CH_{3}COOCH_{3}", methyl_ethanoate, 1),
    ESTER("Making methyl methanoate", "HCOOH + CH_{3}OH", "HCOOCH_{3}", methyl_methanoate, 1),
    ESTER("Making ethyl methanoate", "HCOOH + CH_{3}CH_{2}OH", "HCOOCH_{2}CH_{3}", ethyl_methanoate, 1),
    ESTER("Making methyl propanoate", "CH_{3}CH_{2}COOH + CH_{3}OH", "CH_{3}CH_{2}COOCH_{3}", methyl_propanoate, 1),
    ESTER("Making ethyl propanoate", "CH_{3}CH_{2}COOH + CH_{3}CH_{2}OH", "CH_{3}CH_{2}COOCH_{2}CH_{3}", ethyl_propanoate, 1),
    ESTER("Making propan-1-yl ethanoate", "CH_{3}COOH + CH_{3}(CH_{2})_{2}OH", "CH_{3}COO(CH_{2})_{2}CH_{3}", propyl_ethanoate, 1),
    ESTER("Making butan-1-yl ethanoate", "CH_{3}COOH + CH_{3}(CH_{2})_{3}OH", "CH_{3}COO(CH_{2})_{3}CH_{3}", butyl_ethanoate, 1),
    R("Complete combustion of butan-1-ol", "C_{4}H_{10}O + 6O_{2}", "4CO_{2} + 5H_{2}O",
      "Complete burning makes carbon dioxide and water.", combustion, OrganicAlcohols, 0, 0),
    R("Incomplete combustion of butan-1-ol", "C_{4}H_{10}O + 4O_{2}", "4CO + 5H_{2}O",
      "This model shows only CO as the carbon product. Burning can give a mixture.", incomplete, OrganicAlcohols, 0, 0),
    R("Oxidation of ethanol", "CH_{3}CH_{2}OH + 2[O]", "CH_{3}COOH + H_{2}O",
      "Ethanol is oxidised to ethanoic acid.", oxidation, OrganicAlcohols, 0, 0),
    [HydrationReaction] = R("Hydration of ethene", "CH_{2}=CH_{2} + H_{2}O", "CH_{3}CH_{2}OH",
      "Adding steam across the double bond forms ethanol.", hydration, OrganicAlkeneReactions, 0, 0),
    R("Glucose fermentation", "C_{6}H_{12}O_{6}", "2CH_{3}CH_{2}OH + 2CO_{2}",
      "Yeast converts glucose into ethanol and carbon dioxide.", fermentation, OrganicAlcohols, 0, 0),
    R("Bromine addition to ethene", "CH_{2}=CH_{2} + Br_{2}", "BrCH_{2}CH_{2}Br",
      "Addition changes the C=C into a C-C single bond.", bromination, OrganicAlkeneReactions, 0, 0),
    R("Poly(ethene) from ethene", "n CH_{2}=CH_{2}", "[-CH_{2}CH_{2}-]_{n}",
      "All monomer atoms stay in the polymer. No water is released.", ethene_polymer, OrganicAddition, 0, 0),
    R("Poly(propene) from propene", "n CH_{2}=CHCH_{3}", "[-CH_{2}CH(CH_{3})-]_{n}",
      "Keep the methyl group on its original carbon.", propene_polymer, OrganicAddition, 0, 0),
    R("Polyester from ethane-1,2-diol", "n HOCH_{2}CH_{2}OH + n HOOCCOOH",
      "[-OCH_{2}CH_{2}OC(=O)C(=O)-]_{n} + 2n H_{2}O",
      "Idealised repeat-unit equation. An open chain has 2n-1 links and retains end groups.", polyester, OrganicCondensation, 0, 0),
    R("Polyester from propane-1,3-diol", "n HO(CH_{2})_{3}OH + n HOOC(CH_{2})_{2}COOH",
      "[-O(CH_{2})_{3}OC(=O)(CH_{2})_{2}C(=O)-]_{n} + 2n H_{2}O",
      "Idealised equation. Try finding both monomers from the repeat unit.", polyester_practice, OrganicCondensation, 0, 0)
};

#define FAMILY(name, start, end) {name, start, (end) - (start)}
#define REACTIONS(name, start, end) {name, OrganicReactionFirst + (start), (end) - (start)}
const OrganicFamily organic_families[] = {
    FAMILY("Alkanes", Methane, Ethene),
    FAMILY("Alkenes and addition products", Ethene, Methanol),
    FAMILY("Alcohols", Methanol, Methanoic),
    FAMILY("Carboxylic acids", Methanoic, EthylEthanoate),
    FAMILY("Esters", EthylEthanoate, Ethanediol),
    FAMILY("Diols (higher only)", Ethanediol, Ethanedioic),
    FAMILY("Dicarboxylic acids (higher only)", Ethanedioic, Water),
    REACTIONS("Esterification equations", EsterReaction, CombustionReaction),
    REACTIONS("Other organic equations", CombustionReaction, AdditionReaction),
    REACTIONS("Addition polymer repeat units", AdditionReaction, CondensationReaction),
    REACTIONS("Polyester repeat units (higher only)", CondensationReaction, ReactionCount)
};

const int organic_family_count = sizeof(organic_families) / sizeof(*organic_families);

OrganicTopic organic_entry_topic(int entry) {
    return entry < OrganicReactionFirst ? organic_molecules[entry].topic :
           organic_reactions[entry - OrganicReactionFirst].topic;
}

const char *organic_entry_name(int entry) {
    return entry < OrganicReactionFirst ? organic_molecules[entry].name :
           organic_reactions[entry - OrganicReactionFirst].name;
}

int organic_extra_ester(int entry) {
    return entry > EthylEthanoate && entry <= ButylEthanoate;
}

int organic_topic_entry(OrganicTopic topic, int row) {
    switch (topic) {
        case OrganicCracking: return row == 0 ? Ethene : -1;
        case OrganicBurning: return row == 0 ? Propane : -1;
        case OrganicWeakAcid: return row == 0 ? Ethanoic : -1;
        default: break;
    }
    for (int f = 0; f < organic_family_count; f++) {
        const OrganicFamily *family = &organic_families[f];
        for (int entry = family->first; entry < family->first + family->count; entry++) {
            bool hydration_in_alcohols = entry == OrganicReactionFirst + HydrationReaction &&
                                        topic == OrganicAlcohols;
            bool show_ethene = entry == Ethene &&
                               (topic == OrganicAlkeneReactions || topic == OrganicAddition);
            bool compare_addition = topic == OrganicCondensation &&
                                    entry >= OrganicReactionFirst + AdditionReaction &&
                                    entry < OrganicReactionFirst + CondensationReaction;
            if ((organic_entry_topic(entry) == topic || hydration_in_alcohols ||
                 show_ethene || compare_addition) && row-- == 0)
                return entry;
        }
    }
    return -1;
}
