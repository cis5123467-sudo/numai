/* Row 66 fits in uint64_t; the addition recurrence keeps every step exact. */
enum { PascalMaxRow = 66, PascalLabelWidth = 30, PascalRowHeight = 18,
       PascalTop = HEADER_HEIGHT + 8, PascalRowsVisible = (FOOTER - PascalTop) / PascalRowHeight };
static Field pascal_bounds[2];
static int pascal_focus, pascal_first, pascal_last, pascal_top_row, pascal_pan;
static const char *pascal_error;

static void open_pascal(void) {
    set_field(&pascal_bounds[0], "0", true);
    set_field(&pascal_bounds[1], "8", true);
    pascal_focus = 0;
    pascal_error = NULL;
    page = PascalBounds;
}

static int pascal_bound(const Field *field) {
    int n = 0;
    if (!field->text[0]) return -1;
    for (const char *digit = field->text; *digit; digit++) {
        if (*digit < '0' || *digit > '9') return -1;
        n = 10 * n + (*digit - '0');
        if (n > PascalMaxRow) return -1;
    }
    return n;
}

static void pascal_coefficients(int row, uint64_t coefficients[PascalMaxRow + 1]) {
    coefficients[0] = 1;
    for (int n = 1; n <= row; n++)
        for (int r = n; r > 0; r--) coefficients[r] += coefficients[r - 1];
}

static void pascal_digits(uint64_t value, char text[21]) {
    char *end = text + 20;
    *end = '\0';
    char *start = end;
    do {
        *--start = (char)('0' + value % 10);
        value /= 10;
    } while (value);
    memmove(text, start, (size_t)(end - start) + 1);
}

static int pascal_cell_width(void) {
    uint64_t coefficients[PascalMaxRow + 1] = {0};
    char widest[21];
    pascal_coefficients(pascal_last, coefficients);
    pascal_digits(coefficients[pascal_last / 2], widest);
    return ((int)strlen(widest) + 1) * CHAR_WIDTH + 1;
}

static int pascal_max_pan(int cell_width) {
    int extra = (pascal_last + 1) * cell_width - (320 - PascalLabelWidth);
    return extra > 0 ? (extra + 1) / 2 : 0;
}

static void draw_pascal_bounds(void) {
    header("Pascal's Triangle", NULL, false);
    string_at(8, HEADER_HEIGHT + 9, "Choose the rows to display (0-66).", Grey, White);
    for (int i = 0; i < 2; i++) {
        int y = HEADER_HEIGHT + 35 + i * 51;
        string_at(8, y, i ? "Last row" : "First row", i == pascal_focus ? Blue : Grey, White);
        entry(7, y + 16, 306, &pascal_bounds[i], NULL, i == pascal_focus);
    }
    if (pascal_error) string_at(8, HEADER_HEIGHT + 142, pascal_error, Blue, White);
    footer("UP/DOWN: field   OK: draw   BACK");
}

static void draw_pascal_diagram(void) {
    header("Pascal's Triangle", NULL, false);
    const int cell_width = pascal_cell_width();
    const int center = (320 + PascalLabelWidth) / 2 - pascal_pan;
    uint64_t coefficients[PascalMaxRow + 1] = {0};
    pascal_coefficients(pascal_top_row, coefficients);
    for (int i = 0; i < PascalRowsVisible && pascal_top_row + i <= pascal_last; i++) {
        int row = pascal_top_row + i, y = PascalTop + i * PascalRowHeight;
        eadk_color_t paper = i % 2 ? Light : White;
        rectangle(0, y, 320, PascalRowHeight, paper);
        char label[4];
        snprintf(label, sizeof(label), "%d", row);
        string_at(4, y + 2, label, Blue, paper);
        rectangle(PascalLabelWidth - 1, y, 1, PascalRowHeight, Line);
        for (int r = 0; r <= row; r++) {
            char number[21];
            int x = center + (2 * r - row) * cell_width / 2;
            if (x + cell_width / 2 <= PascalLabelWidth || x - cell_width / 2 >= 320) continue;
            pascal_digits(coefficients[r], number);
            int width = (int)strlen(number) * CHAR_WIDTH;
            int left = x - width / 2;
            if (left >= PascalLabelWidth && left + width <= 320)
                string_at(left, y + 2, number, Ink, paper);
        }
        if (row < pascal_last)
            for (int r = row + 1; r > 0; r--) coefficients[r] += coefficients[r - 1];
    }
    footer(pascal_max_pan(cell_width) ? "UP/DOWN: rows   LEFT/RIGHT: pan   BACK" :
                                      "UP/DOWN: rows   BACK: bounds");
}

static void handle_pascal(int key, bool shifted, bool alphabetic, char letter) {
    if (key == eadk_key_back) { back(); return; }
    if (page == PascalDiagram) {
        int limit = pascal_max_pan(pascal_cell_width());
        if (key == eadk_key_up && pascal_top_row > pascal_first) pascal_top_row--;
        if (key == eadk_key_down && pascal_top_row + PascalRowsVisible <= pascal_last) pascal_top_row++;
        if (key == eadk_key_left) pascal_pan -= 32;
        if (key == eadk_key_right) pascal_pan += 32;
        if (pascal_pan < -limit) pascal_pan = -limit;
        if (pascal_pan > limit) pascal_pan = limit;
        return;
    }
    if (key == eadk_key_up || key == eadk_key_down) {
        pascal_focus = key == eadk_key_down;
    } else if (key == eadk_key_ok || key == eadk_key_exe) {
        int first = pascal_bound(&pascal_bounds[0]), last = pascal_bound(&pascal_bounds[1]);
        if (first < 0 || last < 0) {
            pascal_error = "Enter whole row numbers from 0 to 66.";
            pascal_focus = first < 0 ? 0 : 1;
        } else if (first > last) {
            pascal_error = "First row must be at most the last.";
            pascal_focus = 1;
        } else {
            pascal_first = pascal_top_row = first;
            pascal_last = last;
            pascal_pan = 0;
            page = PascalDiagram;
        }
    } else {
        pascal_error = NULL;
        edit(&pascal_bounds[pascal_focus], key, shifted, alphabetic, letter);
    }
}
