# NumAI for NumWorks

Revision notes, equation sheets, worked examples, scientific solvers and a CAS calculator in a native **320 × 240 NumWorks external app**. This is the **original NumAI project**; [NumAI for Casio](https://github.com/cis5123467-sudo/numai-casio) is its related Graph Math+ port.

Current release: **v0.1.4-r10**. The calculation screen uses native-sized Epsilon font glyphs, smooth parentheses that resize around their contents, and coloured input slots for unfinished fractions and powers. Target: **NumWorks N0120 running Epsilon 24.8.0 or 26.4.0**.

[Download the latest release](https://github.com/cis5123467-sudo/numai/releases/latest) · [Download v0.1.4-r10](https://github.com/cis5123467-sudo/numai/releases/download/0.1.4-r10/numai-0.1.4-r10.nwa) · [Detailed release notes](https://github.com/cis5123467-sudo/numai/releases/tag/0.1.4-r10) · [Report an issue](https://github.com/cis5123467-sudo/numai/issues)

Open the A-level maths Toolbox with **VAR → Right → Right → Toolbox**. Pick a function to insert an editable example into Calculation. The Toolbox includes numeric calculus, probability and distributions, number tools, trig and hyperbolic functions, angles and coordinate conversions, and mathematical constants. Numeric derivative and integral results are estimates. For scientific unit conversions, use **Unit conversions** on page 1 of Equations and CAS.

## Screenshots

Captured from NumAI **v0.1.4-r2** in the Cortex-M7 emulator at the calculator's native 320 × 240 resolution. [Browse all 13 demo screenshots](images/).

| Calculation | Organic chemistry |
| --- | --- |
| ![Calculation history with a stacked fraction, a square root and decimal approximations](images/calculation.png) | ![Bracketed polyester repeat unit showing which atoms come from each monomer](images/polyester-repeat-unit.png) |

| CAS working | Physics equation solver |
| --- | --- |
| ![Worked factorisation of x squared minus 5x plus 6](images/cas-factorisation.png) | ![Kinetic energy solver finding speed with the rearranged equation, substituted values and metres per second](images/physics-solver.png) |

[Courses menu](images/courses.png) · [Equations and CAS](images/equations-and-cas.png) · [Additional results](images/additional-results.png) · [Maths worked example](images/maths-worked-example.png) · [Chemistry Key Ideas](images/chemistry-key-ideas.png) · [Displayed examples from notes](images/organic-displayed-examples.png) · [Ethyl ethanoate](images/ethyl-ethanoate.png) · [Physics symbols and units](images/physics-equation.png) · [Unit conversions](images/unit-conversions.png)

## Install

1. Download **`numai-0.1.4-r5.nwa`** from GitHub Releases. Choose the `.nwa` asset rather than GitHub's automatic source-code archive.
2. Connect the calculator by USB and open the [NumWorks external-app installer](https://my.numworks.com/apps) using your existing supported installation setup and a WebUSB-capable browser, such as desktop Chrome or Edge.
3. Select the calculator, add the `.nwa` file and complete the installation.
4. Open **NumAI** from the calculator's application menu. It starts directly in **CALCULATION**; use **TOOLBOX** for courses or **VAR** for equations and CAS.

The icon, font, course notes and equation data are bundled into the app. No separate content files or online account are needed to use the installed application.

Back up existing Python scripts, including NumAI session records, before replacing an installation or resetting the calculator. Persistent sessions support the N0120 Python-store layouts for **Epsilon 24.8.0 and 26.4.0**. Persistent saving is available when NumAI recognises a supported store. A hardware reset can clear Epsilon's RAM-backed scripts.

## Revision and solving

- **Three maths courses** with notes, methods, worked examples and calculator forms: Edexcel IGCSE Mathematics A, OCR Level 3 Additional Mathematics and Edexcel A level Mathematics.
- **Separate AQA GCSE Physics, Biology and Chemistry**, organised by topic, with specification references, supporting explanations, bold terminology and Higher-only labels.
- **Courses search** across course names, specification references, topic titles and note content. **Equation search** across names, symbols, units, topics and references.
- **AQA GCSE Physics and Chemistry equation sheets** with word and symbolic equations, variable definitions, unit names, worked examples, use cases, rearrangements and subject-selecting solvers.
- **Two-way topic links:** press VAR on supported course notes for related equations; press TOOLBOX on an equation fact sheet to open its course topic.
- **Unit conversions** for everyday and scientific quantities, with square/cubic unit formatting and copyable results.
- **Trigonometric equation solver, triangle solver and Physics formula rearranger**, alongside factorisation, simplification, solving, differentiation, integration and completing the square.
- **Exact fractions and roots where supported**, decimal approximations, additional answer formats, factorials, stored variables, Ans and automatic completion of missing final parentheses.
- **Named calculation sessions**, autosave, reusable solver History, course favourites and separate Physics/Chemistry equation favourites.

### NumAI OS themes

When launched from **Calculation** in **NumAI OS v0.1.4 or later**, NumAI uses the active theme’s colours for headers, text, backgrounds, selections, plots and diagrams. Switch themes in the OS, then reopen Calculation to apply the new palette. In NumAI, open **Shift + EXE → Preferences → Follow NumAI OS theme** to switch between the inherited palette and NumAI’s gold palette. Stock Epsilon uses the gold palette.

### Pascal’s Triangle

Press **VAR → Pascal’s Triangle**. Set the first and last rows from **0 to 66**, then press **OK** or **EXE**. The diagram shows exact binomial coefficients. Use **Up/Down** to scroll through rows and **Left/Right** to pan across wide rows. **Back** returns to the bounds form, then to the tool’s menu entry.

### Courses and notes

The Courses menu begins with **Favourites**, then **Search topics**, then the six courses. The maths catalogue contains **112 topics**, **224 additional worked examples** and **58 calculator examples**. Depending on the topic, opening it offers course notes, method and working, an input form and worked examples.

| Course | Main coverage |
| --- | --- |
| Edexcel IGCSE Mathematics A | Number, algebra, graphs, geometry, trigonometry, measures, probability and statistics |
| OCR Level 3 Additional Mathematics | Algebra, coordinate geometry, trigonometry, calculus and numerical applications |
| Edexcel A level Mathematics | Pure mathematics, statistics and mechanics |
| AQA GCSE Physics — 8463 | Energy, electricity, particle model, atomic structure, forces, waves, magnetism/electromagnetism and space physics |
| AQA GCSE Biology — 8461 | Cell biology, organisation, infection/response, bioenergetics, homeostasis/response, inheritance/variation/evolution and ecology |
| AQA GCSE Chemistry — 8462 | Atomic structure, bonding, quantitative chemistry, chemical changes, energy changes, rates/equilibrium, organic chemistry, analysis, atmosphere and resources |

Science notes include practical and scientific-skills material. **(higher only)** identifies Higher-tier entries; mixed-tier notes identify relevant Higher-only material within the text. The science course is the full separate-science course, so separate-only content remains available even where revision priorities focus on combined/Trilogy topics.

### Key Ideas across AQA sciences

All **34 section menus** in AQA Biology, Chemistry and Physics open with **Key Ideas**. This includes the required practicals and shared scientific skills. The summaries cover whole sections and call out important definitions, relationships, equations and common mistakes, with Higher-only and separate-science labels where relevant.

Press **VAR** on a **Key Ideas** page to open the linked equation fact sheets for the whole topic. The links appear below the specification reference and include relevant equations from other chapters or sheets, such as magnification in Cell Biology. Higher-only equations keep their label. **Back** from a linked fact sheet returns to the summary at the same scroll position.

### Displayed Formulae

Press **VAR → Displayed Formulae**, directly below the Chemistry equation sheet, then choose a family. The library has **39 compounds** with displayed structures, including the C₂–C₆ diols and dicarboxylic acids, and eight esters. Ethyl ethanoate is the main AQA example. The other named esters are marked **Extra practice**.

There are **18 worked equations** across esterification, alcohol and alkene reactions, and polymerisation. Open an equation for a balanced overview, then use **Left/Right** to see each fully displayed reactant, product or intermediate. This keeps long structures legible on the calculator screen.

**Addition polymer repeat units** shows how ethene and propene form their polymers. **Polyester repeat units (higher only)** walks through the monomers, the first two ester links, the water produced and the bracketed repeat unit. The condensation examples are separate Chemistry content.

Press **TOOLBOX** from a diagram or reaction step to open its exact AQA Organic Chemistry notes. In the notes, **OK** opens **Displayed examples** for that topic. From notes opened by a reference entry, **TOOLBOX** opens the Organic Chemistry topic list with that topic highlighted. Relevant diagrams and equations also appear inline as you scroll. **Back** restores the note's scroll position or the reaction step you came from.

### Physics Paper 1 revision in v0.1.3-r1

Open **TOOLBOX → AQA Physics**, then choose **Energy**, **Electricity**, **Particle model of matter** or **Atomic structure**. Each chapter starts with a refreshed **Key Ideas** page. The detailed notes lead with the relevant Combined Science: Trilogy material and explain equation choice, substitutions, units and common exam mistakes. Higher-only and separate Physics content is identified.

There are also four original **6-mark practice questions with bullet-point model answers**, under **Kinetic, elastic and GPE**, **The National Grid**, **Specific latent heat** and **Contamination and irradiation**.

### Physics expansion in v0.1.3

All **116 existing Physics entries** were rewritten and expanded, with **eight new first-entry Key Ideas pages**—one for each main chapter. There are **124 Physics-specific entries**, plus five shared science-skills entries exposed through the course.

The expansion gives particular attention to combined/Trilogy Paper 1 revision:

- **Energy:** gravitational, kinetic and elastic energy; squared-variable relationships; conservation, dissipation, efficiency, power and specific heat capacity.
- **Electricity:** charge/current, potential difference, resistance, I–V characteristics, lamps, diodes, thermistors, LDRs, series/parallel circuits, electrical power/energy, mains safety and the National Grid.
- **Particle model:** density and cubic conversions; particle states; evaporation and boiling; internal energy versus temperature; heating curves; specific latent heat; gas collisions and pressure.
- **Atomic structure:** scattering evidence, isotopes, nuclear equations, alpha/beta/gamma comparisons, ionisation, penetration, contamination, irradiation, background correction and half-life.

Each chapter's Key Ideas provides a quick recall route before the detailed pages. The notes include original worked examples, substitutions and units, graph interpretation, practical methods with reasons, controlled variables, errors and common exam mistakes. Forces, Waves, Magnetism and Space also have their own expanded explanations and examples.

Transformer notes distinguish the combined Higher ideal-power relation **VₚIₚ = VₛIₛ** from the separate-Physics Higher turns-ratio relation **Vₚ/Vₛ = nₚ/nₛ**.

### Chemistry Topic 4: Chemical Changes

Chemical Changes has **Key Ideas first**, followed by the **17 detailed topic pages**. The summary includes the requested quick facts and the four acid reaction patterns:

| Reactants | Products |
| --- | --- |
| Acid + metal | Salt + hydrogen |
| Acid + metal oxide | Salt + water |
| Acid + metal hydroxide | Salt + water |
| Acid + metal carbonate | Salt + water + carbon dioxide |

Detailed notes cover the reactivity series, water and acid reactions, displacement, extraction, oxidation/reduction, salt naming, neutralisation, pH, strong/weak acids, soluble-salt preparation, titration, molten/aqueous electrolysis and aluminium extraction. Worked calculations, balanced examples, gas tests, practical reasoning and Higher-only distinctions are included.

## Calculate and use CAS

Type an expression on the calculation screen and press **EXE**. Examples include `1/3`, `sqrt(8)`, `sin(30)` in degrees, `5!`, and `5!/2!`. Missing final closing parentheses are completed when evaluating: `2*(3+4` is evaluated as `2*(3+4)`.

Supported exact answers can appear alongside a grey decimal approximation: for example, `sqrt(8)` can display **2√2 ≈ 2.82843**. Precision defaults to **five decimal places**, with **0–10** selectable in Preferences. Display precision is separate from the numerical precision used internally.

Press **UP** to select previous calculation rows, then **LEFT/RIGHT** to select the input, an available result, or the **three-dot additional-results button**. **OK** on a selected input/result inserts it into the editor. The additional-results menu depends on the calculation; supported cases include scientific notation, mixed fractions, integer representations/prime factors and root or trigonometric information.

The calculation screen uses taller mathematical rows and the full available lower display area without the routine shortcut tooltip bar. Exceptional status messages, such as an unsaved-session warning, remain visible.

### Equations and CAS menu

Press **VAR** to open **EQUATIONS AND CAS**. Its leading entries are Favourites, the Physics equation sheet, the Chemistry equation sheet, Displayed Formulae, Unit conversions and the Physics formula rearranger. Maths/CAS tools follow, including:

| Tool | Purpose |
| --- | --- |
| Calculate | Evaluate a supported numerical expression |
| Factorise | Factor a supported expression in x |
| Simplify | Simplify supported algebra, including supported expansion |
| Solve for x | Solve a supported equation in x |
| Differentiate | Find a symbolic derivative for supported expressions |
| Integrate | Find an indefinite integral for supported expressions |
| Definite integral | Evaluate a supported polynomial integral between two limits |
| Substitute x | Evaluate at a supplied x-value |
| Root in an interval | Find a numerical root within supplied bounds |
| Complete the square | Rewrite a supported quadratic in completed-square form |
| Trigonometric equation solver | Find supported trigonometric solutions within specified bounds |
| Triangle solver | Solve supported combinations of known sides and angles |

The separate **Expand** menu item is omitted; use **Simplify** for supported expansion. The CAS is a bounded implementation centred on the symbolic variable **x**, with a general polynomial degree limit of **12**. Indefinite integration supports polynomials and selected elementary functions; definite integration currently accepts polynomials. The trig solver and formula rearranger handle supported forms rather than unrestricted symbolic problems. Fractions/roots are exact only when the engine can represent the result in a supported exact form.

### Prefix shortcuts and variables

These commands can be entered directly in calculation input:

| Prefix | Operation | Example |
| --- | --- | --- |
| `>*` | Factorise | `>*{x^2-5x+6}` |
| `>/` | Simplify | `>/{3x+2(x-1)}` |
| `=>` | Solve for x | `=>{2x+4=0}` |
| `>**` | Complete the square | `>**{2x^2+12x+11}` |

Store a numerical value using the arrow, for example **`12->A`**, then reuse it with **`A+1`**. **ANS** inserts the previous value. The input limit is **111 characters** per expression field.

## Equation sheets, conversions and solvers

### Physics and Chemistry fact sheets

Open either sheet through VAR. Select an equation and press **OK/EXE** to read its fact sheet. The Physics sheet contains **35 equations**; the Chemistry sheet contains **29**.

Fact sheets provide the word and symbolic equation, topic/reference, variable meanings and units, worked example, when to use it and available rearrangements. Physics headings such as **Worked example**, **When to use it**, **Symbols and units** and **Rearrangements** receive emphasis. Physics quantity indices, such as the k in Eₖ, use subscripts where supported.

Choose **Solver**, select the unknown, and enter the remaining values. The working can show the rearranged equation for that subject, substituted values, compatible unit conversions and the answer with units. For example, the energy relation Eₖ = ½mv² can find energy from mass/speed or speed from energy/mass.

Supported quantity fields accept compatible unit suffixes: for example **`250mA`** where current is expected in amperes, or **`25cm^3`** where a compatible volume is expected. Conversion depends on the selected quantity; an unrelated unit is not accepted as interchangeable.

Press **TOOLBOX** from a fact sheet to open its associated course topic. In supported topic notes, related equations appear below the specification reference; **VAR** opens the relevant equation or a choice of related equations.

### Unit conversions

Use **VAR → Unit conversions**, choose the quantity, source unit and destination unit, enter a number or expression, and press **EXE**. Conversion working and a result are shown. **SHIFT + VAR** copies the numerical answer; **SHIFT + TOOLBOX** pastes NumAI's clipboard into an input.

Supported groups include length, area, volume, mass, time, speed, acceleration/field strength, pressure, energy, temperature and temperature changes, current, voltage, charge, resistance, power, force, frequency, density, amount of substance, molar mass, concentrations, energy per mole, reaction rates, magnetic flux density, moments, spring constants, momentum, specific latent heat, specific heat capacity, pressure–volume products, ratios/percentages and angles.

Examples include **cm³ → dm³**, **cL → mL**, **g/cm³ → kg/m³**, **kWh → J** and **°C → K**. Absolute-temperature conversions use offsets; temperature-change conversions are a separate group. Unit selectors and working render powers as superscripts, while compound units retain slash separators.

### Additional solvers

- **Trigonometric equation solver:** choose suitable interval bounds and angle mode. Supported forms can return multiple branches rather than only the inverse-function principal answer.
- **Triangle solver:** enter the available sides/angles. It checks supported combinations and can report both solutions in the ambiguous side–side–angle case.
- **Physics formula rearranger:** isolate a chosen subject in supported Physics equation forms, with rearrangement steps. Its scope is Physics formulas, not arbitrary symbolic algebra in any number of variables.

## NumWorks controls

| Physical key or action | NumAI action |
| --- | --- |
| **TOOLBOX** | Open Courses |
| **TOOLBOX again in Courses** | Search topics; also available directly below Favourites |
| **VAR** | Open Equations and CAS |
| **VAR again in equation menus** | Search equations |
| **VAR on supported topic notes** | Open related equations |
| **TOOLBOX on a fact sheet** | Open its related course topic |
| **SHIFT + EXE** | Open/close the general NumAI menu |
| **OK / EXE** | Open the selection or submit a calculation |
| **1–9** in an option menu | Open the option with that number |
| **ALPHA + letter** in an option menu | Open the option with that letter |
| **Left / Right** in option menus | Previous / next page |
| **0** in a long option menu | Cycle to the next shortcut group |
| **UP / DOWN** | Navigate lists, scroll notes or change fields |
| **UP from calculation input** | Select a previous calculation |
| **LEFT / RIGHT on a calculation row** | Select input, available answer or additional-results button |
| **OK on a selected answer** | Insert the result into calculation input |
| **OK on the three dots** | Open contextual additional results |
| **OK on reusable History working** | Reopen the original tool with saved inputs |
| **ALPHA** | Enter a letter |
| **ALPHA twice** | Lock letter entry |
| **SHIFT with ALPHA** | Enter capital letters |
| **ALPHA + decimal point** | Enter factorial `!` |
| **x,n,t** | Enter x |
| **SHIFT + pi** | Enter `=` |
| **SHIFT + square / square root** | Enter `>` / `<` |
| **SHIFT + sin / cos / tan** | Enter inverse trigonometric functions |
| **SHIFT + arrows** | Select text |
| **SHIFT + x,n,t** | Cut selected text |
| **SHIFT + VAR** | Copy selected text, favourite a topic/equation, or copy a supported result, depending on the page |
| **SHIFT + TOOLBOX** | Paste NumAI's clipboard |
| **SHIFT + DEL** | Clear text to the right, or clear the field when at its end |
| **SHIFT + power** | Insert the value-store arrow `->` |
| **ANS** | Insert the previous value |
| **ALPHA + ANS** | Return to calculation home from any page |
| **BACK / HOME** | Return to the previous page / exit to the calculator launcher |

Menu shortcuts follow list order. The first nine items use **1–9**, followed by **A–Z**. In longer menus, **0** cycles groups of up to 35 options. Labels stay fixed across pages within a group. **Left/Right** switches pages, **Up/Down** moves the selection, and **OK/EXE** opens it. Multipage menus show the page number and available directions. Calculation, search, session-name and solver fields keep their normal editing controls.

Shift/Alpha status appears in the header. The clipboard belongs to NumAI and is not a shared clipboard for other calculator apps. Angle mode defaults to **degrees**; radians are available in Preferences.

### General menu and preferences

**SHIFT + EXE** opens these entries in order:

1. **Courses**
2. **Equations and CAS**
3. **New Session**
4. **Open Session**
5. **History**
6. **Keyboard Shortcuts**
7. **Preferences**
8. **About**

Preferences contain angle units, numeric answer style, worked-step visibility, CAS help and decimal places. Keyboard Shortcuts presents the key/action guide in a table.

### Favourites

Use **SHIFT + VAR** on a selected topic or Physics/Chemistry equation to toggle its favourite. Courses has its own Favourites entry. Equations and CAS provides access to separate Physics and Chemistry lists; each equation sheet also starts with its own Favourite Equations entry. A Chemistry favourite does not appear in the Physics list.

Favourites are held for the current run; they are not persisted with named sessions in this version.

## Display and saved work

NumAI uses a bundled readable font, centred uppercase titles and gold menu headers. Mathematical layouts support raised powers, roots, stacked fractions and supported Physics subscripts. The default calculation layout includes exact/approximate answers where available; the app's icon and font data are part of the source.

Named sessions are stored as **`session_<name>.py`** records in Epsilon's Python script store, for example **`session_algebra.py`**. They appear in the Python app and contain NumAI data in Python comments; they are session records rather than Python programs that perform the calculations.

- **Up to four named sessions**, each reserving **10 KB**, subject to free space in the shared script store.
- **Up to 12 calculation rows** and **five CAS/equation History entries** per session, plus stored numeric variables and relevant preferences.
- The most recently active session reopens on launch.
- Calculations, CAS/equation operations and preference changes trigger autosave.
- **New Session** and **Open Session** create or switch between separate saved histories.
- Supported History entries recorded from v0.1.2 onward can reopen the tool with its equation, unknown, inputs, units and angle mode for editing and recalculation.
- Existing v0.1.1 sessions remain readable; older History records can be viewed even if they do not contain reusable inputs.

Existing unrelated Python scripts are preserved. A full store can prevent saving; NumAI displays a status message. Retain and back up the session records to retain work. Hardware resets can clear the underlying RAM-backed store. On unrecognised firmware layouts, calculations can run without persistent session storage.

The Casio port has a different save implementation: it uses files in USB storage instead of writing sessions into the calculator's Python app. Casio-specific keys, fonts, save files and newer port-only content should not be assumed to exist in this NumWorks release.

## Build from source

Required tools: **ARM embedded GCC**, **Node.js/npm** and **Make**. On macOS, the toolchain can be installed with:

```sh
brew install numworks/tap/arm-none-eabi-gcc node
```

Clone and build:

```sh
git clone https://github.com/cis5123467-sudo/numai.git
cd numai
make build
make check
```

`make build` creates **`releases/numai-0.1.4-r10.nwa`** inside the repository. `make check` links a loader-oriented test ELF at **`build/0.1.4-r10/numai.elf`** using nwlink. It is a packaging/linking check, not an automated runtime test.

The Makefile pins **nwlink 1.0.0**, generates its EADK header through nwlink and targets **Cortex-M7**, Thumb instructions and hardware floating point. C99 sources compile with size optimisation and warnings treated as errors. Icon conversion is part of the build; no local research documents or test tools are needed to compile the app.

Override the version for a separately named build:

```sh
make check VERSION=0.1.4-r5-custom
```

This changes the artifact name, build directory and compiled version string. It does not install the app. Transfer the `.nwa` separately through your authorised calculator installation setup. `make clean` removes local build directories.

### Source layout

| File or group | Purpose |
| --- | --- |
| `Makefile` | Toolchain flags, versioned objects, icon conversion and `.nwa` packaging |
| [`src/app/`](src/app/) | App entry point, state, menus, keyboard handling, search, session serialisation and History reuse |
| [`src/calculation/`](src/calculation/) | Numerical and symbolic calculations, triangle solving and formula rearrangement |
| [`src/courses/`](src/courses/) | Course catalogue, AQA science notes and maths worked examples |
| [`src/science/`](src/science/) | Physics and Chemistry equation sheets, solver working, unit conversions and organic molecule data |
| [`src/ui/`](src/ui/) | Calculation and revision views, structured maths layout, cursor rendering and displayed formula diagrams |
| [`src/platform/`](src/platform/) | Access to the Epsilon Python script store on supported firmware |
| [`src/assets/`](src/assets/) | Bundled font data and app icon |

Start with [`src/app/main.c`](src/app/main.c) to trace a key press through the menu or calculator. The `.inc` files are included by their owning C files. For example, `main.c` includes the views that use its app state, and `topics.c` includes the course data.

Local `.nwa` files are kept in `releases/` and ignored by Git, along with objects and test ELFs. Downloadable `.nwa` files are distributed as GitHub Release assets. Local queues, research, assistant instructions and validation tools remain ignored; this README is the public-documentation exception.

## Validation and compatibility

See the [v0.1.4-r5 release notes](https://github.com/cis5123467-sudo/numai/releases/tag/0.1.4-r5) for that build’s emulator and package checks.

The v0.1.4-r5 package was inspected and exercised using a **Cortex-M7/Unicorn harness with simulated EADK keyboard and display calls**. The revision was checked for stock palette fallback, theme inheritance, and preference persistence in Cortex-M7 emulation. Physical N0120 testing is pending.

Earlier release checks covered:

- Calculation/CAS behaviour, 33 CAS cases, keypad mappings and command prefixes.
- Fractions, powers, cursor movement, exact/decimal history and contextual results.
- General menu, preferences, shortcuts, topic/equation search and Alpha+ANS return.
- Named-session restore, autosave and migration, preserved unrelated Python scripts, reusable solver History and favourites.
- All **35 Physics fact sheets**, **112 Physics rearrangements**, **29 Chemistry fact sheets**, and their course-topic navigation.
- Linear, square, cubic, percentage and temperature conversions; the updated unit selectors/results and Courses ordering.
- Opening and scrolling all **129 entries exposed through Physics**, with eight first-position Key Ideas pages and no page reaching the 240-line wrapping limit.
- Rendered screenshots and a final-build menu/Physics Key Ideas smoke check.

When reporting a problem, include the NumAI version, calculator model, Epsilon version, whether it happens after relaunch/reset, the exact input or menu sequence, and a screen photo where relevant.

## Related projects and acknowledgements

- **[NumAI for Casio Graph Math+](https://github.com/cis5123467-sudo/numai-casio)** — the related Casio port, with native Casio controls, rendering, packaging and USB-backed saves. This NumWorks repository is the original project.
- **[LCD Math for Casio](https://github.com/cis5123467-sudo/lcd-math-casio)** — the related scientific-calculator project with its own LCD-style interface, editor and save format.
- **[NumWorks EADK](https://github.com/numworks/epsilon/tree/master/epsilon/eadk)** and **[nwlink](https://github.com/numworks/nwlink)** — external-app interfaces and build/packaging tools.
- **[KhiCAS for NumWorks](https://github.com/nwagyu/khicas)** and **[NumPlay](https://github.com/Mason363/NumPlay)** — informed the investigation into Python-script-backed session storage.
- Science content consists of original revision summaries keyed to the AQA [Physics 8463](https://www.aqa.org.uk/subjects/physics/gcse/physics-8463/specification), [Biology 8461](https://www.aqa.org.uk/subjects/biology/gcse/biology-8461/specification) and [Chemistry 8462](https://www.aqa.org.uk/subjects/chemistry/gcse/chemistry-8462/specification) specifications. Physics revision priorities also draw on the combined/Trilogy scope. Textbook pages and screenshots are not bundled.

See [GitHub Releases](https://github.com/cis5123467-sudo/numai/releases) for downloadable builds and detailed version-specific features, changes, compatibility notes and validation.
