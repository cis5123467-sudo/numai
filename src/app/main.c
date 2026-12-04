#include "eadk.h"
#include "courses/topics.h"
#include "science/physics.h"
#include "science/organic.h"
#include "science/units.h"
#include "calculation/solvers.h"
#include "ui/mathview.h"
#include "platform/scriptstore.h"

#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "assets/ascii_font.inc"

const char eadk_app_name[] __attribute__((section(".rodata.eadk_app_name"))) = "NumAI\0NAIVER1:" NUMAI_VERSION;
const uint32_t eadk_api_level __attribute__((section(".rodata.eadk_api_level"))) = 0;

#include "ui/theme.inc"
static const char higher_label[] = "(higher only)";
static const char physics_sheet_title[] = "AQA GCSE Physics equation sheet";
static const char chemistry_sheet_title[] = "AQA GCSE Chemistry equation sheet";

enum { CHAR_WIDTH = 7, CHAR_HEIGHT = 14, TEXT_WIDTH = 43, FOOTER = 226,
       HEADER_HEIGHT = 18, HEADER_TEXT_Y = (HEADER_HEIGHT - CHAR_HEIGHT) / 2,
       HISTORY_LIMIT = 5, WRAP_LIMIT = 240, FAVOURITE_LIMIT = 48, SESSION_LIMIT = 4, SESSION_NAME_SIZE = 24,
       CALCULATION_LIMIT = 12, EXTRA_LIMIT = 8 };

typedef enum { Prompt, Toolbox, Chapters, Topics, TopicMenu, Examples, Form, Reading,
               Result, CasMenu, History, Settings, Shortcuts, PhysicsList, PhysicsDetail,
               PhysicsSubjects, PhysicsForm, ScienceResult,
               UnitGroups, UnitFrom, UnitTo, UnitValue, UnitResult, Favourites,
               ToolForm, ToolOutput, DecimalPlaces, CalcHistory, CalcExtras,
               GeneralMenu, EquationFavourites, SessionName, SessionList, About, HistoryResult, Search, RelatedEquations,
               OrganicFamilies, OrganicList, OrganicDetail, OrganicTopicList, OrganicTopicDetail,
               PascalBounds, PascalDiagram, FunctionGroups, FunctionItems } Page;
typedef enum { CoursePins, PhysicsPins, ChemistryPins } FavouriteGroup;
typedef enum { MenuCourses, MenuEquations, MenuNewSession, MenuOpenSession,
               MenuHistory, MenuShortcuts, MenuPreferences, MenuAbout, GeneralCount } GeneralItem;
enum { CasFavourites, CasPhysics, CasChemistry, CasOrganic, CasUnits, CasRearrange, CasOperationStart,
       CasTrig = CasOperationStart + OperationCount - 1, CasTriangle, CasSearch, CasPascal, CasFunctionToolbox, CasCount };
static const char *const general_items[GeneralCount] = {
    "Courses", "Equations and CAS", "New Session", "Open Session",
    "History", "Keyboard Shortcuts", "Preferences", "About"
};
typedef struct { int row, first; } Selection;
#include "ui/function_toolbox.inc"
static Selection function_group, function_item;
typedef struct {
    char text[EXPRESSION_SIZE];
    int cursor, anchor;
} Field;
typedef enum { ReuseNone, ReuseCas, ReuseTopic, ReuseScience, ReuseExtra, ReuseUnit } ReuseKind;
typedef struct {
    ReuseKind kind;
    int id, subject, course, chapter, topic, count;
    bool degrees;
    char inputs[SCIENCE_VARIABLES][EXPRESSION_SIZE];
} ReuseData;
typedef struct {
    ReuseData reuse;
    char question[EXPRESSION_SIZE];
    Operation operation;
    char title[TEXT_WIDTH + 1];
    Solution solution;
} HistoryEntry;
typedef struct {
    int length;
    bool highlight;
    bool higher;
    const char *source;
} WrappedLine;
typedef enum { TrigSolver, TriangleSolver, PhysicsRearrange, ExtraToolCount } ExtraTool;
typedef struct { int course, chapter, row; bool equation, chemistry; } Favourite;
typedef struct { char input[EXPRESSION_SIZE]; CalculationValue result; } CalcEntry;
typedef struct { const char *label; char text[EXPRESSION_SIZE], reuse[EXPRESSION_SIZE]; } ExtraResult;
static const char *const extra_tool_names[] = {"Trigonometric equation solver", "Triangle solver",
                                                "Physics formula rearranger"};

static Page page, form_parent, result_parent, reading_parent;
static Page general_parent, toolbox_parent, cas_parent, favourite_parent;
static Page topics_parent = Chapters;
static bool general_active;
static Page equation_parent = PhysicsList, tool_parent = CasMenu;
static Page search_parent, related_parent;
static bool equation_from_related;
static Selection search_selection, related_selection;
static Field search_query;
typedef struct { int course, chapter, row; bool equation, chemistry; } SearchMatch;
enum { SEARCH_LIMIT = 64 };
static SearchMatch search_matches[SEARCH_LIMIT], related_matches[SEARCH_LIMIT];
static int search_count, search_total, related_count;
static bool equation_search;
static Selection general_selection, equation_favourite_selection, session_selection, course_list_selection;
static Selection course_selection, chapter_selection, topic_selection, topic_action, cas_selection, settings_selection;
static Selection history_selection, example_selection, physics_selection, physics_subject;
static Selection unit_group, unit_from, unit_to;
static Selection organic_family, organic_choice, organic_topic_choice;
static OrganicTopic organic_course_topic;
static int organic_reference_stage, organic_topic_stage;

static Selection favourite_selection, decimal_selection, physics_list_selection;
static FavouriteGroup favourite_group;
static Field physics_fields[SCIENCE_VARIABLES], unit_input;
static int physics_focus, physics_first, physics_offset, science_result_offset;
static bool chemistry_sheet, unit_input_error, unit_copied;
static bool physics_answer_ok;
static char physics_notes[SCIENCE_REFERENCE_SIZE], unit_expression[112], unit_work[112], unit_number[32];
static ScienceWorking science_work;
static Field prompt, forms[6], session_name;
static const char *form_labels[6];
static int field_count, active_field, form_first, read_offset, read_length, shortcuts_offset;
static const Topic *form_topic;
static Operation form_operation, result_operation;
static ExtraTool extra_tool;
static Solution tool_solution;
static int tool_first, tool_offset;
static Favourite favourites[FAVOURITE_LIMIT];
static int favourite_count;
static bool favourite_origin;
static const char *pin_notice, *session_error;
static CalcEntry calculations[CALCULATION_LIMIT];
static ExtraResult extra_results[EXTRA_LIMIT];
static int calc_count, calc_row, calc_first, calc_column, extras_count, extras_row;
static HistoryEntry history[HISTORY_LIMIT];
static Solution solution;
static int history_count, history_offset;
static bool has_result, degrees = true, decimal, show_steps = true, shift;
static int decimal_places = 5;
static enum { AlphaOff, AlphaOnce, AlphaLocked } alpha;
static char clipboard[EXPRESSION_SIZE];
static char ans[EXPRESSION_SIZE], result_question[EXPRESSION_SIZE];
static const char *read_content, *read_title;
static const char *related_read_content, *related_read_title;
static Page related_reading_parent;
static SearchMatch related_topic;
static int related_read_offset;
static WrappedLine wrapped[WRAP_LIMIT];
typedef struct {
    CalcEntry calculations[CALCULATION_LIMIT];
    HistoryEntry history[HISTORY_LIMIT];
    CasVariables variables;
    char ans[EXPRESSION_SIZE];
    int calc_count, history_count, preferences, decimal_places;
    unsigned sequence;
} Session;
static char session_names[SESSION_LIMIT][SESSION_NAME_SIZE];
static bool session_exists[SESSION_LIMIT];
static int session_count, active_session;

static void restore_session(const Session *next) {
    memcpy(calculations, next->calculations, sizeof(calculations));
    memcpy(history, next->history, sizeof(history));
    memcpy(ans, next->ans, sizeof(ans));
    cas_set_variables(&next->variables);
    calc_count = next->calc_count;
    history_count = next->history_count;
    calc_first = 0;
    has_result = false;
    prompt = (Field){0};
    page = Prompt;
}

static bool valid_reuse(const ReuseData *reuse);

#include "sessions.inc"

static void rectangle(int x, int y, int width, int height, eadk_color_t colour) {
    if (width <= 0 || height <= 0) return;
    eadk_display_push_rect_uniform((eadk_rect_t){x, y, width, height}, colour);
}

static const uint8_t *font_glyph(unsigned char ch) {
    if (ch == MathLiteralSlash) ch = '/';
    if (ch >= MathMultiply && ch <= MathApprox) return glyphs[95+ch-MathMultiply];
    if (ch < ' ' || ch > '~') ch = '?';
    return glyphs[ch-' '];
}

static unsigned blend_channel(unsigned ink, unsigned paper, unsigned bits, unsigned alpha) {
    unsigned padding = 8 - bits;
    ink = (ink << padding) | (ink >> (bits - padding));
    paper = (paper << padding) | (paper >> (bits - padding));
    return (ink * alpha + paper * (256 - alpha)) >> (8 + padding);
}

static eadk_color_t blend_colour(eadk_color_t ink, eadk_color_t paper, unsigned alpha) {
    unsigned red = blend_channel(ink >> 11, paper >> 11, 5, alpha);
    unsigned green = blend_channel((ink >> 5) & 63, (paper >> 5) & 63, 6, alpha);
    unsigned blue = blend_channel(ink & 31, paper & 31, 5, alpha);
    return (red << 11) | (green << 5) | blue;
}

static void math_parenthesis(int x, int y, int width, int height, bool right,
                             uint16_t ink, uint16_t paper) {
    enum { MAX_WIDTH = 7, MAX_HEIGHT = 68, SUBPIXELS = 8 };
    if (x < 0 || y < 0 || width > MAX_WIDTH || height < 2 || height > MAX_HEIGHT ||
        x+width > EADK_SCREEN_WIDTH || y+height > EADK_SCREEN_HEIGHT) return;
    eadk_color_t pixels[MAX_WIDTH * MAX_HEIGHT];
    int cap = height / 2 < 7 ? height / 2 : 7;
    for (int row = 0; row < height; row++) {
        int edge = row < height-1-row ? row : height-1-row;
        int curve = edge < cap ? cap-edge : 0;
        // Rounded caps join a straight stem. Fractional coverage keeps the curve smooth.
        int start = SUBPIXELS + (width-3)*SUBPIXELS*curve*curve/(cap*cap);
        int end = start + 12;
        for (int col = 0; col < width; col++) {
            int left = col*SUBPIXELS, low = start > left ? start : left;
            int high = end < left+SUBPIXELS ? end : left+SUBPIXELS;
            int coverage = high-low;
            pixels[row*width + (right ? width-1-col : col)] = coverage <= 0 ? paper :
                coverage == SUBPIXELS ? ink : blend_colour(ink,paper,coverage*256/SUBPIXELS);
        }
    }
    eadk_display_push_rect((eadk_rect_t){x,y,width,height},pixels);
}

// Use the EADK display syscall directly. Firmware text drawing requires
// a separate userland trampoline supplied by the app installer.
static void draw_text(int x, int y, const char *text, eadk_color_t ink,
                      eadk_color_t paper, bool bold) {
    enum { GLYPHS_PER_TILE = 8, TILE_WIDTH = GLYPHS_PER_TILE * CHAR_WIDTH };
    if (x < 0 || x >= EADK_SCREEN_WIDTH || y < 0 || y + CHAR_HEIGHT > EADK_SCREEN_HEIGHT) return;
    int remaining = (EADK_SCREEN_WIDTH - x) / CHAR_WIDTH;
    if (!remaining || !*text) return;
    eadk_color_t pixels[TILE_WIDTH * CHAR_HEIGHT];
    eadk_color_t palette[16];
    palette[0] = paper;
    palette[15] = ink;
    for (unsigned i = 1; i < 15; i++) palette[i] = blend_colour(ink, paper, 17 * i);
    while (remaining && *text) {
        int count = 0;
        while (count < GLYPHS_PER_TILE && count < remaining && text[count]) count++;
        int width = count * CHAR_WIDTH;
        for (int i = 0; i < count; i++) {
            const uint8_t *glyph = font_glyph((unsigned char)text[i]);
            for (int row = 0; row < CHAR_HEIGHT; row++) {
                eadk_color_t *cell = pixels + row * width + i * CHAR_WIDTH;
                unsigned previous = 0;
                for (int col = 0; col < CHAR_WIDTH; col++) {
                    int index = row * CHAR_WIDTH + col;
                    unsigned coverage = (glyph[index / 2] >> (index % 2 ? 0 : 4)) & 15;
                    unsigned weight = bold ? (2 * previous) / 3 : 0;
                    cell[col] = palette[coverage > weight ? coverage : weight];
                    previous = coverage;
                }
            }
        }
        eadk_display_push_rect((eadk_rect_t){x, y, width, CHAR_HEIGHT}, pixels);
        x += width;
        text += count;
        remaining -= count;
    }
}

static void string_at(int x, int y, const char *text, eadk_color_t ink, eadk_color_t paper) {
    bool science = page == Reading && y >= 25 && y < FOOTER && course_selection.row >= 0 &&
                   course_selection.row < course_count && !strncmp(courses[course_selection.row].code, "846", 3);
    if (!science) { draw_text(x, y, text, ink, paper, false); return; }
    static const char *const terms[] = {
        "photosynthesis", "respiration", "diffusion", "osmosis", "active transport", "nucleus",
        "mitochondria", "ribosomes", "enzymes", "antibodies", "antigens", "chromosomes", "alleles",
        "genotype", "phenotype", "negative feedback", "energy", "current", "potential difference",
        "resistance", "resultant", "velocity", "acceleration", "frequency", "wavelength",
        "irradiation", "contamination", "isotopes", "protons", "neutrons", "electrons",
        "oxidation", "reduction", "activation energy", "equilibrium", "moles", "catalyst",
        "exothermic", "endothermic", "independent variable", "dependent variable",
        "systematic", "random", "concentration", "Key ideas", "Understand the mechanism",
        "Apply your understanding", "Related equations", "Related formulas", "water",
        "membrane", "partially permeable", "concentration gradient", "turgid", "flaccid",
        "plasmids", "DNA", "chloroplasts", "mitosis", "meiosis", "stem cells",
        "pathogens", "vaccination", "antibiotics", "natural selection", "haemoglobin",
        "platelets", "glucose", "insulin", "glucagon", "thyroxine", "adrenaline",
        "receptors", "effectors", "synapses", "neurones", "habitat", "biodiversity",
        "mass", "charge", "force", "momentum", "density", "pressure", "half-life",
        "magnetic field", "induction", "infrared", "redshift", "ionic", "covalent",
        "delocalised", "ions", "electrolysis", "oxidation", "reduction", "precipitate",
        "chromatography", "functional group", "hydrocarbons", "polymers", "yield",
        "cathode", "anode", "electrolysis", "salt", "hydrogen", "oxygen", "carbon dioxide",
        "reactivity", "displacement", "neutralisation", "alkali", "base", "acid",
        "OIL RIG", "ionises", "concordant", "titration", "filtrate", "crystals",
        "cryolite", "halide", "higher only", "Key Ideas", "Oxidation Is Loss", "Reduction Is Gain",
        "energy", "kinetic", "gravitational", "elastic", "efficiency", "power", "temperature",
        "internal energy", "specific heat capacity", "latent heat", "current", "resistance",
        "potential difference", "series", "parallel", "alpha", "beta", "gamma", "isotopes",
        "ionisation", "contamination", "irradiation", "background", "resultant", "acceleration",
        "velocity", "displacement", "frequency", "wavelength", "amplitude", "fusion", "fission",
        "Worked example", "Worked examples", "Exam check", "Required practical", "Practical",
        "Transfer pathways", "Heating curves", "Compare properties", "Transformer power",
        "Diffusion", "Osmosis", "Active transport", "Enzymes", "Villi", "Transpiration",
        "Vaccination", "Photosynthesis", "Aerobic respiration", "Homeostasis", "Synapses",
        "Meiosis", "Natural selection", "Biodiversity", "Ionic bonding", "Covalent bonding",
        "Activation energy", "Equilibrium", "Displayed formula", "Alkanes", "Alkenes",
        "Fractional distillation", "Carbon footprint", "Potable water"
    };
    const char *at = text;
    while (*at && x < EADK_SCREEN_WIDTH) {
        const char *first = at;
        size_t bold_length = 0;
        while (*at && !bold_length) {
            if (at == text || !isalpha((unsigned char)at[-1])) {
                for (unsigned i = 0; i < sizeof(terms) / sizeof(*terms); i++) {
                    size_t length = strlen(terms[i]);
                    size_t j = 0;
                    while (j < length && at[j] && tolower((unsigned char)at[j]) == tolower((unsigned char)terms[i][j])) j++;
                    if (j == length && !isalpha((unsigned char)at[j])) { bold_length = length; break; }
                }
            }
            if (!bold_length) at++;
        }
        char segment[EADK_SCREEN_WIDTH / CHAR_WIDTH + 1];
        int length = (int)(at - first);
        if (length) {
            snprintf(segment, sizeof(segment), "%.*s", length, first);
            draw_text(x, y, segment, ink, paper, false);
            x += length * CHAR_WIDTH;
        }
        if (bold_length) {
            snprintf(segment, sizeof(segment), "%.*s", (int)bold_length, at);
            draw_text(x, y, segment, ink, paper, true);
            x += (int)bold_length * CHAR_WIDTH;
            at += bold_length;
        }
    }
}

static void clipped(int x, int y, const char *text, int columns, eadk_color_t ink, eadk_color_t paper) {
    char visible[TEXT_WIDTH + 1];
    int n = (int)strcspn(text, "\n");
    if (n > columns) {
        memcpy(visible, text, (size_t)(columns - 3));
        memcpy(visible + columns - 3, "...", 4);
    } else {
        memcpy(visible, text, (size_t)n);
        visible[n] = 0;
    }
    string_at(x, y, visible, ink, paper);
}

static const char *higher_suffix(const char *title) {
    const char *suffix = strstr(title, " (higher only)");
    return suffix && !strcmp(suffix + 1, higher_label) ? suffix : NULL;
}

static void title_with_tier(int x, int y, const char *title, int columns,
                            eadk_color_t ink, eadk_color_t paper) {
    const char *suffix = higher_suffix(title);
    if (suffix) {
        char base[TEXT_WIDTH + 1];
        int length = (int)(suffix - title);
        snprintf(base, sizeof(base), "%.*s", length, title);
        int available = columns - (int)strlen(higher_label) - 1;
        clipped(x, y, base, available, ink, paper);
        int label_x = x + ((length < available ? length : available) + 1) * CHAR_WIDTH;
        string_at(label_x, y, higher_label, ink, paper);
    } else clipped(x, y, title, columns, ink, paper);
}

static const char *modifier_text(void) {
    return shift ? (alpha ? "ABC" : "SHIFT") :
           alpha == AlphaLocked ? "abc*" : alpha ? "abc" : "";
}

static void header(const char *title, const char *tag, bool filled) {
    eadk_color_t paper = filled ? Gold : White;
    rectangle(0, 0, 320, HEADER_HEIGHT, paper);
    int margin = 8;
    if (tag) {
        int width = (int)strlen(tag) * CHAR_WIDTH;
        string_at(312 - width, HEADER_TEXT_Y, tag, Ink, paper);
        margin += width + 7;
    }
    const char *modifier = modifier_text();
    int modifier_width = (int)strlen(modifier) * CHAR_WIDTH;
    if (modifier_width) {
        string_at(8, HEADER_TEXT_Y, modifier, filled ? HeaderInk : Blue, paper);
        if (margin < modifier_width + 15) margin = modifier_width + 15;
    }
    int columns = (320 - 2*margin)/CHAR_WIDTH;
    char centered[EADK_SCREEN_WIDTH / CHAR_WIDTH + 1];
    const char *suffix = higher_suffix(title);
    int len = (int)strlen(title);
    if (len <= columns) memcpy(centered,title,(size_t)len + 1);
    else if (suffix) {
        int tail = (int)strlen(suffix);
        if (tail+3 >= columns) tail = 0;
        int head = columns-tail-3;
        memcpy(centered,title,(size_t)head);
        memcpy(centered+head,"...",3);
        if (tail) memcpy(centered+head+3,suffix,(size_t)tail);
        centered[columns] = 0;
        len = columns;
    } else {
        memcpy(centered,title,(size_t)(columns-3));
        memcpy(centered+columns-3,"...",4);
        len = columns;
    }
    for (int i = 0; i < len; i++) centered[i] = (char)toupper((unsigned char)centered[i]);
    string_at((320-len*CHAR_WIDTH)/2,HEADER_TEXT_Y,centered,filled ? HeaderInk : Blue,paper);
    if (!filled) rectangle(0, HEADER_HEIGHT - 1, 320, 1, Gold);
}

static void home_header(void) {
    rectangle(0, 0, 320, HEADER_HEIGHT, Gold);
    string_at(6, HEADER_TEXT_Y, degrees ? "deg" : "rad", HeaderInk, Gold);
    string_at(38, HEADER_TEXT_Y, modifier_text(), HeaderInk, Gold);
    string_at((320 - 11*CHAR_WIDTH)/2, HEADER_TEXT_Y, "CALCULATION", HeaderInk, Gold);
}

static void footer(const char *label) {
    if (pin_notice) label = pin_notice;
    eadk_color_t paper = Light;
    rectangle(0, FOOTER, 320, 14, paper);
    clipped(5, FOOTER, label, TEXT_WIDTH, Grey, paper);
}

static void scrollbar(int first, int total, int visible, int y, int height) {
    if (total <= visible) return;
    int bar = height * visible / total;
    if (bar < 7) bar = 7;
    rectangle(317, y, 2, height, Light);
    rectangle(317, y + (height - bar) * first / (total - visible), 2, bar, Line);
}

static void wrap(const char *text, int width, bool highlight, int *count) {
    while (*text && *count < WRAP_LIMIT) {
        const char *start = text;
        int length = 0, space = -1;
        while (*text && *text != '\n' && length < width) {
            if (*text == ' ') space = length;
            text++;
            length++;
        }
        if (length == width && *text && *text != '\n' && *text != ' ' && space > width / 2) {
            length = space;
            text = start + length;
        }
        wrapped[(*count)++] = (WrappedLine){.length=length,.highlight=highlight,.source=start};
        if (*text == '\n') text++;
        else while (*text == ' ') text++;
    }
}

static void math_text(int x, int y, const char *text, uint16_t ink, uint16_t paper, bool small);
#include "ui/organic_view.inc"
#include "ui/revision_view.inc"

static int selection_start(const Field *field) {
    return field->cursor < field->anchor ? field->cursor : field->anchor;
}

static int selection_end(const Field *field) {
    return field->cursor > field->anchor ? field->cursor : field->anchor;
}

static void entry(int x, int y, int width, const Field *field, const char *placeholder, bool focused) {
    int columns = (width - 8) / CHAR_WIDTH;
    int start = field->cursor >= columns ? field->cursor - columns + 1 : 0;
    eadk_color_t edge = focused ? Gold : Line;
    rectangle(x, y, width, 18, edge);
    rectangle(x + 1, y + 1, width - 2, 16, White);
    char content[TEXT_WIDTH + 1];
    if (!*field->text && placeholder) {
        clipped(x + 4, y + 2, placeholder, columns, Grey, White);
    } else {
        int count = (int)strlen(field->text + start);
        if (count > columns) count = columns;
        int lo = focused ? selection_start(field) - start : 0;
        int hi = focused ? selection_end(field) - start : 0;
        if (lo < 0) lo = 0;
        if (hi > count) hi = count;
        if (lo > count) lo = count;
        if (hi < lo) hi = lo;
        const int boundaries[] = {0, lo, hi, count};
        for (int i = 0; i < 3; i++) {
            int offset = boundaries[i], n = boundaries[i + 1] - offset;
            if (!n) continue;
            memcpy(content, field->text + start + offset, (size_t)n);
            content[n] = 0;
            string_at(x + 4 + offset * CHAR_WIDTH, y + 2, content, Ink, i == 1 ? PaleGold : White);
        }
    }
    if (focused && field->anchor == field->cursor)
        rectangle(x + 4 + (field->cursor - start) * CHAR_WIDTH, y + 3, 1, 12, Blue);
}

static void large_math_text(int x, int y, const char *text, uint16_t ink, uint16_t paper, bool small);

static bool expression_draft(const Field *field, char preview[EXPRESSION_SIZE], int width, bool large,
                             MathBox *box) {
    const char *text = field->text;
    if (!*text) return false;
    int length = (int)strlen(text);
    if (field->anchor != field->cursor &&
        (selection_start(field) != 0 || selection_end(field) != length)) return false;
    // Let the plain editor scroll past the screen when an expression is long.
    if (length * (large ? 9 : CHAR_WIDTH) > width - 3) return false;
    if (!strpbrk(text, "/^") && !strstr(text, "sqrt(")) {
        if (!large) return false;
    }
    // Use the plain editor for command prefixes and values with explicit units.
    if (strpbrk(text, "<>{}[]")) return false;
    for (int i = 1; i + 1 < length; i++)
        if (text[i] == ' ' && isdigit((unsigned char)text[i - 1]) && isalpha((unsigned char)text[i + 1]))
            return false;
    int depth = 0;
    for (const char *at = text; *at; at++) {
        if (*at == '(') depth++;
        if (*at == ')' && --depth < 0) return false;
    }
    if (length + depth + 1 >= EXPRESSION_SIZE) return false;
    memcpy(preview, text, (size_t)length);
    memset(preview + length, ')', (size_t)depth);
    preview[length + depth] = 0;
    *box = measure_math_input(preview, width - 3, large);
    return true;
}

static int expression_height(const Field *field, int width, int max, bool large) {
    char preview[EXPRESSION_SIZE];
    MathBox box;
    int base = large ? 30 : 18;
    if (!expression_draft(field, preview, width - 8, large, &box)) return base;
    int height = box.above + box.below + 6;
    if (large && height < base) height = base;
    return height + (large ? 2 : 0) > max ? base : height + (large ? 2 : 0);
}

static void expression_entry(int x, int y, int width, int height, const Field *field,
                             const char *placeholder, bool focused, bool large) {
    char preview[EXPRESSION_SIZE];
    MathBox box;
    if (!expression_draft(field, preview, width - 8, large, &box) ||
        box.above + box.below + 4 > height) {
        entry(x, y + (height - 18) / 2, width, field, placeholder, focused);
        return;
    }
    rectangle(x, y, width, height, focused ? Gold : Line);
    rectangle(x + 1, y + 1, width - 2, height - 2, White);
    int mid = y + (height - box.above - box.below) / 2 + box.above;
    bool selected = focused && field->anchor != field->cursor;
    eadk_color_t paper = selected ? PaleGold : White;
    if (selected) rectangle(x + 3, mid - box.above - 1, box.width + 2, box.above + box.below + 2, paper);
    MathCanvas canvas = {large ? large_math_text : math_text, rectangle, Ink, paper, PaleGold, math_parenthesis};
    MathCaret caret = paint_math_input(preview, width - 11, x + 4, mid, &canvas, field->cursor, large);
    if (focused && !selected) rectangle(caret.x, caret.y, 1, caret.height, Blue);
}

static const Course *course(void) { return &courses[course_selection.row]; }
static const Chapter *chapter(void) { return &course()->chapters[chapter_selection.row]; }
static const Topic *topic(void) { return &chapter()->topics[topic_selection.row]; }

#include "search.inc"

static const PhysicsEquation *equation(void) {
    return &(chemistry_sheet ? chemistry_equations : physics_equations)[physics_selection.row];
}

static int science_subject(int row) {
    const PhysicsEquation *item = equation();
    for (int i = 0; i < item->count; i++)
        if (item->variables[i].formula && row-- == 0) return i;
    return 0;
}

static const UnitGroup *selected_unit_group(void) {
    return &unit_groups[unit_group.row];
}

static int physics_slot(int field) {
    return field >= science_subject(physics_subject.row) ? field + 1 : field;
}

static const char *favourite_title(const Favourite *item) {
    if (item->equation)
        return (item->chemistry ? chemistry_equations : physics_equations)[item->row].title;
    return courses[item->course].chapters[item->chapter].topics[item->row].title;
}

static int favourite_index(int row) {
    for (int i = 0; i < favourite_count; i++) {
        const Favourite *item = &favourites[i];
        FavouriteGroup group = item->equation ? (item->chemistry ? ChemistryPins : PhysicsPins) : CoursePins;
        if (group == favourite_group && row-- == 0) return i;
    }
    return -1;
}

static void open_favourites(FavouriteGroup group, Page parent) {
    favourite_group = group;
    favourite_parent = parent;
    favourite_selection = (Selection){0};
    page = Favourites;
}

static Operation cas_menu_operation(int row) {
    int index = row - CasOperationStart;
    return (Operation)(index >= Expand ? index + 1 : index);
}

static const char *selection_text(Page menu, int i) {
    switch (menu) {
        case Toolbox: return i == 0 ? "Favourites" : i == 1 ? "Search topics" : courses[i - 2].title;
        case OrganicFamilies: return organic_families[i].name;
        case OrganicList: return organic_entry_name(organic_families[organic_family.row].first + i);
        case OrganicTopicList: return organic_entry_name(organic_topic_entry(organic_course_topic, i));
        case RelatedEquations: {
            const SearchMatch *match = &related_matches[i];
            if (!match->equation || !match_equation(match)->higher) return match_title(match);
            static char title[80];
            snprintf(title, sizeof(title), "%s %s", match_title(match), higher_label);
            return title;
        }
        case GeneralMenu: return general_items[i];
        case SessionList: {
            static char label[SESSION_NAME_SIZE + 3];
            snprintf(label, sizeof(label), "%s%s", session_names[i], i == active_session ? " *" : "");
            return label;
        }
        case EquationFavourites: return i == 0 ? "Physics" : "Chemistry";
        case Chapters: return course()->chapters[i].title;
        case Topics: return chapter()->topics[i].title;
        case TopicMenu: {
            static const char *const actions[] = {"Course notes", "Method and working", "Enter your values", "Worked examples"};
            return actions[i == 2 && !topic()->labels[0] ? 3 : i];
        }
        case Examples:
            return i == 0 ? (topic()->example ? "Original example" : "Calculator example") :
                            topic()->detail->examples[i - 1].title;
        case FunctionGroups: return function_groups[i].name;
        case FunctionItems: return function_groups[function_group.row].items[i].name;
        case CasMenu:
            if (i == CasFunctionToolbox) return "Toolbox";
            if (i == CasPascal) return "Pascal's Triangle";
            if (i == CasSearch) return "Search equations";
            if (i == CasFavourites) return "Favourites";
            if (i == CasPhysics) return physics_sheet_title;
            if (i == CasChemistry) return chemistry_sheet_title;
            if (i == CasOrganic) return "Displayed Formulae";
            if (i == CasUnits) return "Unit conversions";
            if (i == CasRearrange) return extra_tool_names[PhysicsRearrange];
            if (i == CasTrig) return extra_tool_names[TrigSolver];
            if (i == CasTriangle) return extra_tool_names[TriangleSolver];
            return operation_names[cas_menu_operation(i)];
        case Favourites: return favourite_title(&favourites[favourite_index(i)]);
        case DecimalPlaces: {
            static char number[24];
            snprintf(number,sizeof(number),"%d%s",i,i == 5 ? " (default)" : "");
            return number;
        }
        case UnitGroups: return unit_groups[i].name;
        case UnitFrom: case UnitTo: return selected_unit_group()->units[i].symbol;
        case PhysicsSubjects: {
            static char label[80];
            const PhysicsVariable *variable = &equation()->variables[science_subject(i)];
            snprintf(label, sizeof(label), "%s: %s [%s]", variable->symbol, variable->name, variable->unit);
            return label;
        }
        case History: return history[i].question;
        case Settings: {
            if (i == 0) return degrees ? "Angle unit                    Degrees" : "Angle unit                    Radians";
            if (i == 1) return decimal ? "Numeric answers               Decimal" : "Numeric answers              Fractions";
            if (i == 2) return show_steps ? "Worked steps                      On" : "Worked steps                     Off";
            if (i == 3) return "CAS help";
#ifndef NUMAI_TELAVIV_THEME
            if (i == 5) return follow_os_theme ? "Follow NumAI OS theme           On" :
                                                 "Follow NumAI OS theme          Off";
#endif
            static char label[43];
            snprintf(label,sizeof(label),"Decimal places                     %d",decimal_places);
            return label;
        }
        default: return "";
    }
}

static int count_for(Page menu) {
    switch (menu) {
        case Toolbox: return course_count + 2;
        case OrganicFamilies: return organic_family_count;
        case OrganicList: return organic_families[organic_family.row].count;
        case OrganicTopicList: {
            int count = 0;
            while (organic_topic_entry(organic_course_topic, count) >= 0) count++;
            return count;
        }
        case RelatedEquations: return related_count;
        case Chapters: return course()->count;
        case Topics: return chapter()->count;
        case TopicMenu: return topic()->labels[0] ? 4 : 3;
        case Examples: return 1 + EXTRA_EXAMPLES;
        case FunctionGroups: return sizeof(function_groups)/sizeof(*function_groups);
        case FunctionItems: return function_groups[function_group.row].count;
        case CasMenu: return CasCount;
        case GeneralMenu: return GeneralCount;
        case EquationFavourites: return 2;
        case SessionList: return session_count;
        case Favourites: {
            int count = 0;
            while (favourite_index(count) >= 0) count++;
            return count;
        }
        case DecimalPlaces: return 11;
        case PhysicsList: return 2 + (chemistry_sheet ? chemistry_equation_count : physics_equation_count);
        case PhysicsSubjects: {
            const PhysicsEquation *item = equation();
            int count = 0;
            for (int i = 0; i < item->count; i++) count += item->variables[i].formula != NULL;
            return count;
        }
        case UnitGroups: return unit_group_count;
        case UnitFrom: case UnitTo: return selected_unit_group()->count;
        case History: return history_count;
        case Settings:
#ifdef NUMAI_TELAVIV_THEME
            return 5;
#else
            return 6;
#endif
        default: return 0;
    }
}

static Selection *selection_for(Page menu) {
    switch (menu) {
        case Toolbox: return &course_list_selection;
        case OrganicFamilies: return &organic_family;
        case OrganicList: return &organic_choice;
        case OrganicTopicList: return &organic_topic_choice;
        case RelatedEquations: return &related_selection;
        case GeneralMenu: return &general_selection;
        case SessionList: return &session_selection;
        case EquationFavourites: return &equation_favourite_selection;
        case Chapters: return &chapter_selection;
        case Topics: return &topic_selection;
        case TopicMenu: return &topic_action;
        case Examples: return &example_selection;
        case FunctionGroups: return &function_group;
        case FunctionItems: return &function_item;
        case CasMenu: return &cas_selection;
        case PhysicsList: return &physics_list_selection;
        case PhysicsSubjects: return &physics_subject;
        case UnitGroups: return &unit_group;
        case UnitFrom: return &unit_from;
        case UnitTo: return &unit_to;
        case Favourites: return &favourite_selection;
        case DecimalPlaces: return &decimal_selection;
        case History: return &history_selection;
        case Settings: return &settings_selection;
        default: return NULL;
    }
}

static void unit_text(int x, int mid, const char *text, eadk_color_t ink, eadk_color_t paper) {
    MathCanvas canvas = {math_text, rectangle, ink, paper, PaleGold, math_parenthesis};
    while (*text && x < 300) {
        if (*text == ' ') { x += CHAR_WIDTH; text++; continue; }
        const char *end = text + strcspn(text, " ");
        char formula[128];
        format_formula(text, end, false, true, formula, sizeof(formula));
        MathBox box = measure_math(formula, 300 - x);
        paint_math(formula, 300 - x, x, mid, &canvas);
        x += box.width;
        text = end;
    }
}

/* Shortcut groups are fixed by row number, independent of the viewport.
 * 0 cycles groups in long lists. Arrow navigation also crosses groups. */
enum { MenuShortcutCount = 35 };

static int shortcut_group_start(int row) {
    return row / MenuShortcutCount * MenuShortcutCount;
}

static int shortcut_group_end(int row, int count) {
    int end = shortcut_group_start(row) + MenuShortcutCount;
    return end < count ? end : count;
}

static void draw_menu_label(int row, int x, int y, eadk_color_t ink, eadk_color_t paper) {
    int index = row % MenuShortcutCount;
    char label[] = {(char)(index < 9 ? '1' + index : 'A' + index - 9), 0};
    draw_text(x, y, label, ink, paper, true);
}

enum { MenuTop = HEADER_HEIGHT + 2, MenuRowHeight = 21 };
typedef struct { int first, end, number, total, previous; } MenuPage;

static int menu_row_height(Page menu, int row) {
    return menu == PhysicsList ? (row == 0 ? 24 : 88) : MenuRowHeight;
}

static MenuPage menu_page(Page menu, int count, int row) {
    MenuPage result = {.total = 1};
    int previous = 0;
    for (int first = 0, number = 1; first < count; number++) {
        const int limit = shortcut_group_end(first, count);
        int end = first, space = FOOTER - MenuTop;
        while (end < limit && space >= menu_row_height(menu, end)) {
            space -= menu_row_height(menu, end++);
        }
        if (row >= first && row < end)
            result = (MenuPage){first, end, number, number, previous};
        result.total = number;
        previous = first;
        first = end;
    }
    return result;
}

static void draw_page_indicator(MenuPage current, int center, int y, eadk_color_t paper) {
    char number[20];
    snprintf(number, sizeof(number), "%d/%d", current.number, current.total);
    int half_width = (int)strlen(number) * CHAR_WIDTH / 2;
    draw_text(center - half_width, y, number, Ink, paper, true);
    if (current.number > 1) draw_text(center - half_width - 10, y, "<", Blue, paper, true);
    if (current.number < current.total) draw_text(center + half_width + 3, y, ">", Blue, paper, true);
}

static int menu_page_row(MenuPage current, int row, int count, int key) {
    if (key == eadk_key_left && current.number > 1) return current.previous;
    if (key == eadk_key_right && current.end < count) return current.end;
    return row;
}

static void menu_footer(const char *label, int count, MenuPage current) {
    if (current.total > 1) {
        footer("");
        if (pin_notice) return;
        const char *hint = count > MenuShortcutCount ? "0: next group" : "OK: open";
        draw_text(5, FOOTER, hint, Grey, Light, true);
        draw_page_indicator(current, 160, FOOTER, Light);
        draw_text(292, FOOTER, "BACK", Grey, Light, true);
        return;
    }
    footer(label);
}

static void draw_list(const char *title, const char *tag, bool filled) {
    Selection *s = selection_for(page);
    int count = count_for(page);
    header(title, tag, filled);
    MenuPage current = menu_page(page, count, s->row);
    for (int i = current.first; i < current.end; i++) {
        int y = MenuTop + (i - current.first) * MenuRowHeight;
        bool active = s->row == i;
        eadk_color_t paper = active ? PaleGold : White;
        if (active) {
            rectangle(4, y, 311, 20, paper);
        } else if (page == Toolbox) {
#ifdef NUMAI_TELAVIV_THEME
            const eadk_color_t stripes[] = {
                Blue, ModalBar, Grey, TELAVIV_RGB565(0x2c4458),
                TELAVIV_RGB565(0x5075f2), TELAVIV_RGB565(0x7fa2e6)
            };
#else
            const eadk_color_t stripes[] = {Blue, 0x5ca9, 0x9275, 0xc369, 0x46b1, 0x6b96};
#endif
            rectangle(4, y + 1, 3, 18, stripes[i % (sizeof(stripes) / sizeof(*stripes))]);
        }
        draw_menu_label(i, 8, y + 3, active ? Blue : Grey, paper);
        if (page == UnitFrom || page == UnitTo)
            unit_text(21, y + 10, selection_text(page, i), active ? Blue : Ink, paper);
        else title_with_tier(21, y + 3, selection_text(page, i), 41, active ? Blue : Ink, paper);
    }

    if (page == SessionList)
#ifdef NUMAI_TELAVIV_THEME
        string_at(8, 186, session_store.records ? "Auto-saves sessions on the device." :
#else
        string_at(8, 186, session_store.records ? "Auto-saves to the Python app." :
#endif
                  "Sessions last until NumAI closes.", Grey, White);
    if (!count) string_at(8, 36, page == Favourites ?
                          "No favourites yet. Pin with Shift+VAR." : "No saved calculations yet.", Grey, White);
    menu_footer(page == Toolbox ? "TOOLBOX: search   OK: open   BACK" :
           page == CasMenu ? "VAR: search equations   OK   BACK" :
           page == Settings ? "OK: change   BACK: return" :
           page == Favourites ? "OK: open   SHIFT+VAR: unpin   BACK" :
           page == Topics || page == TopicMenu ? "OK: open   SHIFT+VAR: pin   BACK" :
           "OK: choose   UP/DOWN: move   BACK", count, current);
}

static const struct { const char *key; const char *function; } shortcuts[] = {
    {"TOOLBOX", "Browse courses and topics"},
    {"VAR", "Open Equations and CAS"},
    {"SHIFT+EXE", "Open or close NumAI menu"},
    {"OK / EXE", "Open item or calculate"},
    {"UP / DOWN", "Move, scroll or change field"},
    {"LEFT / RIGHT", "Previous / next menu page"},
    {"1-9 / ALPHA", "Open numbered / lettered item"},
    {"0 in long list", "Next shortcut group"},
    {"BACK / HOME", "Go back / return to launcher"},
    {"x,n,t", "Enter x"},
    {"SHIFT+pi", "Enter ="},
    {"SHIFT+x^2", "Enter >"},
    {"SHIFT+sqrt", "Enter <"},
    {"ALPHA", "Enter a letter"},
    {"ALPHA+.", "Enter factorial !"},
    {"SHIFT, ALPHA", "Enter capital letters"},
    {"ALPHA twice", "Lock letter entry"},
    {"SHIFT+arrows", "Select text"},
    {"SHIFT+x,n,t", "Cut selected text"},
    {"SHIFT+VAR", "Copy or toggle favourite"},
    {"SHIFT+TOOLBOX", "Paste copied text"},
    {"SHIFT+DEL", "Clear text to the right"},
    {"SHIFT+power", "Enter -> to store a value"},
    {"SHIFT+trig", "Enter inverse trig"},
    {"ANS", "Insert the previous value"},
    {"ALPHA+ANS", "Calculation home screen"},
    {">*", "Factorise"},
    {">/", "Simplify"},
    {"=>", "Solve for x"},
    {">**", "Complete the square"}
};

enum { SHORTCUT_ROWS = 8, SHORTCUT_COUNT = sizeof(shortcuts) / sizeof(*shortcuts) };

static void draw_shortcuts(void) {
    const int table_x = 6, function_x = 109, top = 25, head_height = 20, row_height = 22;
    header("Keyboard shortcuts", NULL, false);
    rectangle(table_x, top, 308, head_height, Light);
    draw_text(10, top + 3, "Key bind", Blue, Light, true);
    draw_text(function_x + 4, top + 3, "Function", Blue, Light, true);
    for (int row = 0; row < SHORTCUT_ROWS; row++) {
        int y = top + head_height + row * row_height;
        int i = shortcuts_offset + row;
        const eadk_color_t paper = row % 2 ? Light : White;
        rectangle(table_x, y, 308, row_height, paper);
        draw_text(10, y + 4, shortcuts[i].key, Ink, paper, true);
        string_at(function_x + 4, y + 4, shortcuts[i].function, Ink, paper);
        rectangle(table_x, y + row_height - 1, 308, 1, Line);
    }
    rectangle(function_x, top, 1, head_height + SHORTCUT_ROWS * row_height, Line);
    scrollbar(shortcuts_offset, SHORTCUT_COUNT, SHORTCUT_ROWS,
              top + head_height, SHORTCUT_ROWS * row_height);
    footer("UP/DOWN: scroll    BACK: menu");
}

static void equation_title(const PhysicsEquation *item, char *title, size_t size) {
    snprintf(title, size, "%s%s", item->title, item->higher ? " (higher only)" : "");
}

static void display_wrapped_line(const WrappedLine *line, int x, int y, eadk_color_t color, eadk_color_t paper) {
    char body[TEXT_WIDTH + 1];
    snprintf(body, sizeof(body), "%.*s", line->length, line->source);
    string_at(x, y, body, color, paper);
}

static void draw_physics_list(void) {
    Selection *sel = &physics_list_selection;
    int count = count_for(PhysicsList);
    header(chemistry_sheet ? chemistry_sheet_title : physics_sheet_title, chemistry_sheet ? "8462" : "8463", false);
    MenuPage current = menu_page(PhysicsList, count, sel->row);
    for (int row = current.first, y = MenuTop; row < current.end; row++) {
        int row_height = menu_row_height(PhysicsList, row);
        bool active = row == sel->row;
        eadk_color_t paper = active ? PaleGold : White;
        if (active) {
            rectangle(4, y, 311, row_height - 1, paper);
        }
        draw_menu_label(row, 8, y + 2, active ? Blue : Grey, paper);
        if (row == 0) {
            string_at(21, y + 2, "Favourite Equations", active ? Blue : Ink, paper);
        } else if (row == count - 1) {
            string_at(21, y + 2, "Search equations", active ? Blue : Ink, paper);
        } else {
            const PhysicsEquation *item = &(chemistry_sheet ? chemistry_equations : physics_equations)[row - 1];
            char title[80];
            equation_title(item, title, sizeof(title));
            title_with_tier(21, y + 2, title, 41, active ? Blue : Ink, paper);
            char words[SCIENCE_WORD_SIZE];
            physics_word_equation(item, words);
            int line_count = 0;
            wrap(words, 41, false, &line_count);
            for (int i = 0; i < line_count && i < 5; i++) {
                if (i == 4 && line_count > 5) string_at(21, y + 18 + i*14, "...  OK for full equation", Grey, paper);
                else display_wrapped_line(&wrapped[i], 21, y + 18 + i*14, Grey, paper);
            }
        }
        y += row_height;
    }
    menu_footer("VAR: search   SHIFT+VAR: favourite", count, current);
}

static void draw_physics_detail(void) {
    const PhysicsEquation *item = equation();
    char title[80], topic_label[TEXT_WIDTH + 1];
    equation_title(item, title, sizeof(title));
    header(title, NULL, false);
    snprintf(topic_label, sizeof(topic_label), "Topic: %s", item->topic);
    string_at(8, 25, topic_label, Ink, White);
    snprintf(topic_label, sizeof(topic_label), "TOOLBOX: open topic %s", item->section);
    string_at(8, 40, topic_label, Grey, White);
    read_length = 0;
    read_offset = physics_offset;
    wrap(physics_notes, TEXT_WIDTH, false, &read_length);
    reader(56, 200);
    physics_offset = read_offset;
    rectangle(6, 201, 308, 22, PaleGold);
    string_at(12, 205, "Solver                          OK / EXE", Blue, PaleGold);
    footer("UP/DOWN: read   SHIFT+VAR: pin   BACK");
}

static void draw_physics_form(void) {
    const PhysicsEquation *item = equation();
    int subject_index = science_subject(physics_subject.row);
    const PhysicsVariable *subject = &item->variables[subject_index];
    header(chemistry_sheet ? "Chemistry solver" : "Physics solver", subject->symbol, false);
    char caption[112];
    snprintf(caption, sizeof(caption), "Find %s [%s]", subject->name, subject->unit);
    clipped(8, 25, caption, TEXT_WIDTH, Blue, White);
    physics_subject_equation(item, subject_index, caption, sizeof(caption));
    MathBox formula = revision_line(caption, 0, 0, Ink, White, false);
    revision_line(caption, 8, 40 + formula.above, Ink, White, true);
    int first_y = 44 + formula.above + formula.below;
    int fields = item->count - 1, heights[SCIENCE_VARIABLES], labels[SCIENCE_VARIABLES];
    for (int i = 0; i < fields; i++) {
        const PhysicsVariable *v = &item->variables[physics_slot(i)];
        snprintf(caption, sizeof(caption), "%s: %s [%s]", v->symbol, v->name, v->unit);
        MathBox label = revision_line(caption, 0, 0, Grey, White, false);
        labels[i] = label.above + label.below;
        heights[i] = expression_height(&physics_fields[physics_slot(i)], 306, 50, false);
    }
    if (physics_focus < physics_first) physics_first = physics_focus;
    int required = 0;
    int bottom = *science_work.answer ? 194 : FOOTER - 3;
    for (int i = physics_focus; i >= physics_first; i--) {
        required += heights[i] + labels[i] + 6;
        if (required > bottom - first_y && i < physics_focus) {
            physics_first = i + 1;
            break;
        }
    }
    int y = first_y, shown = 0;
    for (int i = physics_first; i < fields && y + heights[i] + labels[i] + 6 <= bottom; i++) {
        const PhysicsVariable *v = &item->variables[physics_slot(i)];
        bool focused = i == physics_focus;
        snprintf(caption, sizeof(caption), "%s: %s [%s]", v->symbol, v->name, v->unit);
        MathBox label = revision_line(caption, 0, 0, Grey, White, false);
        revision_line(caption, 8, y + label.above, focused ? Blue : Grey, White, true);
        const char *hint = v->flags & ScienceOptional ? "Optional (0 if blank)" :
                           focused ? "Value or value + unit" : NULL;
        expression_entry(7, y + labels[i], 306, heights[i], &physics_fields[physics_slot(i)],
                         hint, focused, false);
        y += heights[i] + labels[i] + 6;
        shown++;
    }
    if (shown) scrollbar(physics_first, fields, shown, first_y, bottom - first_y);
    if (*science_work.answer)
        clipped(8, 199, science_work.answer, TEXT_WIDTH, Ink, PaleGold);
    footer("UP/DOWN: field   EXE: solve   BACK");
}

static void draw_science_result(void) {
    header(chemistry_sheet ? "Chemistry working" : "Physics working", NULL, false);
    char formula[112], substitution[SCIENCE_SUBSTITUTION_SIZE + 13];
    physics_subject_equation(equation(), science_subject(physics_subject.row), formula, sizeof(formula));
    snprintf(substitution, sizeof(substitution), "Substitute: %s", science_work.substituted);
    read_length = 0;
    read_offset = science_result_offset;
    wrap(science_work.answer, TEXT_WIDTH, physics_answer_ok, &read_length);
    wrap(formula, TEXT_WIDTH, false, &read_length);
    if (*science_work.substituted) wrap(substitution, TEXT_WIDTH, false, &read_length);
    if (*science_work.conversions) {
        wrap("\nUnit conversions", TEXT_WIDTH, false, &read_length);
        wrap(science_work.conversions, TEXT_WIDTH, false, &read_length);
    }
    if (*science_work.steps) {
        wrap("\nWorking", TEXT_WIDTH, false, &read_length);
        wrap(science_work.steps, TEXT_WIDTH, false, &read_length);
    }
    reader(HEADER_HEIGHT + 4, 222);
    science_result_offset = read_offset;
    footer("UP/DOWN: scroll   BACK: inputs");
}

static void draw_unit_conversion(void) {
    const Unit *units = selected_unit_group()->units;
    header("Unit conversions", NULL, true);
    clipped(8, 30, selected_unit_group()->name, TEXT_WIDTH, Ink, White);
    unit_text(8, 55, units[unit_from.row].symbol, Blue, White);
    string_at(137, 48, "to", Grey, White);
    unit_text(170, 55, units[unit_to.row].symbol, Blue, White);
    if (page == UnitValue) {
        int height = expression_height(&unit_input, 306, 66, false);
        expression_entry(7, 74, 306, height, &unit_input, "Enter a number or expression", true, false);
        if (unit_input_error) string_at(8, 80 + height, "Check the value or its size.", Ink, White);
        footer("EXE: convert   BACK: change unit");
        return;
    }
    read_offset = 0;
    read_length = 0;
    wrap(unit_expression, TEXT_WIDTH, false, &read_length);
    wrap(unit_work, TEXT_WIDTH, false, &read_length);
    char answer[60];
    snprintf(answer, sizeof(answer), "%s %s", unit_number, units[unit_to.row].symbol);
    wrap(answer, TEXT_WIDTH, true, &read_length);
    reader(72, 190);
    if (unit_copied) string_at(8, 196, "Number copied to NumAI clipboard", Blue, White);
    footer("SHIFT+VAR: copy number   BACK");
}

static void draw_tool(void) {
    header(extra_tool_names[extra_tool],NULL,false);
    if (page == ToolOutput) {
        read_length = 0;
        read_offset = tool_offset;
        if (show_steps) wrap(tool_solution.steps,TEXT_WIDTH,false,&read_length);
        wrap(tool_solution.answer,TEXT_WIDTH,tool_solution.ok,&read_length);
        reader(HEADER_HEIGHT + 4,222);
        tool_offset = read_offset;
        footer("UP/DOWN: read   BACK: inputs");
        return;
    }
    const char *hint = extra_tool == TriangleSolver ? "Leave unknown sides or angles blank." :
                       extra_tool == TrigSolver ? "Use sin, cos or tan. Set both bounds." :
                       "Use [name] for multi-letter symbols.";
    string_at(8,26,hint,Grey,White);
    const int top = 48;
    int heights[6];
    for (int i = 0; i < field_count; i++) heights[i] = expression_height(&forms[i], 306, 64, false);
    if (active_field < tool_first) tool_first = active_field;
    int needed = 0;
    for (int i = active_field; i >= tool_first; i--) {
        needed += heights[i] + 21;
        if (needed > FOOTER - top) {
            tool_first = i + 1;
            break;
        }
    }
    int y = top, shown = 0;
    for (int i = tool_first; i < field_count && y + heights[i] + 17 < FOOTER; i++) {
        char angle_label[20];
        const char *label = form_labels[i];
        if (extra_tool == TriangleSolver && i >= 3) {
            snprintf(angle_label,sizeof(angle_label),"Angle %c [%s]",'A'+i-3,degrees?"deg":"rad");
            label = angle_label;
        }
        string_at(8,y,label,i == active_field ? Blue : Grey,White);
        expression_entry(7,y+15,306,heights[i],&forms[i],NULL,i == active_field,false);
        y += heights[i] + 21;
        shown++;
    }
    scrollbar(tool_first,field_count,shown,top,FOOTER - top);
    footer("UP/DOWN: field   EXE: solve   BACK");
}

#include "ui/calculator_view.inc"
static void set_field(Field *field, const char *value, bool selected);
static void edit(Field *field, int key, bool shifted, bool alphabetic, char letter);
static void back(void);
#include "ui/pascal_view.inc"

static void draw(void) {
    eadk_display_push_rect_uniform(eadk_screen_rect, White);
    switch (page) {
        case Prompt:
        case CalcHistory: case CalcExtras:
            draw_calculator();
            if (page == CalcExtras) draw_calc_extras();
            break;
        case Toolbox: draw_list("Courses", NULL, true); break;
        case Chapters: draw_list(course()->title, course()->code, false); break;
        case Topics: draw_list(chapter()->title, NULL, false); break;
        case TopicMenu: draw_list(topic()->title, NULL, false); break;
        case Examples: draw_list("Worked examples", NULL, false); break;
        case PhysicsList: draw_physics_list(); break;
        case PhysicsDetail: draw_physics_detail(); break;
        case PhysicsSubjects: draw_list("Choose the unknown", NULL, false); break;
        case PhysicsForm: draw_physics_form(); break;
        case ScienceResult: draw_science_result(); break;
        case OrganicFamilies: draw_list("Displayed Formulae", NULL, true); break;
        case OrganicList: draw_list(organic_families[organic_family.row].name, NULL, false); break;
        case OrganicTopicList: draw_list("Displayed examples", NULL, false); break;
        case OrganicDetail: case OrganicTopicDetail: draw_organic_detail(); break;
        case UnitGroups: draw_list("Unit conversions", NULL, true); break;
        case UnitFrom: draw_list("Convert from", NULL, false); break;
        case UnitTo: draw_list("Convert to", NULL, false); break;
        case UnitValue: case UnitResult: draw_unit_conversion(); break;
        case CasMenu: draw_list("Equations and CAS", NULL, true); break;
        case FunctionGroups: draw_list("Toolbox", NULL, true); break;
        case FunctionItems: draw_list(function_groups[function_group.row].name, NULL, true); break;
        case GeneralMenu: draw_list("NumAI menu", NULL, true); break;
        case EquationFavourites: draw_list("Equation favourites", NULL, false); break;
        case SessionList: draw_list("Open session", NULL, false); break;
        case SessionName:
            header("New session", NULL, false);
            string_at(8, 30, "Enter a name (letters, digits or _).", Grey, White);
            entry(7, 50, 306, &session_name, "Session name", true);
            const char *storage_hint = session_store.records ? "Saved as session_<name>.py" :
                                       "Sessions last until NumAI closes.";
            string_at(8, 82, session_error ? session_error : storage_hint, Grey, White);
            footer("ALPHA: letters   EXE: create   BACK");
            break;
        case About:
            header("About", NULL, false);
            string_at(8, 31, "NumAI " NUMAI_VERSION, Ink, White);
            string_at(8, 51, "Revision and calculation for NumWorks", Grey, White);
            footer("BACK: menu");
            break;
        case Search: draw_search(); break;
        case PascalBounds: draw_pascal_bounds(); break;
        case PascalDiagram: draw_pascal_diagram(); break;
        case RelatedEquations: draw_list("Related equations", NULL, false); break;
        case History: draw_list("History", NULL, false); break;
        case HistoryResult: {
            const HistoryEntry *item = &history[history_selection.row];
            header(*item->title ? item->title : operation_names[item->operation], NULL, false);
            read_length = 0;
            read_offset = history_offset;
            wrap(item->question, TEXT_WIDTH, false, &read_length);
            if (show_steps) wrap(item->solution.steps, TEXT_WIDTH, false, &read_length);
            wrap(item->solution.answer, TEXT_WIDTH, true, &read_length);
            reader(HEADER_HEIGHT + 4, 222);
            history_offset = read_offset;
            footer(item->reuse.kind != ReuseNone ? "OK: reuse inputs   UP/DOWN: read   BACK" :
                   "UP/DOWN: scroll   BACK: history");
            break;
        }
        case Settings: draw_list("Preferences", NULL, false); break;
        case Favourites:
            draw_list(favourite_group == CoursePins ? "Favourites" :
                      favourite_group == PhysicsPins ? "Physics favourites" : "Chemistry favourites", NULL, false);
            break;
        case DecimalPlaces: draw_list("Decimal places",NULL,false); break;
        case ToolForm: case ToolOutput: draw_tool(); break;
        case Shortcuts: draw_shortcuts(); break;
        case Form:
            header(form_topic ? form_topic->title : operation_names[form_operation], NULL, false);
            int y = HEADER_HEIGHT + 4, heights[6], shown = 0;
            for (int i = 0; i < field_count; i++) heights[i] = expression_height(&forms[i], 306, 58, false);
            if (active_field < form_first) form_first = active_field;
            int required = 0;
            for (int i = active_field; i >= form_first; i--) {
                required += heights[i] + 20;
                if (required > FOOTER - (HEADER_HEIGHT + 4)) { form_first = i + 1; break; }
            }
            for (int i = form_first; i < field_count && y + heights[i] + 17 < FOOTER; i++) {
                string_at(8, y, form_labels[i], i == active_field ? Blue : Grey, White);
                expression_entry(7, y + 15, 306, heights[i], &forms[i], NULL, i == active_field, false);
                y += heights[i] + 20;
                shown++;
            }
            scrollbar(form_first, field_count, shown, HEADER_HEIGHT + 4, FOOTER - (HEADER_HEIGHT + 4));
            if (y + 19 < FOOTER) string_at(8, y + 3, "Enter your values, then press EXE.", Grey, White);
            footer("UP/DOWN: field    EXE: work it out");
            break;
        case Reading:
            header(read_title, NULL, false);
            read_length = 0;
            wrap_topic_reading();
            reader(HEADER_HEIGHT + 7, 223);
            if (reading_organic_topic()) {
                footer(reading_parent == OrganicDetail ? "OK: diagrams   TOOLBOX: topics   BACK" :
                       related_count ? "OK: diagrams   VAR: equations   BACK" :
                                       "OK: displayed examples   UP/DOWN   BACK");
            } else {
                footer(reading_is_topic() && related_count ? "VAR: related equations   UP/DOWN   BACK" :
                       "UP/DOWN: scroll    BACK: return");
            }
            break;
        case Result:
            header(operation_names[result_operation], NULL, false);
            read_length = 0;
            wrap(result_question, TEXT_WIDTH, false, &read_length);
            if (show_steps && solution.steps[0]) wrap(solution.steps, TEXT_WIDTH, false, &read_length);
            wrap(solution.answer, TEXT_WIDTH, true, &read_length);
            reader(HEADER_HEIGHT + 4, 197);
            expression_entry(4, 202, 312, 20, &prompt, "Type a question, or press TOOLBOX", true, false);
            footer("UP/DOWN: read   TOOLBOX   VAR   EXE");
            break;
    }
}

static void set_field(Field *field, const char *value, bool selected) {
    snprintf(field->text, sizeof(field->text), "%s", value ? value : "");
    field->cursor = (int)strlen(field->text);
    field->anchor = selected ? 0 : field->cursor;
}

static void replace_range(Field *field, int from, int to, const char *text) {
    size_t length = strlen(text), tail = strlen(field->text + to);
    if ((size_t)from + length + tail >= sizeof(field->text)) return;
    memmove(field->text + from + length, field->text + to, tail + 1);
    memcpy(field->text + from, text, length);
    field->cursor = field->anchor = from + (int)length;
}

static void insert(Field *field, const char *text) {
    replace_range(field, selection_start(field), selection_end(field), text);
}

static void finish_parentheses(Field *field) {
    int depth = 0;
    char *end = field->text;
    for (; *end; end++) {
        if (*end == '(') depth++;
        if (*end == ')' && --depth < 0) return;
    }
    if (!depth || depth > 18) return;
    char *at = end;
    // Keep a closing command brace at the end of the prompt.
    while (at > field->text && isspace((unsigned char)at[-1])) at--;
    if (at > field->text && at[-1] == '}') at--;
    if (end - field->text + depth >= (int)sizeof(field->text)) return;
    memmove(at + depth, at, (size_t)(end - at) + 1);
    memset(at, ')', (size_t)depth);
    field->cursor = field->anchor = (int)strlen(field->text);
}

static const char *skip_spaces(const char *text) {
    while (isspace((unsigned char)*text)) text++;
    return text;
}

static Operation prompt_operation(const char *text, char operand[EXPRESSION_SIZE]) {
    static const struct { const char *prefix; Operation operation; } commands[] = {
        {">**", CompleteSquare}, {">*", Factorise}, {">/", Simplify}, {"=>", Solve}
    };
    text = skip_spaces(text);
    for (size_t i = 0; i < sizeof(commands) / sizeof(*commands); i++) {
        size_t prefix = strlen(commands[i].prefix);
        if (strncmp(text, commands[i].prefix, prefix)) continue;
        const char *first = skip_spaces(text + prefix), *end = first + strlen(first);
        while (end > first && isspace((unsigned char)end[-1])) end--;
        if (end - first >= 2 && *first == '{' && end[-1] == '}') {
            first++;
            end--;
        }
        snprintf(operand, EXPRESSION_SIZE, "%.*s", (int)(end - first), first);
        return commands[i].operation;
    }
    snprintf(operand, EXPRESSION_SIZE, "%s", text);
    return strchr(text, '=') && !strpbrk(text, "<>") ? Solve : Calculate;
}

static void form_for(Operation operation, const Topic *item, Page parent) {
    static const char *const defaults[] = {
        "2/3+1/6", "x^2-5x+6", "3x+2(x-1)", "(x+1)(x-3)", "x^2-5x+6=0",
        "x^3-4x+2", "3x^2-4", "x^2+1", "x^2+1", "cos(x)=x", "2x^2+12x+11"
    };
    form_parent = parent;
    form_operation = operation;
    form_topic = item;
    active_field = form_first = 0;
    field_count = 0;
    if (item) {
        while (field_count < MAX_FIELDS && item->labels[field_count]) {
            form_labels[field_count] = item->labels[field_count];
            set_field(&forms[field_count], item->values[field_count], true);
            field_count++;
        }
    } else {
        form_labels[0] = (operation == Solve || operation == FindRoot) ? "Equation in x" : "Expression in x";
        if (operation == Calculate) form_labels[0] = "Expression";
        if (operation == CompleteSquare) form_labels[0] = "Quadratic in x";
        if (operation == Integrate || operation == Definite) form_labels[0] = "Integrand f(x)";
        char operand[EXPRESSION_SIZE];
        prompt_operation(prompt.text, operand);
        set_field(&forms[0], *operand ? operand : defaults[operation], !*operand);
        field_count = (operation == Definite || operation == FindRoot) ? 3 : operation == Substitute ? 2 : 1;
        if (operation == Definite) {
            form_labels[1] = "Lower limit";
            form_labels[2] = "Upper limit";
            set_field(&forms[1], "0", true);
            set_field(&forms[2], "2", true);
        }
        if (operation == FindRoot) {
            form_labels[1] = "Lower bound";
            form_labels[2] = "Upper bound";
            set_field(&forms[1], "0", true);
            set_field(&forms[2], "1", true);
        }
        if (operation == Substitute) {
            form_labels[1] = "Value of x";
            set_field(&forms[1], "2", true);
        }
    }
    page = Form;
}

static void record(HistoryEntry *entries, int *count, int limit, const char *question,
                   Operation operation, const char *title, const Solution *answer) {
    if (*count < limit) (*count)++;
    for (int i = *count - 1; i > 0; i--) entries[i] = entries[i - 1];
    snprintf(entries[0].question, sizeof(entries[0].question), "%s", question);
    entries[0].reuse = (ReuseData){0};
    entries[0].operation = operation;
    snprintf(entries[0].title, sizeof(entries[0].title), "%s", title ? title : "");
    entries[0].solution = *answer;
}

static void record_form_inputs(void) {
    char inputs[200];
    size_t used = 0;
    for (int i = 0; i < field_count && used < sizeof(inputs) - 1; i++) {
        if (!*forms[i].text) continue;
        int added = snprintf(inputs + used, sizeof(inputs) - used, "%s: %s\n",
                             form_labels[i], forms[i].text);
        if (added < 0 || (size_t)added >= sizeof(inputs) - used) break;
        used += (size_t)added;
    }
    if (!used) return;
    Solution *saved = &history[0].solution;
    size_t length = strlen(saved->steps);
    if (length >= sizeof(saved->steps) - used) length = sizeof(saved->steps) - used - 1;
    memmove(saved->steps + used, saved->steps, length);
    memcpy(saved->steps, inputs, used);
    saved->steps[used + length] = 0;
}

#include "reuse.inc"

static void update_ans(char *dest, const Solution *answer) {
    if (!answer->ok) return;
    const char *str = answer->answer;
    if (strncmp(str, "approx. ", 8) == 0) str += 8;
    if (strspn(str, "-+0123456789.e/") == strlen(str) && strlen(str) < EXPRESSION_SIZE)
        strcpy(dest, str);
}

static bool build_formula(char output[EXPRESSION_SIZE * 4], const char *formula) {
    size_t written = 0, limit = EXPRESSION_SIZE * 4;
    for (; *formula; formula++) {
        if (*formula != '$') {
            if (written + 1 >= limit) return false;
            output[written++] = *formula;
            continue;
        }
        int field = *++formula - '1';
        if (field < 0 || field >= field_count || !forms[field].text[0]) return false;
        size_t size = strlen(forms[field].text);
        if (written + 2 + size >= limit) return false;
        output[written++] = '(';
        memcpy(output + written, forms[field].text, size);
        written += size;
        output[written++] = ')';
    }
    output[written] = 0;
    return true;
}

static void show_result(const char *question, Operation operation, Page parent, bool save) {
    result_operation = operation;
    snprintf(result_question, sizeof(result_question), "%s", question);
    if (save) {
        record(history, &history_count, HISTORY_LIMIT, result_question, operation, NULL, &solution);
        if (operation == Calculate || operation == Definite || operation == Substitute)
            update_ans(ans, &solution);
        if (parent == Form) capture_form_reuse(form_topic ? ReuseTopic : ReuseCas, operation);
        else if (parent == Prompt) {
            history[0].reuse = (ReuseData){.kind=ReuseCas,.id=operation,.count=1,.degrees=degrees};
            char operand[EXPRESSION_SIZE];
            prompt_operation(question, operand);
            snprintf(history[0].reuse.inputs[0], EXPRESSION_SIZE, "%s", operand);
        }
        if (parent == Form && field_count > 1) record_form_inputs();
        session_autosave();
    }
    has_result = true;
    read_offset = 0;
    read_length = 0;
    result_parent = parent;
    page = Result;
}

static void submit_form(bool example) {
    for (int i = 0; i < field_count; i++) finish_parentheses(&forms[i]);
    char generated[EXPRESSION_SIZE * 4];
    const char *input = forms[0].text;
    bool formula = form_topic && form_topic->formula;
    if (formula && !build_formula(generated, form_topic->formula)) {
        solution = (Solution){0};
        strcpy(solution.answer, "Enter a value in each field and keep expressions short.");
    } else {
        if (formula) input = generated;
        bool input_degrees = degrees;
        for (int i = 0; i < field_count; i++) {
            if (strstr(form_labels[i], "(degrees)")) input_degrees = true;
            if (strstr(form_labels[i], "(radians)")) input_degrees = false;
        }
        solve_expression(form_operation, input, forms[1].text, forms[2].text,
                         input_degrees, decimal, &solution);
        if (formula && solution.ok)
            snprintf(solution.steps, sizeof(solution.steps), "%s\nSubstitute: %.300s", form_topic->method, input);
    }
    show_result(formula ? form_topic->title : input, form_operation, example ? Examples : Form, !example);
}

static void submit_prompt(void) {
    finish_parentheses(&prompt);
    const char *text = prompt.text;
    if (!*text) return;
    char operand[EXPRESSION_SIZE];
    Operation operation = prompt_operation(text, operand);
    CalculationValue value;
    if (operation == Calculate && cas_calculation(operand,degrees,&value)) {
        if (calc_count<CALCULATION_LIMIT) calc_count++;
        memmove(calculations+1,calculations,(size_t)(calc_count-1)*sizeof(*calculations));
        snprintf(calculations[0].input,sizeof(calculations[0].input),"%s",operand);
        calculations[0].result=value;
        if (*value.exact) snprintf(ans,sizeof(ans),"%s",value.exact);
        else snprintf(ans,sizeof(ans),"%.17g",value.value);
        session_autosave();
        calc_first=0;
        set_field(&prompt,"",false);
        page=Prompt;
        return;
    }
    solve_expression(operation, operand, "", "", degrees, decimal, &solution);
    show_result(text, operation, Prompt, true);
    if (solution.ok) set_field(&prompt, "", false);
}

static void begin_read(const char *title, const char *content) {
    reading_parent = page;
    read_title = title;
    read_content = content;
    read_offset = 0;
    read_length = 0;
    page = Reading;
}

static void open_equation(void) {
    physics_offset = 0;
    physics_subject = (Selection){0};
    for (int i = 0; i < equation()->count; i++) set_field(&physics_fields[i],"",false);
    physics_reference(equation(),physics_notes);
    page = PhysicsDetail;
}

static bool pin_current(void) {
    Favourite item = {0};
    if (page == Favourites) {
        int index = favourite_index(favourite_selection.row);
        if (index < 0) return true;
        item = favourites[index];
    } else if (page == PhysicsDetail || page == PhysicsList) {
        if (page == PhysicsList && (!physics_list_selection.row ||
            physics_list_selection.row == count_for(PhysicsList) - 1)) return true;
        int row = page == PhysicsDetail ? physics_selection.row : physics_list_selection.row - 1;
        item = (Favourite){.row=row,.equation=true,.chemistry=chemistry_sheet};
    } else if (page == Topics || page == TopicMenu ||
               (page == Reading && (reading_parent == Topics || reading_parent == Favourites ||
                                     reading_parent == TopicMenu || reading_parent == PhysicsDetail))) {
        item = (Favourite){course_selection.row,chapter_selection.row,topic_selection.row,false,false};
    } else return false;
    for (int i = 0; i < favourite_count; i++) {
        Favourite *saved = &favourites[i];
        if (saved->row != item.row || saved->equation != item.equation ||
            (item.equation ? saved->chemistry != item.chemistry :
             saved->course != item.course || saved->chapter != item.chapter)) continue;
        memmove(saved,saved+1,(size_t)(--favourite_count-i)*sizeof(*saved));
        if (page == Favourites) {
            int count = count_for(page);
            if (favourite_selection.row >= count) favourite_selection.row = count ? count - 1 : 0;
        }
        pin_notice = "Removed from Favourites";
        return true;
    }
    if (favourite_count < FAVOURITE_LIMIT) {
        favourites[favourite_count++] = item;
        pin_notice = item.equation ? "Equation added to Favourites" : "Topic added to Favourites";
    } else pin_notice = "Favourites list is full";
    return true;
}

static void open_favourite(void) {
    Favourite item = favourites[favourite_index(favourite_selection.row)];
    if (item.equation) {
        favourite_origin = true;
        chemistry_sheet = item.chemistry;
        physics_selection = (Selection){item.row,0};
        open_equation();
        return;
    }
    course_selection = (Selection){item.course,0};
    chapter_selection = (Selection){item.chapter,0};
    topic_selection = (Selection){item.row,0};
    if (!topic()->method) begin_read(topic()->title,topic()->course);
    else {
        favourite_origin = true;
        topic_action = (Selection){0};
        page = TopicMenu;
    }
}

static void open_tool(ExtraTool selection) {
    extra_tool = selection;
    active_field = tool_first = 0;
    if (selection == TriangleSolver) {
        static const char *const labels[] = {"Side a (opposite A)","Side b (opposite B)","Side c (opposite C)",
                                             "Angle A","Angle B","Angle C"};
        field_count = 6;
        for (int i = 0; i < field_count; i++) {
            form_labels[i] = labels[i];
            set_field(&forms[i],"",false);
        }
    } else {
        field_count = selection == TrigSolver ? 3 : 2;
        form_labels[0] = selection == TrigSolver ? "Equation in x" : "Physics equation";
        set_field(&forms[0],selection == TrigSolver ? "sin(x)=0.5" : "v^2=u^2+2as",true);
        form_labels[1] = selection == TrigSolver ? "Lower bound" : "Symbol to isolate";
        set_field(&forms[1],selection == TrigSolver ? "0" : "a",true);
        if (selection == TrigSolver) {
            form_labels[2] = "Upper bound";
            set_field(&forms[2],degrees ? "360" : "2pi",true);
        }
    }
    tool_parent = CasMenu;
    page = ToolForm;
}

static void submit_tool(void) {
    for (int i = 0; i < field_count; i++) finish_parentheses(&forms[i]);
    if (extra_tool == TrigSolver)
        cas_trig_equation(forms[0].text,forms[1].text,forms[2].text,degrees,&tool_solution);
    else if (extra_tool == PhysicsRearrange)
        rearrange_physics(forms[0].text,forms[1].text,&tool_solution);
    else {
        const char *inputs[6];
        for (int i = 0; i < 6; i++) inputs[i] = forms[i].text;
        solve_triangle(inputs,degrees,&tool_solution);
    }
    record(history, &history_count, HISTORY_LIMIT,
           extra_tool == TriangleSolver ? extra_tool_names[extra_tool] : forms[0].text,
           Calculate, extra_tool_names[extra_tool], &tool_solution);
    capture_form_reuse(ReuseExtra, extra_tool);
    record_form_inputs();
    session_autosave();
    tool_offset = 0;
    page = ToolOutput;
}

static void open_physics_topic(void) {
    const char *section = equation()->section;
    size_t length = strlen(section);
    for (int i = 0; i < course_count; i++) {
        const Course *entry = &courses[i];
        if (strcmp(entry->code, chemistry_sheet ? "8462" : "8463")) continue;
        for (int j = 0; j < entry->count; j++) {
            const Chapter *group = &entry->chapters[j];
            const Topic *match = NULL;
            for (int k = 0; k < group->count; k++) {
                const Topic *card = &group->topics[k];
                if (!strncmp(card->course, section, length) && card->course[length] == '\n') {
                    if (!match) match = card;
                    if (chemistry_sheet && equation()->higher && higher_suffix(card->title)) {
                        match = card;
                        break;
                    }
                }
            }
            if (match) {
                course_selection = (Selection){i,0};
                chapter_selection = (Selection){j,0};
                topic_selection = (Selection){(int)(match-group->topics),0};
                begin_read(match->title, match->course);
                return;
            }
        }
        return;
    }
}

static const char cas_help[] =
    "In a form, UP/DOWN moves between values. Typing replaces a selected default. EXE works it out.\n"
    "CAS uses one variable x. Solve handles real polynomial roots. The interval tool bisects a continuous function. "
    "Indefinite integrals cover polynomials and selected elementary functions. Definite integrals accept polynomials.\n"
    "Numeric functions include ncr(n,r), npr(n,r), binom(n,r,p), and norm(z).";

static void restore_related_reading(void) {
    page = related_parent;
    read_content = related_read_content;
    read_title = related_read_title;
    reading_parent = related_reading_parent;
    read_offset = related_read_offset;
    course_selection = (Selection){related_topic.course,0};
    chapter_selection = (Selection){related_topic.chapter,0};
    topic_selection = (Selection){related_topic.row,0};
}

static void back(void) {
    switch (page) {
        case Toolbox: page = toolbox_parent; break;
        case CasMenu: page = cas_parent; break;
        case FunctionGroups: page = CasMenu; break;
        case FunctionItems: page = FunctionGroups; break;
        case PascalBounds: page = CasMenu; break;
        case PascalDiagram: page = PascalBounds; break;
        case GeneralMenu: page = general_parent; general_active = false; break;
        case About: case SessionName: case SessionList: page = GeneralMenu; break;
        case EquationFavourites: page = CasMenu; break;
        case Chapters: page = Toolbox; break;
        case Topics: page = topics_parent; break;
        case TopicMenu:
            page = favourite_origin ? Favourites : Topics;
            favourite_origin = false;
            break;
        case Examples: page = TopicMenu; break;
        case PhysicsList: page = CasMenu; break;
        case PhysicsDetail:
            if (!favourite_origin && equation_from_related && is_key_ideas(related_read_title))
                restore_related_reading();
            else page = favourite_origin ? Favourites : equation_parent;
            favourite_origin = false;
            break;
        case PhysicsSubjects: page = PhysicsDetail; break;
        case PhysicsForm: page = PhysicsSubjects; break;
        case ScienceResult:
            science_work.answer[0] = 0;
            page = PhysicsForm;
            break;
        case OrganicFamilies: page = CasMenu; break;
        case OrganicList: page = OrganicFamilies; break;
        case OrganicDetail: page = OrganicList; break;
        case OrganicTopicDetail: page = OrganicTopicList; break;
        case OrganicTopicList: page = Reading; break;
        case UnitGroups: page = CasMenu; break;
        case UnitFrom: page = UnitGroups; break;
        case UnitTo: page = UnitFrom; break;
        case UnitValue: page = UnitTo; break;
        case UnitResult: page = UnitValue; break;
        case Form: page = form_parent; break;
        case Result: page = result_parent; break;
        case Settings: page = GeneralMenu; break;
        case DecimalPlaces: page = Settings; break;
        case Favourites: page = favourite_parent; break;
        case ToolForm: page = tool_parent; break;
        case ToolOutput: page = ToolForm; break;
        case CalcHistory: page = Prompt; break;
        case CalcExtras: page = CalcHistory; break;
        case Shortcuts: case History: page = GeneralMenu; break;
        case HistoryResult: page = History; break;
        case Reading: page = reading_parent; break;
        case Search: page = search_parent; break;
        case RelatedEquations:
            restore_related_reading();
            break;
        default: break;
    }
}

static void insert_toolbox_example(const char *example) {
    if (!example) {
        char previous[EXPRESSION_SIZE+2];
        snprintf(previous,sizeof(previous),"(%s)",*ans ? ans : "0");
        insert(&prompt,previous);
        page = Prompt;
        return;
    }
    int start = selection_start(&prompt);
    int end = selection_end(&prompt);
    if (strlen(prompt.text) - (size_t)(end-start) + strlen(example) >= sizeof(prompt.text)) return;
    insert(&prompt, example);
    const char *first = strchr(example, '(');
    if (first && first[1] && first[1] != ')') {
        const char *last = first+1+strcspn(first+1,",)");
        prompt.anchor = start+(int)(first+1-example);
        prompt.cursor = start+(int)(last-example);
    }
    page = Prompt;
}

static void choose(void) {
    switch (page) {
        case Toolbox:
            if (course_list_selection.row == 1) { begin_search(false); break; }
            if (!course_list_selection.row) {
                open_favourites(CoursePins, Toolbox);
                break;
            }
            course_selection = (Selection){course_list_selection.row - 2, 0};
            chapter_selection = (Selection){0};
            page = Chapters;
            break;
        case Chapters:
            topic_selection = (Selection){0};
            topics_parent = Chapters;
            page = Topics;
            break;
        case Topics:
            if (!topic()->method) begin_read(topic()->title, topic()->course);
            else {
                topic_action = (Selection){0};
                page = TopicMenu;
            }
            break;
        case TopicMenu: {
            const Topic *item = topic();
            int row = topic_action.row;
            if (row == 0) begin_read(item->title, item->detail->notes);
            else if (row == 1) begin_read(item->title, item->method);
            else if (row == 2 && item->labels[0]) form_for(item->operation, item, TopicMenu);
            else {
                example_selection = (Selection){0};
                page = Examples;
            }
            break;
        }
        case Examples: {
            const Topic *item = topic();
            if (example_selection.row > 0) {
                const WorkedExample *example = &item->detail->examples[example_selection.row - 1];
                begin_read(example->title, example->working);
            } else if (item->example) begin_read(item->title, item->example);
            else {
                form_for(item->operation, item, Examples);
                submit_form(true);
            }
            break;
        }
        case GeneralMenu:
            switch (general_selection.row) {
                case MenuCourses:
                    if (general_parent == Toolbox) general_parent = toolbox_parent;
                    toolbox_parent = GeneralMenu;
                    course_list_selection = (Selection){0};
                    page = Toolbox;
                    break;
                case MenuEquations:
                    if (general_parent == CasMenu) general_parent = cas_parent;
                    cas_parent = GeneralMenu;
                    cas_selection = (Selection){0};
                    page = CasMenu;
                    break;
                case MenuNewSession: session_name = (Field){0}; session_error = NULL; page = SessionName; break;
                case MenuOpenSession: session_selection = (Selection){active_session,0}; page = SessionList; break;
                case MenuHistory: history_selection = (Selection){0}; page = History; break;
                case MenuShortcuts: shortcuts_offset = 0; page = Shortcuts; break;
                case MenuPreferences: settings_selection = (Selection){0}; page = Settings; break;
                case MenuAbout: page = About; break;
            }
            break;
        case SessionList:
            if (open_session(session_selection.row)) {
                general_active = false;
                session_autosave();
            }
            break;
        case CasMenu:
            switch (cas_selection.row) {
                case CasFavourites: equation_favourite_selection = (Selection){0}; page = EquationFavourites; break;
                case CasSearch: begin_search(true); break;
                case CasPascal: open_pascal(); break;
                case CasFunctionToolbox: function_group = (Selection){0}; page = FunctionGroups; break;
                case CasPhysics: case CasChemistry:
                    chemistry_sheet = cas_selection.row == CasChemistry;
                    favourite_origin = equation_from_related = false;
                    equation_parent = PhysicsList;
                    physics_list_selection = (Selection){0};
                    page = PhysicsList;
                    break;
                case CasOrganic:
                    organic_family = (Selection){0};
                    page = OrganicFamilies;
                    break;
                case CasUnits:
                    unit_group = (Selection){0};
                    set_field(&unit_input, "", false);
                    page = UnitGroups;
                    break;
                case CasRearrange: open_tool(PhysicsRearrange); break;
                case CasTrig: open_tool(TrigSolver); break;
                case CasTriangle: open_tool(TriangleSolver); break;
                default: form_for(cas_menu_operation(cas_selection.row), NULL, CasMenu); break;
            }
            break;
        case FunctionGroups:
            function_item = (Selection){0};
            page = FunctionItems;
            break;
        case FunctionItems:
            insert_toolbox_example(function_groups[function_group.row].items[function_item.row].example);
            break;
        case OrganicFamilies:
            organic_choice = (Selection){0};
            page = OrganicList;
            break;
        case OrganicTopicList:
            organic_topic_stage = 0;
            page = OrganicTopicDetail;
            break;
        case OrganicList:
            organic_reference_stage = 0;
            page = OrganicDetail;
            break;
        case EquationFavourites:
            open_favourites(equation_favourite_selection.row == 0 ? PhysicsPins : ChemistryPins, EquationFavourites);
            break;
        case Favourites:
            if (favourite_index(favourite_selection.row) >= 0) open_favourite();
            break;
        case DecimalPlaces:
            decimal_places = decimal_selection.row;
            session_autosave();
            if (general_parent == CalcExtras && calc_count) prepare_calc_extras();
            page = Settings;
            break;
        case UnitGroups:
            unit_from = (Selection){0};
            page = UnitFrom;
            break;
        case UnitFrom:
            unit_to = (Selection){unit_from.row == 0 ? 1 : 0, 0};
            page = UnitTo;
            break;
        case UnitTo:
            unit_input_error = false;
            page = UnitValue;
            break;
        case RelatedEquations:
            open_search_match(&related_matches[related_selection.row]);
            break;
        case PhysicsList:
            if (physics_list_selection.row == count_for(PhysicsList) - 1) begin_search(true);
            else if (!physics_list_selection.row) open_favourites(chemistry_sheet ? ChemistryPins : PhysicsPins, PhysicsList);
            else {
                physics_selection = (Selection){physics_list_selection.row - 1, 0};
                equation_parent = PhysicsList;
                equation_from_related = false;
                open_equation();
            }
            break;
        case PhysicsSubjects:
            physics_focus = physics_first = 0;
            science_work.answer[0] = 0;
            page = PhysicsForm;
            break;
        case History:
            if (history_count) {
                history_offset = 0;
                page = HistoryResult;
            }
            break;
        case Settings:
            if (settings_selection.row == 0) degrees = !degrees;
            if (settings_selection.row == 1) decimal = !decimal;
            if (settings_selection.row == 2) show_steps = !show_steps;
            if (settings_selection.row < 3) session_autosave();
            if (settings_selection.row == 3) begin_read("CAS help", cas_help);
#ifndef NUMAI_TELAVIV_THEME
            if (settings_selection.row == 5) toggle_os_theme(session_store);
#endif
            if (settings_selection.row == 4) {
                decimal_selection = (Selection){decimal_places,0};
                page = DecimalPlaces;
            }
            break;
        default: break;
    }
}

static const char *key_text(int key) {
    static const char *const keys[53] = {
        [eadk_key_xnt] = "x", [eadk_key_exp] = "exp(", [eadk_key_ln] = "ln(",
        [eadk_key_log] = "log(", [eadk_key_imaginary] = "i", [eadk_key_comma] = ",", [eadk_key_power] = "^",
        [eadk_key_sine] = "sin(", [eadk_key_cosine] = "cos(", [eadk_key_tangent] = "tan(",
        [eadk_key_pi] = "pi", [eadk_key_sqrt] = "sqrt(", [eadk_key_square] = "^2",
        [eadk_key_seven] = "7", [eadk_key_eight] = "8", [eadk_key_nine] = "9",
        [eadk_key_left_parenthesis] = "(", [eadk_key_right_parenthesis] = ")",
        [eadk_key_four] = "4", [eadk_key_five] = "5", [eadk_key_six] = "6",
        [eadk_key_multiplication] = "*", [eadk_key_division] = "/",
        [eadk_key_one] = "1", [eadk_key_two] = "2", [eadk_key_three] = "3",
        [eadk_key_plus] = "+", [eadk_key_minus] = "-", [eadk_key_zero] = "0",
        [eadk_key_dot] = ".", [eadk_key_ee] = "e"
    };
    return key >= 0 && key < 53 ? keys[key] : NULL;
}

static const char *shift_text(int key) {
    switch (key) {
        case eadk_key_exp: return "[";
        case eadk_key_ln: return "]";
        case eadk_key_log: return "{";
        case eadk_key_imaginary: return "}";
        case eadk_key_comma: return "_";
        case eadk_key_power: return "->";
        case eadk_key_sine: return "asin(";
        case eadk_key_cosine: return "acos(";
        case eadk_key_tangent: return "atan(";
        case eadk_key_pi: return "=";
        case eadk_key_sqrt: return "<";
        case eadk_key_square: return ">";
        default: return NULL;
    }
}

static char alpha_character(int key, bool capitals) {
    static const char letters[] = "abcdefghijklmnopq\0rstuv\0wxyz";
    if (key >= eadk_key_exp && key <= eadk_key_plus) {
        char letter = letters[key - eadk_key_exp];
        return capitals ? (char)toupper((unsigned char)letter) : letter;
    }
    switch (key) {
        case eadk_key_var: return ';';
        case eadk_key_toolbox: return '"';
        case eadk_key_backspace: return alpha == AlphaLocked ? '\0' : '%';
        case eadk_key_minus: return ' ';
        case eadk_key_zero: return '?';
        case eadk_key_dot: return '!';
        default: return '\0';
    }
}

static void edit(Field *field, int key, bool shifted, bool alphabetic, char letter) {
    int from = selection_start(field), to = selection_end(field);
    bool calculation = field == &prompt && page == Prompt;
    if (letter) {
        const char text[] = {letter, 0};
        insert(field, text);
        return;
    }
    bool function = shifted && !alphabetic;
    if (key <= eadk_key_right && (function || key == eadk_key_left || key == eadk_key_right)) {
        int end = (int)strlen(field->text);
        if (!function && from != to) {
            field->anchor = field->cursor;
            return;
        }
        if (key == eadk_key_up) field->cursor = 0;
        if (key == eadk_key_down) field->cursor = end;
        if (key == eadk_key_left && field->cursor > 0) field->cursor--;
        if (key == eadk_key_right && field->cursor < end) field->cursor++;
        if (!function) field->anchor = field->cursor;
        return;
    }
    if (key == eadk_key_backspace) {
        if (to > from) replace_range(field, from, to, "");
        else if (function) {
            if (field->text[field->cursor])
                replace_range(field, field->cursor, (int)strlen(field->text), "");
            else set_field(field, "", false);
        } else if (field->cursor > 0) {
            bool empty_group = calculation && field->text[from - 1] == '(' && field->text[from] == ')';
            replace_range(field, from - 1, from + empty_group, "");
        }
        return;
    }
    if (function && (key == eadk_key_xnt || key == eadk_key_var)) {
        if (to > from) {
            snprintf(clipboard, sizeof(clipboard), "%.*s", to - from, field->text + from);
            if (key == eadk_key_xnt) replace_range(field, from, to, "");
        } else if (key == eadk_key_var && page == Result && !*field->text &&
                   solution.ok && strlen(solution.answer) < sizeof(clipboard)) strcpy(clipboard, solution.answer);
        return;
    }
    if (function && key == eadk_key_toolbox) {
        if (*clipboard) insert(field, clipboard);
        return;
    }
    const char *text = function ? shift_text(key) : NULL;
    char previous[EXPRESSION_SIZE + 2];
    if (key == eadk_key_ans && *ans) {
        snprintf(previous, sizeof(previous), "(%s)", ans);
        text = previous;
    }
    if (!text) text = key_text(key);
    if (!text) return;
    if (calculation && !strcmp(text, ")") && from == to && field->text[to] == ')') {
        field->cursor = field->anchor = to + 1;
        return;
    }
    size_t length = strlen(text);
    if (calculation && length && text[length - 1] == '(') {
        char pair[EXPRESSION_SIZE];
        if ((size_t)from + length + 1 + strlen(field->text + to) >= sizeof(field->text)) return;
        memcpy(pair, text, length);
        pair[length] = ')';
        pair[length + 1] = '\0';
        insert(field, pair);
        field->cursor--;
        field->anchor = field->cursor;
    } else insert(field, text);
}

static void submit_conversion(void) {
    finish_parentheses(&unit_input);
    double value, result;
    const Unit *units = selected_unit_group()->units;
    const Unit *from = &units[unit_from.row], *to = &units[unit_to.row];
    unit_input_error = !cas_read_number(unit_input.text, &value) || !unit_convert(value, from, to, &result);
    if (unit_input_error) return;
    snprintf(unit_number, sizeof(unit_number), "%.12g", result);
    snprintf(unit_expression, sizeof(unit_expression), "%.12g %s", value, from->symbol);
    unit_working(unit_work, sizeof(unit_work), value, from, to, result);
    unit_copied = false;
    Solution converted = {.ok = true};
    snprintf(converted.steps, sizeof(converted.steps), "%s", unit_work);
    snprintf(converted.answer, sizeof(converted.answer), "%s %s", unit_number, to->symbol);
    record(history, &history_count, HISTORY_LIMIT, unit_expression, Calculate, "Unit conversions", &converted);
    history[0].reuse = (ReuseData){.kind=ReuseUnit,.id=unit_group.row,.subject=unit_from.row,
                                 .topic=unit_to.row,.count=1,.degrees=degrees};
    snprintf(history[0].reuse.inputs[0], EXPRESSION_SIZE, "%s", unit_input.text);
    session_autosave();
    page = UnitResult;
}

static void open_calculation_history(void) {
    calc_first=calc_row=0;
    calc_column=default_calc_column(&calculations[0]);
    page=CalcHistory;
}

static void handle_calculation_history(int key,bool copy) {
    if (key==eadk_key_up || key==eadk_key_down) {
        if (key==eadk_key_down && calc_row==0) { page=Prompt;return; }
        int row=calc_row+(key==eadk_key_up?1:-1);
        if (row<calc_count) {
            calc_row=row;
            calc_column=default_calc_column(&calculations[calc_row]);
        }
        return;
    }
    const CalcEntry *item=&calculations[calc_row];
    if (key==eadk_key_left || key==eadk_key_right) {
        int step=key==eadk_key_left?-1:1;
        for (int next=calc_column+step;next>=CalcInputColumn && next<=CalcDotsColumn;next+=step) {
            if (!calc_column_available(item,next)) continue;
            calc_column=next;
            break;
        }
        return;
    }
    if (key!=eadk_key_ok && key!=eadk_key_exe && !copy) return;
    if (calc_column==CalcDotsColumn) {
        if (!copy) {
            prepare_calc_extras();
            if (extras_count) page=CalcExtras;
        }
        return;
    }
    char rendered[32];
    const char *value=item->input;
    if (calc_column==CalcExactColumn) value=item->result.exact;
    if (calc_column==CalcDecimalColumn) {
        format_calc_decimal(rendered,sizeof(rendered),item->result.value);
        value=rendered;
    }
    if (copy) snprintf(clipboard,sizeof(clipboard),"%s",value);
    else {
        insert(&prompt,value);
        page=Prompt;
    }
}

static void create_session(void) {
    const char *name = session_name.text;
    size_t length = strlen(name);
    if (!valid_session_name(name, length)) {
        session_error = "Use 1 to 23 letters, digits or _.";
        return;
    }
    for (int i = 0; i < session_count; i++) {
        if (!strcmp(session_names[i], name)) {
            session_error = "That session already exists.";
            return;
        }
    }
    if (session_count == SESSION_LIMIT) {
        session_error = "The four session slots are full.";
        return;
    }
    if (!session_store.records) {
        session_error = "Python storage is unavailable.";
        return;
    }
    if (session_dirty && !save_active_session()) {
        session_error = "Save current session before switching.";
        return;
    }
    {
        char file[SESSION_NAME_SIZE + 11];
        session_filename(file, name);
        size_t position = 0;
        ScriptRecord record;
        while (script_record_next(session_store, &position, &record)) {
            if (strcmp(record.name, file)) continue;
            session_error = "That Python script already exists.";
            return;
        }
        if (sizeof(session_script) + strlen(file) + 6 > session_store.capacity - position) {
            session_error = "Python storage is full.";
            return;
        }
    }
    memcpy(session_names[session_count], name, length + 1);
    if (!open_session(session_count)) return;
    session_count++;
    general_active = false;
    session_autosave();
}

static int menu_shortcut(int key, bool shifted, bool alphabetic, char letter) {
    if (alphabetic) {
        int lower = tolower((unsigned char)letter);
        return lower >= 'a' && lower <= 'z' ? 9 + lower - 'a' : -1;
    }
    const char *text = shifted ? NULL : key_text(key);
    return text && text[0] >= '1' && text[0] <= '9' && !text[1] ? text[0] - '1' : -1;
}

static void open_organic_topic(void) {
    OrganicTopic target = organic_entry_topic(selected_organic_entry());
    const char *section = organic_topic_sections[target];
    size_t length = strlen(section);
    for (int i = 0; i < course_count; i++) {
        if (strcmp(courses[i].code, "8462")) continue;
        for (int j = 0; j < courses[i].count; j++) {
            const Chapter *chapter = &courses[i].chapters[j];
            for (int k = 0; k < chapter->count; k++) {
                const Topic *item = &chapter->topics[k];
                if (strcmp(item->title, organic_topic_titles[target]) ||
                    strncmp(item->course, section, length) || item->course[length] != '\n') continue;
                course_selection = (Selection){i,0};
                chapter_selection = (Selection){j,0};
                topic_selection = (Selection){k,0};
                begin_read(item->title, item->course);
                return;
            }
        }
    }
}

static bool handle_key(int key, bool shifted, bool alphabetic) {
    pin_notice = NULL;
    if (key == eadk_key_ans && alphabetic) {
        if (session_dirty) session_autosave();
        page = Prompt;
        general_active = false;
        shift = false;
        alpha = AlphaOff;
        favourite_origin = equation_from_related = false;
        return true;
    }
    if (key == eadk_key_xnt && alphabetic) return true;
    if (key == eadk_key_exe && shifted) {
        if (general_active) {
            page = general_parent;
            general_active = false;
        } else {
            general_parent = page;
            general_active = true;
            general_selection = (Selection){0};
            page = GeneralMenu;
        }
        return true;
    }
    char letter = alphabetic ? alpha_character(key, shifted) : '\0';
    bool function = shifted && !alphabetic;
    if (page == Search) {
        if (key == eadk_key_back) back();
        else if (key == eadk_key_up && search_selection.row > 0) search_selection.row--;
        else if (key == eadk_key_down && search_selection.row + 1 < search_count) search_selection.row++;
        else if (key == eadk_key_ok || key == eadk_key_exe) {
            if (search_count) open_search_match(&search_matches[search_selection.row]);
        } else if (key != eadk_key_up && key != eadk_key_down) {
            edit(&search_query, key, shifted, alphabetic, letter);
            refresh_search();
        }
        return true;
    }
    if (key == eadk_key_var && !function && !alphabetic && reading_is_topic()) {
        find_related();
        if (related_count) {
            related_parent = page;
            related_read_content = read_content;
            related_read_title = read_title;
            related_reading_parent = reading_parent;
            related_read_offset = read_offset;
            related_topic = (SearchMatch){course_selection.row,chapter_selection.row,topic_selection.row,false,false};
            related_selection = (Selection){0};
            page = RelatedEquations;
            if (related_count == 1) open_search_match(&related_matches[0]);
        } else pin_notice = "No related equation sheet entries.";
        return true;
    }
    if (!function && !alphabetic &&
        ((key == eadk_key_toolbox && page == Toolbox) ||
         (key == eadk_key_var && (page == CasMenu || page == PhysicsList)))) {
        begin_search(page != Toolbox);
        return true;
    }
    if (page == HistoryResult && (key == eadk_key_exe || key == eadk_key_ok)) {
        reuse_history();
        return true;
    }
    if (page == PascalBounds || page == PascalDiagram) {
        handle_pascal(key, shifted, alphabetic, letter);
        return true;
    }
    if (page == SessionName) {
        if (key == eadk_key_back) back();
        else if (key == eadk_key_exe || key == eadk_key_ok) create_session();
        else {
            session_error = NULL;
            edit(&session_name, key, shifted, alphabetic, letter);
        }
        return true;
    }
    if (function && key == eadk_key_var && pin_current()) return true;
    if (page == CalcHistory && function && key == eadk_key_var) {
        handle_calculation_history(key,true);
        return true;
    }
    if (page == UnitResult && function && key == eadk_key_var) {
        strcpy(clipboard, unit_number);
        unit_copied = true;
        return true;
    }
    Field *field = page == PhysicsForm ? &physics_fields[physics_slot(physics_focus)] :
                   page == UnitValue ? &unit_input :
                   (page == Form || page == ToolForm) ? &forms[active_field] :
                   (page == Prompt || page == Result) ? &prompt : NULL;
    if (field && (letter || (function && (key <= eadk_key_right || key == eadk_key_xnt ||
                                          key == eadk_key_var || key == eadk_key_toolbox)))) {
        edit(field, key, shifted, alphabetic, letter);
        if (page == PhysicsForm) science_work.answer[0] = 0;
        if (page == UnitValue) unit_input_error = false;
        return true;
    }
    int shortcut = menu_shortcut(key, shifted, alphabetic, letter);
    Selection *selection = selection_for(page);
    if (selection) {
        int count = count_for(page);
        if (!shifted && !alphabetic && key == eadk_key_zero && count > MenuShortcutCount) {
            int next = shortcut_group_start(selection->row) + MenuShortcutCount;
            *selection = (Selection){next < count ? next : 0, next < count ? next : 0};
            return true;
        }
        if (shortcut >= 0) {
            int row = shortcut_group_start(selection->row) + shortcut;
            if (row < count) {
                selection->row = row;
                choose();
            }
            return true;
        }
    }
    if (letter || (function && (key == eadk_key_var || key == eadk_key_toolbox))) return true;

    if (key == eadk_key_back) {
        if (page == Prompt) {
            if (*prompt.text) set_field(&prompt,"",false);
            else if (!calc_count) return false;
            return true;
        }
        back();
        return true;
    }
    if ((key == eadk_key_toolbox || key == eadk_key_var) &&
        (page == Prompt || page == Result || page == Toolbox || page == CasMenu || page == CalcHistory)) {
        Page target = key == eadk_key_toolbox ? Toolbox : CasMenu;
        if (page == target) back();
        else {
            if (target == CasMenu) {
                cas_selection = (Selection){0};
                cas_parent = Prompt;
            } else {
                course_list_selection = (Selection){0};
                toolbox_parent = Prompt;
            }
            page = target;
        }
        return true;
    }
    if (page == CalcHistory) {
        handle_calculation_history(key,false);
        return true;
    }
    if (page == CalcExtras) {
        if (shortcut >= 0 && shortcut < extras_count) extras_row = shortcut;
        if (key == eadk_key_up && extras_row>0) extras_row--;
        else if (key == eadk_key_down && extras_row+1<extras_count) extras_row++;
        else if (key == eadk_key_left || key == eadk_key_right)
            extras_row = menu_page_row(calc_extras_page(), extras_row, extras_count, key);
        else if ((key==eadk_key_ok || key==eadk_key_exe ||
                  (shortcut >= 0 && shortcut < extras_count)) && *extra_results[extras_row].reuse) {
            insert(&prompt,extra_results[extras_row].reuse);
            page=Prompt;
        }
        return true;
    }
    if (page == Shortcuts) {
        if (key == eadk_key_up && shortcuts_offset > 0) shortcuts_offset--;
        else if (key == eadk_key_down && shortcuts_offset < SHORTCUT_COUNT - SHORTCUT_ROWS) shortcuts_offset++;
        return true;
    }
    if (selection) {
        int count = count_for(page);
        if (key == eadk_key_up && selection->row > 0) selection->row--;
        else if (key == eadk_key_down && selection->row + 1 < count) selection->row++;
        else if (count && (key == eadk_key_ok || key == eadk_key_exe)) choose();
        else if (count && (key == eadk_key_left || key == eadk_key_right)) {
            MenuPage current = menu_page(page, count, selection->row);
            selection->row = menu_page_row(current, selection->row, count, key);
        }
        return true;
    }
    if (page == OrganicDetail || page == OrganicTopicDetail) {
        int entry = selected_organic_entry();
        bool reaction = entry >= OrganicReactionFirst;
        int *stage = page == OrganicTopicDetail ? &organic_topic_stage : &organic_reference_stage;
        if (key == eadk_key_toolbox || (!reaction && (key == eadk_key_ok || key == eadk_key_exe))) {
            if (page == OrganicTopicDetail) page = Reading;
            else open_organic_topic();
        } else if (reaction) {
            int last = organic_reactions[entry - OrganicReactionFirst].stage_count;
            if (key == eadk_key_left && *stage > 0) (*stage)--;
            if ((key == eadk_key_right || key == eadk_key_ok || key == eadk_key_exe) &&
                *stage < last) (*stage)++;
        }
        return true;
    }
    if (page == PhysicsDetail) {
        if (key == eadk_key_up || key == eadk_key_down)
            physics_offset += key == eadk_key_up ? -1 : 1;
        else if (key == eadk_key_toolbox) open_physics_topic();
        else if (key == eadk_key_ok || key == eadk_key_exe) page = PhysicsSubjects;
        return true;
    }
    if (page == PhysicsForm) {
        int count = equation()->count - 1;
        if (key == eadk_key_up && physics_focus > 0) physics_focus--;
        else if (key == eadk_key_down && physics_focus + 1 < count) physics_focus++;
        else if (key == eadk_key_exe || key == eadk_key_ok) {
            const char *values[SCIENCE_VARIABLES] = {0};
            for (int i = 0; i < count; i++) {
                int slot = physics_slot(i);
                finish_parentheses(&physics_fields[slot]);
                values[slot] = physics_fields[slot].text;
            }
            physics_answer_ok = physics_solve(equation(), science_subject(physics_subject.row), values, &science_work);
            Solution worked = {.ok = physics_answer_ok};
            snprintf(worked.steps, sizeof(worked.steps), "%.150s\n%.150s\n%.195s",
                     science_work.conversions, science_work.steps, science_work.substituted);
            snprintf(worked.answer, sizeof(worked.answer), "%s", science_work.answer);
            record(history, &history_count, HISTORY_LIMIT, equation()->title, Calculate, equation()->title, &worked);
            ReuseData *reuse = &history[0].reuse;
            *reuse = (ReuseData){.kind=ReuseScience,.id=physics_selection.row,
                                .subject=physics_subject.row,.course=chemistry_sheet,
                                .count=equation()->count,.degrees=degrees};
            for (int i = 0; i < equation()->count; i++)
                memcpy(reuse->inputs[i], physics_fields[i].text, EXPRESSION_SIZE);
            session_autosave();
            if (*science_work.substituted) {
                science_result_offset = 0;
                page = ScienceResult;
            }
        } else if (key != eadk_key_up && key != eadk_key_down) {
            edit(&physics_fields[physics_slot(physics_focus)], key, shifted, alphabetic, letter);
            if (key != eadk_key_left && key != eadk_key_right) science_work.answer[0] = 0;
        }
        return true;
    }
    if (page == ScienceResult) {
        if (key == eadk_key_up || key == eadk_key_down)
            science_result_offset += key == eadk_key_up ? -1 : 1;
        return true;
    }
    if (page == UnitValue) {
        if (key == eadk_key_exe || key == eadk_key_ok) submit_conversion();
        else {
            edit(&unit_input, key, shifted, alphabetic, letter);
            unit_input_error = false;
        }
        return true;
    }
    if (page == UnitResult) return true;
    if (page == ToolForm) {
        if (key == eadk_key_up && active_field > 0) active_field--;
        else if (key == eadk_key_down && active_field+1 < field_count) active_field++;
        else if (key == eadk_key_ok || key == eadk_key_exe) submit_tool();
        else if (key != eadk_key_up && key != eadk_key_down)
            edit(&forms[active_field],key,shifted,alphabetic,letter);
        return true;
    }
    if (page == ToolOutput || page == HistoryResult) {
        if (key == eadk_key_up || key == eadk_key_down) {
            int *offset = page == ToolOutput ? &tool_offset : &history_offset;
            *offset += key == eadk_key_up ? -1 : 1;
        }
        return true;
    }
    if (page == Reading || page == Result) {
        if (key == eadk_key_up || key == eadk_key_down) {
            read_offset += key == eadk_key_up ? -1 : 1;
            return true;
        }
        if (page == Reading) {
            if (key == eadk_key_ok || key == eadk_key_exe) {
                OrganicTopic target = reading_organic_topic();
                if (target) {
                    organic_course_topic = target;
                    organic_topic_choice = (Selection){0};
                    page = OrganicTopicList;
                }
            } else if (key == eadk_key_toolbox && reading_parent == OrganicDetail) {
                topics_parent = OrganicDetail;
                page = Topics;
            }
            return true;
        }
    }
    if (page == Form) {
        if (key == eadk_key_up && active_field > 0) active_field--;
        else if (key == eadk_key_down && active_field + 1 < field_count) active_field++;
        else if (key == eadk_key_exe || key == eadk_key_ok) submit_form(false);
        else edit(&forms[active_field], key, shifted, alphabetic, letter);
        return true;
    }
    if (key == eadk_key_exe || key == eadk_key_ok) submit_prompt();
    else if (key == eadk_key_up && page == Prompt && calc_count) open_calculation_history();
    else if (key == eadk_key_up && page == Prompt && has_result) {
        result_parent = Prompt;
        page = Result;
    }
    else edit(&prompt, key, shifted, alphabetic, letter);
    return true;
}

static bool repeats(int key) {
    return (key >= eadk_key_left && key <= eadk_key_right) || key == eadk_key_backspace;
}

int main(void) {
    read_launch_palette();
    load_sessions();
    load_palette(session_store);
    eadk_keyboard_state_t previous = eadk_keyboard_scan();
    const uint64_t shift_bit = UINT64_C(1) << eadk_key_shift;
    const uint64_t alpha_bit = UINT64_C(1) << eadk_key_alpha;
    int repeat_key = -1, repeat_ticks = 0;
    bool repeat_shift = false, repeat_alpha = false, used_shift = false, used_alpha = false;
    draw();
    for (;;) {
        eadk_keyboard_state_t state = eadk_keyboard_scan();
        eadk_keyboard_state_t pressed = state & ~previous;
        previous = state;
        if (eadk_keyboard_key_down(pressed, eadk_key_home)) return 0;

        bool redraw = false;
        if (used_shift && !(state & shift_bit)) {
            used_shift = shift = false;
            redraw = true;
        }
        if (used_alpha && !(state & alpha_bit)) {
            used_alpha = false;
            if (alpha != AlphaLocked) alpha = AlphaOff;
            redraw = true;
        }
        if (pressed & shift_bit) {
            shift = !shift;
            redraw = true;
        }
        if (pressed & alpha_bit) {
            alpha = (alpha + 1) % 3;
            if (alpha == AlphaOff) shift = false;
            redraw = true;
        }
        pressed &= ~(shift_bit | alpha_bit);

        if (repeat_key >= 0 && eadk_keyboard_key_down(state, (eadk_key_t)repeat_key)) {
            if (repeat_shift != (shift || (state & shift_bit)) ||
                repeat_alpha != (alpha != AlphaOff || (state & alpha_bit))) repeat_key = -1;
            else if (++repeat_ticks >= 22 && (repeat_ticks - 22) % 4 == 0) {
                handle_key(repeat_key, repeat_shift, repeat_alpha);
                redraw = true;
            }
        } else repeat_key = -1;

        for (int key = 0; pressed && key <= eadk_key_exe; key++) {
            if (!eadk_keyboard_key_down(pressed, (eadk_key_t)key)) continue;
            bool shifted = shift || (state & shift_bit);
            bool alphabetic = alpha != AlphaOff || (state & alpha_bit);
            if (!handle_key(key, shifted, alphabetic)) return 0;
            used_shift = (state & shift_bit) != 0;
            used_alpha = (state & alpha_bit) != 0;
            if (alpha != AlphaLocked) {
                if (!used_shift) shift = false;
                if (!used_alpha) alpha = AlphaOff;
            }
            if (repeats(key) && !(selection_for(page) && (key == eadk_key_left || key == eadk_key_right))) {
                repeat_key = key;
                repeat_ticks = 0;
                repeat_shift = shifted;
                repeat_alpha = alphabetic;
            }
            redraw = true;
        }
        if (redraw) draw();
        eadk_timing_msleep(15);
    }
}
