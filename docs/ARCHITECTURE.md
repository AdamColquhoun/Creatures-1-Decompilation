# How the code is organised

A map of the source for a programmer who has never seen Creatures. Each file also starts with a plain-English overview, and each function has a short description.

## The game: `game/src/` (Creatures.exe)

Creatures.exe is an MFC 4.0 document/view program. The "document" is the world, the window shows a scrolling view of it, and a 90 ms timer drives everything.

### Start-up and the main loop

| Files | What they do |
|---|---|
| `sfcapp.cpp/.h` | The program object. It reads the registry settings and finds the game folders. Run on its own, Creatures.exe only registers its OLE server and quits: the world runs only when the game is started through OLE (the Launcher does this). The hidden "Privileges" switch turns on developer menus, and the hidden "Sonic" setting picks joke voice sets. |
| `mainframe.cpp/.h` | The main window. Its WM_TIMER calls the world's `Tick()`. It also keeps the table of applet kits, rebuilds the Creatures menu and hides the developer menus. |
| `sfcdoc.cpp/.h` | The world. It owns the global object lists and the game loop. Each tick runs the scripts, the brains (every 4th creature per tick) and the instincts. A 16-step cycle spreads out the message and stimulus queues, senses, attention, object updates and a "slow tick" (diseases, biochemistry). It also loads and saves `world.sfc` (layout documented in `Serialize`), keeps two backups, auto-saves every 6000 ticks, and exports and imports creatures (`.exp`). |
| `sfcview.cpp/.h`, `worldwnd.cpp`, `worldrect.cpp` | The view. `CWorldWnd` draws the 8352 x 1200-pixel world, which wraps around from left to right, into an off-screen 8-bit bitmap, and can follow the selected creature. |
| `mapdata.cpp/.h` | The world map: rooms (floor areas), ground heights, climate tables, the 100 bacteria strains and the background picture. |

### Norns: the artificial life

| Files | What they do |
|---|---|
| `creature.cpp/.h` | The norn (or grendel): a skeleton plus a brain, a biochemistry, a disease slot, a voice and an 80-word vocabulary. It covers the whole life cycle: hatching, expressing genes at each life stage, senses, choosing what to pay attention to and what to do, acting it out through scripts, wandering, learning words from baby talk to correct speech, understanding commands, mating, ageing and death. |
| `genome.cpp/.h` | The DNA: a byte stream of genes, each with a header (type, switch-on age, sex) and data. Breeding copies runs of genes from each parent, with rare mutations, duplications and deletions. |
| `brain.cpp/.h`, `lobe.cpp`, `neuron.cpp`, `dendrite.cpp`, `neurongene.cpp`, `dendritegene.cpp`, `svrule.cpp` | The neural network, built at birth from the brain genes. It has up to 16 lobes of neurons (perception, drives, attention, verbs, nouns, senses, decision, attention choice, concepts), connected by dendrites whose weights learn. Neuron and dendrite behaviour comes from tiny genome programs ("SV rules"). Reward and punishment chemicals reach the brain through "loci". |
| `biochemistry.cpp/.h`, `chemical.cpp`, `reaction.cpp`, `receptor.cpp`, `emitter.cpp`, `decay.cpp` | 256 chemicals, with receptors (chemical to brain/body value), emitters (brain/body value to chemical) and reactions, all from genes. Every chemical decays at its own genetic half-life. |
| `instinct.cpp/.h` | Inborn lessons, "dreamed" while asleep so that normal learning wires them in. |
| `stimulus.cpp`, `attentionslot.cpp` | Events sent to creatures (a perception, an attention boost, chemicals), and what a norn remembers about each of the 40 object categories. |
| `vocabword.cpp`, `voice.cpp/.h` | Vocabulary words, and babble speech built from syllable sounds. |
| `bacterium.cpp/.h` | Disease: antigens and toxins until the antibody rises. It spreads to creatures within earshot and mutates. |
| `skeleton.cpp/.h`, `body.cpp/.h`, `bodypart.cpp/.h`, `limb.cpp/.h` | The creature's puppet: a body and six limb chains, posed by 15-digit pose strings and animated one joint step per tick. Built from the genome's appearance genes. |

### Objects and scripts

| Files | What they do |
|---|---|
| `macro.cpp/.h`, `scriptentry.cpp`, `macroholder.cpp/.h` | The CAOS script interpreter. Every object behaviour is an event script, keyed by family/genus/species/event. Up to 320 scripts run side by side, each until a command that takes time. Tokens are 4 characters read as one integer, so the `case` labels are spelled backwards. The same engine answers the kits' DDE / OLE requests. |
| `object.cpp/.h`, `entity.cpp/.h` | The base of everything in the world (classifier, movement, sprite gallery, variables, timer, sound), and the base sprite. |
| `simpleobject.cpp/.h`, `compoundobject.cpp/.h` | A one-sprite object (toys, food) and a multi-sprite machine with hotspots. |
| `vehicle.cpp/.h`, `lift.cpp/.h`, `callbutton.cpp` | Moving machines with passengers; the lift serves call buttons between up to 8 floors. |
| `bubble.cpp`, `blackboard.cpp/.h`, `scenery.cpp/.h`, `room.cpp` | Speech bubbles, the teaching blackboard, decorative scenery and rooms. |
| `message.cpp`, `messages.cpp` | The message ring between objects, delayed messages and the stimulus ring. |
| `keyboard.cpp`, `pointertool.cpp` | The keyboard and the world timer, and the hand: the mouse pointer the player uses to pick things up, tickle or slap norns, and speak. |

### Everything else

| Files | What they do |
|---|---|
| `gallery.cpp/.h`, `cgallery.cpp`, `filecache.cpp` | Sprite files (`.SPR`), shared and reference-counted, with an LRU pixel cache. Text drawing uses the built-in 6x12 font. |
| `blit.cpp`, `palette.cpp`, `winbmp.cpp/.h`, `display.h` | 8-bit blitters, the 236-colour palette, per-norn colour tints and bitmap dumps. |
| `soundmanager.cpp/.h` | DirectSound: 32 channels, a 512 KB sample cache, fades, and muting in the background. |
| `applet.cpp`, `ddeserver.cpp/.h`, `sfcole.cpp/.h` | The kit interface. The applet menu comes from the registry; the DDE server is "Vivarium"; the OLE automation object is "SFC.OLE". The kits use it to run CAOS in the game and read the replies. |
| `eventbar.cpp/.h`, `mytoolbar.cpp/.h` | The status bar (alerts, health %, score), and the toolbar with the speech box. |
| `score.cpp/.h`, `creatureregister.cpp/.h`, `owner.cpp/.h`, `favouriteplace.cpp/.h` | Score, birth register, owner record, and view bookmarks. |
| `aboutdlg`, `tipdlg`, `favnamedlg`, `remfavdlg`, `logdialog`, `creaturedlg`, `filedialog` | Dialogs. `creaturedlg` is the "creature's eye" close-up window. |
| `registry.cpp/.h`, `filepaths.cpp` | Registry access, and where the moniker files live. |
| `mfc_min.h`, `mfc_app.h`, `layout_check.h` | Stand-in declarations of MFC 4.0, with byte-exact layouts, plus compile-time layout checks. |

### Good places to start reading

`sfcapp.cpp` (start-up) leads to `sfcdoc.cpp` `Tick()` (the loop). From there:
- `creature.cpp` (the norn);
- `brain.cpp` / `lobe.cpp` (thinking);
- `biochemistry.cpp` (chemistry);
- `macro.cpp` (scripts).

## The kits: `kits/<kit>/src/`

The kits are separate small MFC programs. The game lists them in its Applets menu and starts them. Each connects to the running game through OLE automation (`SFC.OLE`, kit side `CSFCDispatch` / `CToolOLE`): it sends CAOS text such as `dde: putv chem 59` (send the level of chemical 59) and reads the reply. The game in turn sends each open kit 4-byte event codes, such as "a creature was selected" or "the world was paused".

Most kits are property sheets (tabbed dialogs) built on a shared framework, which each kit carries its own copy of:
- `CPropSheet`;
- `CCoverPage`;
- `CDIB` / `CDIBPal` / `CDIBStatic` (bitmaps and palettes);
- `CSprite` / `CPhasedSprite` (animations);
- `SoundManager` (DirectSound music and effects);
- `RegistryHandler`;
- `CItem` / `CShopItem` (shop catalogues).

The copies differ slightly from kit to kit, and each was reconstructed from its own executable, so they are deliberately not merged into one shared library.

| Folder | Program (file in the game folder) | What it does |
|---|---|---|
| `kits/hatchery/` | Hatchery.exe | The egg hatchery: an animated 320 x 240 scene with up to six eggs. Double-clicking one sends a CAOS script that creates the egg object in the world, with a genome crossed from the parent genomes. The egg set is kept in the registry ("Eggstra"). Unlike the other kits it is a document/view program, not a property sheet. |
| `kits/breederskit/` | Breeder's Kit.exe | Fertility: a scrolling graph of five reproductive chemicals, polled every second; a growing-baby animation for pregnant females; and the aphrodisiac shop (catalogue file "Aphro"). |
| `kits/healthkit/` | Health Kit.exe | Health: a body scanner with an animated heart, fitness gauges, drives and needs, a brain view, and a medicine shop. |
| `kits/sciencekit/` | Science Kit.exe | Science: the genome (gene counts, moniker), a brain scanner and the decision lobe, chemical graphs with saved "themes", and medicine injections. |
| `kits/ownerskit/` | Owner's Kit.exe | Ownership: the owner's details, a birth certificate, the family tree (pedigree) and a photo album. Photos are taken with the game's `PICT` command. The creature's ten register strings are read and written with `getb data` / `putb`. |
| `kits/funeralkit/` | Funeral Kit.exe | The graveyard. The game opens it when a norn dies: one grave page per creature that died this session, with photos and an epitaph, plus an album of earlier graves. Data is kept in "The Graveyard", "Album" and the photo-album files. |
| `kits/injector/` | Injector.exe | The object injector: loads a `.cob` file (a shop list of objects with their CAOS install scripts and pictures) and injects the chosen object into the world. |
| `kits/observation/` | Observation.exe | The overview of every creature: every 3 seconds `getb ovvd` returns name, moniker, sex, age, pregnancy, life force, health and position for each one. Alerts can be set for events. |
| `kits/scorekit/` | Score Kit.exe | The score: the five score counters (`putv scor 0..4`), the game clock, digit boards and a bar graph. |

Each kit registers itself in the registry (a value `Tool<n>`, where n is its applet slot: Hatchery 0, Health Kit 3, Score Kit 8, Funeral Kit 9, and so on) when run on its own, so that the game's Applets menu lists it. It closes by sending `inst,app: quit <slot>,endm`.

Good places to start reading a kit:
- `<kit>app.cpp`: start-up and OLE registration;
- `propsheet.cpp`: the connection to the game and the CAOS helpers;
- the kit's own sheet and page classes.
