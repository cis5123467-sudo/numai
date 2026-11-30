enum { OrganicDiagramHeight = 140, OrganicOverviewHeight = 150 };
static const eadk_color_t EsterGreen = 0x342a;

static void organic_atom(int x, int y, char symbol, eadk_color_t ink, eadk_color_t paper) {
    char label[] = {symbol, 0};
    if (symbol == 'B') draw_text(x - 7, y - 7, "Br", ink, paper, true);
    else draw_text(x - 3, y - 7, label, ink, paper, true);
}

static void organic_horizontal(int left, int right, int y, int order, eadk_color_t ink) {
    for (int line = 0; line < order; line++)
        rectangle(left + 7, y + 3 * line - 3 * (order - 1) / 2, right - left - 14, 1, ink);
}

static void organic_vertical(int x, int top, int bottom, int order, eadk_color_t ink) {
    for (int line = 0; line < order; line++)
        rectangle(x + 4 * line - 2 * (order - 1), top + 7, 1, bottom - top - 14, ink);
}

static char organic_branch(const OrganicMolecule *molecule, int atom) {
    int count = (int)strlen(molecule->above);
    return atom >= 0 && atom < count ? molecule->above[atom] : ' ';
}

static int organic_bond(const OrganicMolecule *molecule, int atom) {
    if (atom < 0 || atom + 1 >= (int)strlen(molecule->chain)) return molecule->ends ? 1 : 0;
    if (molecule->bonds && atom < (int)strlen(molecule->bonds)) return molecule->bonds[atom] - '0';
    return 1;
}

static bool organic_accent(const OrganicMolecule *molecule, int atom, int accent) {
    const char *chain = molecule->chain;
    int last = (int)strlen(chain) - 1;
    char symbol = chain[atom];
    if (accent == 1)
        return ((symbol == 'O' || symbol == 'H') &&
                ((atom < 2 && chain[0] == 'H') || (atom > last - 2 && chain[last] == 'H'))) ||
               organic_branch(molecule, atom) == 'O';
    if (accent == 2 || accent == 3) {
        if (organic_branch(molecule, atom) == 'o') return true;
        if (symbol == 'O')
            return organic_branch(molecule, atom - 1) == 'o' || organic_branch(molecule, atom + 1) == 'o';
        if (accent == 2 && symbol == 'H') {
            int carbon = atom == 0 ? 2 : atom - 2;
            return organic_branch(molecule, carbon) == 'o';
        }
    }
    return false;
}

static eadk_color_t organic_colour(const OrganicMolecule *molecule, int atom, int accent) {
    if (organic_accent(molecule, atom, accent))
        return accent == 1 ? Blue : accent == 2 ? PlotRed : EsterGreen;
    if (molecule->acid_start) {
        int fragment = molecule->ends == 2 ? atom % 6 : atom;
        return fragment + 1 < molecule->acid_start ? Blue : PlotRed;
    }
    return Ink;
}

static void draw_organic_structure(const OrganicMolecule *molecule, int centre, int top,
                                   bool compact, eadk_color_t paper, int accent) {
    int count = (int)strlen(molecule->chain);
    int spacing = compact ? 28 : 41;
    if (count > 1 && (count - 1) * spacing > 258) spacing = 258 / (count - 1);
    int start = centre - (count - 1) * spacing / 2;
    int end = start + (count - 1) * spacing;
    int y = top + 78, gap = 22;

    if (molecule->ends) {
        int left = start - 16, right = end + 16;
        rectangle(start - 24, y, 17, 1, EsterGreen);
        rectangle(end + 7, y, 17, 1, EsterGreen);
        if (molecule->ends == 1) {
            for (int i = 0; i < 2; i++) {
                int x = i ? right : left;
                rectangle(x, y - 52, 1, 82, Ink);
                rectangle(x - (i ? 5 : 0), y - 52, 6, 1, Ink);
                rectangle(x - (i ? 5 : 0), y + 29, 6, 1, Ink);
            }
            draw_text(right + 4, y + 25, "n", Ink, paper, true);
        }
    }

    for (int i = 0; i < count; i++) {
        int x = start + i * spacing;
        char symbol = molecule->chain[i], branch = organic_branch(molecule, i);
        int left = organic_bond(molecule, i - 1), right = organic_bond(molecule, i);
        eadk_color_t ink = organic_colour(molecule, i, accent);
        if (i + 1 < count) {
            eadk_color_t next = organic_colour(molecule, i + 1, accent);
            eadk_color_t bond = ink == next ? ink : EsterGreen;
            if (ink == Ink || next == Ink) bond = Ink;
            organic_horizontal(x, x + spacing, y, right, bond);
        }
        organic_atom(x, y, symbol, ink, paper);
        /* CO is shown with a triple bond and has no attached hydrogen. */
        if (symbol != 'C' || left == 3 || right == 3) continue;

        int hydrogen = 4 - left - right;
        if (branch != ' ') {
            int branch_y = y - (branch == 'o' ? 26 : 32);
            organic_vertical(x, branch_y, y, branch == 'o' ? 2 : 1, ink);
            organic_atom(x, branch_y, branch == 'o' ? 'O' : branch, ink, paper);
            hydrogen -= branch == 'o' ? 2 : 1;
            if (branch == 'C' || branch == 'O') {
                organic_vertical(x, branch_y - 18, branch_y, 1, ink);
                organic_atom(x, branch_y - 18, 'H', ink, paper);
            }
            if (branch == 'C') {
                organic_horizontal(x - 18, x, branch_y, 1, ink);
                organic_horizontal(x, x + 18, branch_y, 1, ink);
                organic_atom(x - 18, branch_y, 'H', ink, paper);
                organic_atom(x + 18, branch_y, 'H', ink, paper);
            }
        } else if (hydrogen > 0) {
            organic_vertical(x, y - gap, y, 1, ink);
            organic_atom(x, y - gap, 'H', ink, paper);
            hydrogen--;
        }
        if (hydrogen > 0) {
            organic_vertical(x, y, y + gap, 1, ink);
            organic_atom(x, y + gap, 'H', ink, paper);
            hydrogen--;
        }
        if (hydrogen > 0 && i == 0) {
            organic_horizontal(x - gap, x, y, 1, ink);
            organic_atom(x - gap, y, 'H', ink, paper);
            hydrogen--;
        }
        if (hydrogen > 0 && i == count - 1) {
            organic_horizontal(x, x + gap, y, 1, ink);
            organic_atom(x + gap, y, 'H', ink, paper);
        }
    }
}

static void organic_math(const char *formula, int y, eadk_color_t paper) {
    MathCanvas canvas = {math_text, rectangle, Ink, paper};
    MathBox box = measure_math(formula, 292);
    paint_math(formula, 292, (320 - box.width) / 2, y, &canvas);
}

static void draw_organic_diagram(const OrganicMolecule *molecule, int top, eadk_color_t paper, int accent) {
    clipped(11, top + 1, molecule->name, TEXT_WIDTH, Blue, paper);
    draw_organic_structure(molecule, 160, top, false, paper, accent);
    if (*molecule->formula && *molecule->condensed) {
        char label[90];
        snprintf(label, sizeof(label), "%s   |   %s", molecule->formula, molecule->condensed);
        organic_math(label, top + 124, paper);
    } else if (*molecule->formula || *molecule->condensed) {
        organic_math(*molecule->formula ? molecule->formula : molecule->condensed, top + 124, paper);
    }
}

static void draw_organic_comparison(int top) {
    const OrganicMolecule *butane = &organic_molecules[OrganicButane];
    const OrganicMolecule *methylpropane = &organic_molecules[OrganicMethylpropane];
    draw_text(11, top + 2, butane->name, Blue, White, true);
    draw_text(168, top + 2, methylpropane->name, Blue, White, true);
    rectangle(159, top + 19, 1, OrganicDiagramHeight - 25, Line);
    draw_organic_structure(butane, 80, top, true, White, 0);
    draw_organic_structure(methylpropane, 240, top, true, White, 0);
}

static void organic_caption(const char *text, int y, eadk_color_t ink) {
    while (*text && y < FOOTER - 13) {
        int length = (int)strlen(text);
        if (length > TEXT_WIDTH) {
            length = TEXT_WIDTH;
            while (length > 0 && text[length] != ' ') length--;
            if (length == 0) length = TEXT_WIDTH;
        }
        char line[TEXT_WIDTH + 1];
        snprintf(line, sizeof(line), "%.*s", length, text);
        string_at(11, y, line, ink, White);
        text += length;
        while (*text == ' ') text++;
        y += 14;
    }
}

static void draw_organic_reaction(const OrganicReaction *reaction, int stage, int top) {
    if (!stage) {
        clipped(11, top + 2, reaction->name, TEXT_WIDTH, Blue, White);
        if (reaction->practice) string_at(11, top + 17, "Extra practice", Grey, White);
        organic_math(reaction->reactants, top + 41, White);
        rectangle(150, top + 61, 20, 1, Blue);
        for (int i = 0; i <= 3; i++) rectangle(169 - i, top + 61 - i, 1, 1, Blue);
        if (reaction->reversible) {
            rectangle(150, top + 65, 20, 1, Blue);
            for (int i = 0; i <= 3; i++) rectangle(150 + i, top + 65 + i, 1, 1, Blue);
        } else {
            for (int i = 1; i <= 3; i++) rectangle(169 - i, top + 61 + i, 1, 1, Blue);
        }
        organic_math(reaction->products, top + 84, White);
        organic_caption(reaction->rule, top + 102, Ink);
        return;
    }
    const OrganicStage *part = &reaction->stages[stage - 1];
    string_at(11, top + 1, part->label, Grey, White);
    draw_organic_diagram(&organic_molecules[part->molecule], top + 15, White, part->accent);
    organic_caption(part->note, top + 150, Ink);
}

static int selected_organic_entry(void) {
    if (page == OrganicTopicDetail) return organic_topic_entry(organic_course_topic, organic_topic_choice.row);
    return organic_families[organic_family.row].first + organic_choice.row;
}

static void draw_organic_detail(void) {
    int entry = selected_organic_entry();
    bool topic_mode = page == OrganicTopicDetail;
    if (entry >= OrganicReactionFirst) {
        const OrganicReaction *reaction = &organic_reactions[entry - OrganicReactionFirst];
        int organic_stage = topic_mode ? organic_topic_stage : organic_reference_stage;
        char progress[24];
        snprintf(progress, sizeof(progress), "%d/%d", organic_stage + 1, reaction->stage_count + 1);
        header(reaction->topic == OrganicCondensation ? "Polyester (higher only)" : "Displayed equation",
               progress, false);
        draw_organic_reaction(reaction, organic_stage, 27);
        if (!organic_stage) string_at(11, 202, "RIGHT: view full structures", Blue, White);
        footer(topic_mode ? "LEFT/RIGHT: steps   TOOLBOX: notes   BACK" :
                            "LEFT/RIGHT: steps   TOOLBOX: topic   BACK");
        return;
    }
    const OrganicMolecule *molecule = &organic_molecules[entry];
    header("Displayed formula", NULL, false);
    draw_organic_diagram(molecule, 28, White, 0);
    if (molecule->topic == OrganicCondensation) {
        string_at(11, 177, "Separate Chemistry (higher only)", Grey, White);
        bool diacid = organic_branch(molecule, 2) == 'o';
        string_at(11, 191, diacid ? "Two carboxylic acid groups (-COOH)" :
                                   "Two alcohol groups (-OH)", Ink, White);
        organic_math(diacid ? "HOOC(CH_{2})_{n-2}COOH  |  C_{n}H_{2n-2}O_{4}" :
                             "HO(CH_{2})_{n}OH  |  C_{n}H_{2n+2}O_{2}", 215, White);
    } else if (organic_extra_ester(entry)) {
        string_at(11, 177, "Extra practice", Grey, White);
        string_at(11, 195, "Find the ester link: -C(=O)-O-.", Ink, White);
    } else if (entry == OrganicButane || entry == OrganicMethylpropane) {
        organic_caption("Butane and methylpropane share a formula and have different structures.", 177, Ink);
    }
    footer("OK / TOOLBOX: topic notes   BACK");
}
