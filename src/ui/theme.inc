typedef struct {
    eadk_color_t background, text, secondary, panel, border, header, selection,
                 accent, history, focus, modal, plot, header_text, modal_text;
} NumaiPalette;

static const NumaiPalette default_palette = {
    0xffff, 0x2104, 0x6b4d, 0xef7d, 0xd6ba, 0xfda6, 0xffb8,
    0x32b8, 0xf7bf, 0xd6bc, 0x630e, 0xe9a7, 0xffff, 0xffff
};
static NumaiPalette palette, system_palette;
static bool follow_os_theme = true, system_palette_available;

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

static void apply_palette(void) {
    palette = follow_os_theme && system_palette_available ? system_palette : default_palette;
}

static void load_palette(ScriptStore store) {
    size_t position = 0;
    ScriptRecord record;
    while (script_record_next(store, &position, &record)) {
        if (!strcmp(record.name, "numaipref.sys") && record.size == sizeof("NUMAIPREF1:0") &&
            !memcmp(record.source, "NUMAIPREF1:", 11) && record.source[12] == '\0') {
            follow_os_theme = record.source[11] != '0';
        }
#if PLATFORM_DEVICE
        // The launch record is scoped to Slot B. Consume its active byte so
        // an interrupted launch cannot pass a stale palette to the next app.
        uintptr_t code = (uintptr_t)&calculator_script_store;
        if (code >= 0x90400000u && code < 0x90800000u &&
            !strcmp(record.name, "numaipalette.sys") &&
            record.size == 5 + sizeof(system_palette) &&
            !memcmp(record.source, "NAI1", 4) && record.source[4] == 1) {
            memcpy(&system_palette, record.source + 5, sizeof(system_palette));
            ((char *)record.source)[4] = 0;
            system_palette_available = true;
        }
#endif
    }
    apply_palette();
}

static void toggle_os_theme(ScriptStore store) {
    follow_os_theme = !follow_os_theme;
    const char *value = follow_os_theme ? "NUMAIPREF1:1" : "NUMAIPREF1:0";
    script_record_save(store, "numaipref.sys", "NUMAIPREF1:", value, sizeof("NUMAIPREF1:0"));
    apply_palette();
}
