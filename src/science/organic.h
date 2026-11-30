#ifndef NUMAI_ORGANIC_H
#define NUMAI_ORGANIC_H

typedef enum {
    OrganicNoTopic, OrganicAlkanes, OrganicAlkenes, OrganicAlkeneReactions,
    OrganicAlcohols, OrganicAcids, OrganicAddition, OrganicCondensation,
    OrganicCracking, OrganicBurning, OrganicWeakAcid, OrganicTopicCount
} OrganicTopic;

typedef struct {
    const char *name;
    const char *formula;
    const char *condensed;
    const char *chain;
    const char *above; /* One position per atom: o = carbonyl, O = OH, C = methyl. */
    const char *bonds; /* Optional bond orders, left to right. */
    unsigned char ends; /* 1 = bracketed repeat unit, 2 = extended polymer chain. */
    unsigned char acid_start; /* First atom of the diacid-derived fragment, one-based. */
    OrganicTopic topic;
} OrganicMolecule;

typedef struct {
    const char *label;
    int molecule;
    const char *note;
    unsigned char accent; /* Functional groups of the reactant to highlight. */
} OrganicStage;

typedef struct {
    const char *name;
    const char *reactants;
    const char *products;
    const char *rule;
    const OrganicStage *stages;
    int stage_count;
    OrganicTopic topic;
    int reversible, practice;
} OrganicReaction;

typedef struct {
    const char *name;
    int first, count;
} OrganicFamily;

enum {
    OrganicButane = 3, OrganicMethylpropane = 4, OrganicIsomerComparison = -1,
    OrganicReactionFirst = 100
};

extern const OrganicMolecule organic_molecules[];
extern const OrganicReaction organic_reactions[];
extern const OrganicFamily organic_families[];
extern const int organic_family_count;
extern const char *const organic_topic_titles[];
extern const char *const organic_topic_sections[];

OrganicTopic organic_entry_topic(int entry);
const char *organic_entry_name(int entry);
int organic_extra_ester(int entry);
int organic_topic_entry(OrganicTopic topic, int row);

#endif
