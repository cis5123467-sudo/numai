typedef struct {
    eadk_color_t background, text, secondary, panel, border, header, selection,
                 accent, history, focus, modal, plot, header_text, modal_text;
} NumaiPalette;

#ifdef NUMAI_TELAVIV_THEME
#define TELAVIV_RGB565(rgb) (((rgb) >> 8 & 0xf800u) | ((rgb) >> 5 & 0x07e0u) | ((rgb) >> 3 & 0x001fu))

// Roles use Telaviv OS's Escher light theme and flag-blue palette.
static const NumaiPalette default_palette = {
    .background = TELAVIV_RGB565(0xffffff),
    .text = TELAVIV_RGB565(0x000000),
    .secondary = TELAVIV_RGB565(0x4f6c85),
    .panel = TELAVIV_RGB565(0xf4f9fd),
    .border = TELAVIV_RGB565(0xd3e2ee),
    .header = TELAVIV_RGB565(0x0038b8),
    .selection = TELAVIV_RGB565(0xd6e3ff),
    .accent = TELAVIV_RGB565(0x0038b8),
    .history = TELAVIV_RGB565(0xf3f6fc),
    .focus = TELAVIV_RGB565(0xa9c2f5),
    .modal = TELAVIV_RGB565(0x1f3f8a),
    .plot = TELAVIV_RGB565(0x0038b8),
    .header_text = TELAVIV_RGB565(0xffffff),
    .modal_text = TELAVIV_RGB565(0xffffff),
};
#else
static const NumaiPalette default_palette = {
    0xffff, 0x2104, 0x6b4d, 0xef7d, 0xd6ba, 0xfda6, 0xffb8,
    0x32b8, 0xf7bf, 0xd6bc, 0x630e, 0xe9a7, 0xffff, 0xffff
};
static NumaiPalette system_palette;
static bool follow_os_theme = true, system_palette_available;
#endif
static NumaiPalette palette;

#define White (palette.background)
#define Ink (palette.text)
#define Grey (palette.secondary)
#define Light (palette.panel)
#define Line (palette.border)
#define Gold (palette.header)
#define PaleGold (palette.selection)
#define Blue (palette.accent)
#define HistoryTint (palette.history)
#define FocusTint (palette.focus)
#define ModalBar (palette.modal)
#define PlotRed (palette.plot)
#define HeaderInk (palette.header_text)
#define ModalInk (palette.modal_text)

#ifdef NUMAI_TELAVIV_THEME
static void read_launch_palette(void) {}
static void load_palette(ScriptStore store) {
    (void)store;
    palette = default_palette;
}
#else
static void apply_palette(void) {
    palette = follow_os_theme && system_palette_available ? system_palette : default_palette;
}

static void read_launch_palette(void) {
#if PLATFORM_DEVICE
    uintptr_t code = (uintptr_t)&calculator_script_store;
    if (code < 0x90590000u || code >= 0x907f0000u) return;
    const uint32_t *header = (const uint32_t *)0x90420000u;
    if (header[0] != 0xdec0edfeu || header[11] != 0xdec0edfeu ||
        header[8] != 0x24037000u || header[7] > header[8] - 64) return;

    // The firmware leaves this data at the end of the app heap. Read it
    // before any operation that could allocate from that heap.
    volatile uint16_t *launch = (volatile uint16_t *)(header[8] - 64);
    if (launch[0] != 0x4e41 || launch[1] != 0x4932 || launch[2] != sizeof(system_palette)) return;
    uint16_t colors[sizeof(system_palette) / sizeof(uint16_t)];
    for (size_t i = 0; i < sizeof(colors) / sizeof(*colors); ++i) colors[i] = launch[3+i];
    launch[0] = 0;
    memcpy(&system_palette, colors, sizeof(colors));
    system_palette_available = true;
#endif
}

static void load_palette(ScriptStore store) {
    size_t position = 0;
    ScriptRecord record;
    while (script_record_next(store, &position, &record)) {
        if (!strcmp(record.name, "numaipref.sys") && record.size == sizeof("NUMAIPREF1:0") &&
            !memcmp(record.source, "NUMAIPREF1:", 11) && record.source[12] == '\0') {
            follow_os_theme = record.source[11] != '0';
        }

    }
    apply_palette();
}

static void toggle_os_theme(ScriptStore store) {
    follow_os_theme = !follow_os_theme;
    const char *value = follow_os_theme ? "NUMAIPREF1:1" : "NUMAIPREF1:0";
    script_record_save(store, "numaipref.sys", "NUMAIPREF1:", value, sizeof("NUMAIPREF1:0"));
    apply_palette();
}
#endif
