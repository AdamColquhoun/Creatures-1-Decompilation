# Bugs and quirks of the original programs

This reconstruction copies the behaviour of the 1996 programs exactly, **bugs included**: fixing one would change behaviour and void the function-by-function checks against the original (docs/PROVENANCE.md). Every defect and oddity is instead marked in the source with a tag, and listed below.

- **Bug:** something the original gets wrong: a crash, a buffer overrun, a wrong result, a leak, a value read before it is set.
- **Quirk:** odd but harmless: dead code, a value written and never read, a check that can never fail, a surprising design.

Where the tags come from:

| Tag | Origin |
|---|---|
| `QUIRK-n`, `KQUIRK-n` | Seen or proven while validating the programs on real Windows XP. Some of these crashed the original there (KQUIRK-3; QUIRK-7 is the likely cause of one crash). |
| `ORIGINAL BUG`, `ORIGINAL QUIRK` | Noted while each function was reverse-engineered and tested against the original machine code. |
| `REVIEW-BUG R-xx-nn`, `REVIEW-QUIRK R-xx-nn` | Found in the release code review that added the plain-English comments. The unit codes are GA-GE (game), BRK, FUN, HAT, HLT, INJ, OBS, OWN, SCI and SCO (kits). They come from reading the code; unlike the QUIRK tags, they were not reproduced on XP. |

Severity: of the 450 review findings, the review rated **two** high (R-GC-35 and R-OBS-01) and about 90 medium. The rest are low: they need a damaged or hand-edited file, a mutated genome, an unusually long text, or a script that does something odd.

## Highlights

The defects most worth knowing about, roughly in order of how likely a player is to meet them.

**Creatures.exe**
- **A bad CAOS command can corrupt the script engine** (R-GC-35, high). After an unknown command or a failed `VRSN` check, the running script is deleted even when it belongs to a kit's DDE/OLE link. The link then keeps using it and later deletes it again.
- **Messages can outlive their object** (QUIRK-7). Only a creature's death purges its queued messages. A message to any other object survives a world switch and can be delivered to freed memory. The original crashed once this way on XP.
- **A paused world unpauses after File > Open** (QUIRK-8).
- **Diseases are not saved** (R-GA-37): an infection disappears on save and reload.
- **Only the first norn hears a whole sentence** (R-GA-26). The typed sentence is cut up in place in a buffer shared by every creature.
- **Strong stimuli are ignored when replayed** (R-GA-21): intensities of 128 and above are clamped to 0.
- **Uneven thinking speed** (R-GD-08): the norns at list positions 4, 8 and 12 run their brain twice as often as the others.
- **Uninitialised brain values in newborns** (R-GB-01, R-GB-03).
- **Rewiring a neuron usually fails, and wipes live connections when it does** (R-GB-04, R-GB-05).
- **A failed save is reported as a success** (R-GD-15).
- **The climate never varies across the world** (R-GD-39): every place gets climate band 0.
- **Lifts and call buttons** (R-GC-51, R-GC-53): they keep pointers to each other that nothing clears, and the lift never serves call slots 4-7, so those buttons stay lit.
- **Mutated genomes the code does not guard against.** Genes pointing at missing brain loci crash the biochemistry (R-GA-02, R-GA-04). Too few or too many brain lobes divide by zero or overrun the lobe table (R-GB-09, R-GB-18). A mutated toxin becomes an ordinary chemical (R-GA-10).
- **Unchecked text lengths:** speech typed into the toolbar (R-GD-09, R-GC-66), heard words and names (R-GA-15, R-GA-22, R-GA-32), CAOS strings (R-GC-04) and animation strings (R-GB-20, R-GB-26).
- **Outside programs can crash the game** through the DDE server (R-GE-19 to R-GE-21) and through the OLE interface the kits use (R-GD-26 to R-GD-28).
- **Kits installed by the CAOS `TOOL` command never appear** (R-GE-07): the record is written in a format the loader cannot read.

**The kits**
- **Observation Kit:** the creature list fills its rows from the wrong array index. Rows can show another creature's data, and memory is corrupted past 13 rows (R-OBS-01, high). The kit closes itself whenever the selected creature dies (R-OBS-02). With about 18-20 creatures, the game's reply overflows the kit's 1 KB buffer and corrupts the game's own memory (R-OBS-03). Saved alert settings are ignored until the Options tab is opened (R-OBS-04).
- **Injector:** a failed `.cob` load leaves the file name set, so the next Select truncates that file (R-INJ-13). Scripts longer than 4 KB overflow the heap (R-INJ-05). Sprites are drawn without clipping (R-INJ-23).
- **Funeral Kit:** a grave without a photo crashes the kit when the graveyard is saved (KQUIRK-3, seen on XP). Saving with the album tab present skips a grave (R-FUN-01). Edited epitaphs in the album are always lost (R-FUN-03).
- **Owner's Kit:** owner details go to the game unchecked. A `]` or `|` corrupts the record, and long entries can overflow a buffer in Creatures.exe (R-OWN-04). A photo's description is never shown again (R-OWN-07).
- **Health Kit:** the brain page keeps showing the first creature selected (R-HLT-21). The "Drives" meters read chemicals, not drives (R-HLT-07, R-HLT-08).
- **Breeder's Kit:** the "Aphro" catalogue is rewritten from memory even when it failed to load, losing products (R-BRK-41).
- **Hatchery:** if the registry key cannot be opened, leftover memory can switch on the unlimited-eggs cheat (R-HAT-01). The window cannot be closed while the link to the game is broken (R-HAT-16).
- **In most kits:** the sound manager's update timer never fires, because of a timer-id post-increment mix-up (R-BRK-03, R-HLT-01, R-OWN-01, R-FUN-09, R-SCO-13). Pausing while minimised can start a second copy of the music (R-HLT-02, R-SCO-18, R-OWN-09). `LoadPalette` treats a registry failure as success (R-BRK-33, R-SCO-08).
