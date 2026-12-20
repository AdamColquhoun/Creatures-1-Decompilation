# Unit GB: brain, skeleton / body / limbs, Entity, low-level graphics

## Summary
- **Brain** (brain.cpp, lobe.cpp, neuron.cpp, dendrite*.cpp, neurongene.cpp, svrule.cpp): the norn's neural network is built from the genome's brain-lobe genes at birth. It has up to 16 lobes, each a rectangle of neurons on a 64 x 64 map: input lobes 0..5 (0 perception, 1 drives, 2 attention source, 3 verbs, 4 nouns, 5 general senses), 6 decision, 7 attention, then the concept lobe(s).
- Every neuron has two types of dendrites that connect it to a source lobe. Each dendrite carries a short-term weight, a long-term weight, a strength and a susceptibility.
- Each tick the input lobes fire and leak. The higher lobes sum their weighted dendrite input, then run small 8-opcode genome programs (SV rules) for the neuron state and for dendrite susceptibility, reinforcement and strength gain / loss. Reward and punishment chemicals reach the rules through the lobe "loci" (CBrain::GetLocus).
- Dead dendrites can migrate to neurons that are firing (GrowDendrite / Rewire). The whole network, every weight included, is saved with the creature.
- **Skeleton** (skeleton.cpp/.h): the creature's puppet. It is one Body and six Limb chains, posed by 15-digit pose strings (direction, head, body, limb angles) and animated one joint step per tick towards a target pose.
- Walking keeps one foot planted and swaps feet when the free foot goes below the floor. BuildFromGenome picks part sprites and .ATT joint files by genus / sex / age / breed. It recolours them with the pigment genes, writes a personal ####.SPR sprite file and builds the parts.
- **BodyPart / Body / Limb**: each part chooses one of 10 images from the creature's direction and its own tilt angle. The head has 26 images, which add expressions and closed eyes. Body and Limb carry joint tables that are used to hang the chains together.
- **Entity**: the base sprite. It holds a gallery, a pose, a world position and a plane, plus an optional pose animation string. The world is 0x20a0 pixels wide and wraps.
- **Graphics**: 8-bit blitters (transparent and opaque), the 236-colour game palette, per-norn tint tables (hue rotation and red/blue swap), the Windows palette, and CWinBMP, which dumps a rectangle of the world view to a raw file. display.h declares the wrapped world-rectangle helpers and assorted window / keyboard globals.
- **Small files**: AttentionSlot (what a norn remembers about each of the 40 object categories) and the 10-entry cache of open gallery files.

## New findings
| ID | Kind | File:function | Severity | Plain-English description |
|----|------|---------------|----------|---------------------------|
| R-GB-01 | BUG | dendrite.cpp:Dendrite / Init | medium | Dendrite susceptibility is never initialised in a newly built brain. It is heap garbage until ClearActivity runs, and only instinct processing calls ClearActivity. |
| R-GB-02 | QUIRK | dendrite.cpp:Init | low | m_x / m_y are not updated when a dendrite is re-grown or rewired, so they name the old source. They are only saved, never used. |
| R-GB-03 | BUG | neuron.cpp:Neuron | medium | Neuron state and output are uninitialised after Build, so the first ticks of a newborn can fire random neurons. |
| R-GB-04 | BUG | neuron.cpp:Rewire | medium | The duplicate-wiring check scans the lobe's firing list, which still contains the neuron itself if it fired this tick. The neuron matches its own key, so every rewire of such a neuron fails. |
| R-GB-05 | QUIRK | neuron.cpp:Rewire | medium | A failed rewire zeroes STW, LTW and strength for every dendrite of that type, live ones included, and their learning is lost. |
| R-GB-06 | QUIRK | neuron.cpp:DendriteKey | low | The key is a pointer-sum / product hash and can collide. A collision gives a false "duplicate" in Rewire. |
| R-GB-07 | QUIRK | lobe.cpp:Read | low | FitSize runs after the edge clamp, so a widened lobe can stick out past the 64 x 64 brain map. |
| R-GB-08 | QUIRK | lobe.cpp:UpdateInput | low | The `operands[30]` array is dead code (written, never read), and the `brain` parameter is unused. |
| R-GB-09 | BUG | lobe.cpp:UpdateInput (+ CBrain::Update) | medium | CBrain::Update always runs lobes 0..5. A genome with fewer than 6 lobes leaves lobes with 0 neurons, and the fired-share line then divides by zero. |
| R-GB-10 | QUIRK | lobe.cpp:UpdateInput / Update | low | Winner-takes-all zeroes the losers' outputs but leaves them in the firing list, so migration in other lobes can still pick them. |
| R-GB-11 | BUG | lobe.cpp:Update | medium | When a neuron has no type-0 dendrites, `break` skips type 1 too. v[12..15] keep the previous neuron's inputs, so the neuron rule uses another neuron's input. |
| R-GB-12 | QUIRK | lobe.cpp:Update | low | The dendrite operands v[16..21] are not reset per neuron, so a neuron rule that reads them sees the previous neuron's last dendrite. |
| R-GB-13 | BUG | lobe.cpp:Update | low | In reinforcement, `(BYTE)(re - dd)` wraps when STW < LTW and the reinforcement is large. STW gets less than it should (for example 144 instead of 255). |
| R-GB-14 | QUIRK | lobe.cpp:Update | low | When both dendrite types use migration 2, the same neuron can be rewired twice per tick. |
| R-GB-15 | BUG | brain.cpp:Serialize | low | The lobe count and neuron / dendrite indices are trusted from the file. A damaged save can overrun m_lobes[16] or leave dangling pointers. |
| R-GB-16 | BUG | brain.cpp:GetLocus | low | `% m_lobeCount` divides by zero when the genome has no brain-lobe genes. |
| R-GB-17 | BUG | brain.cpp:GetLocus | medium | Neuron loci 0..15 are returned without checking the lobe's size. A lobe with fewer than 16 neurons hands the chemistry an out-of-bounds pointer, which it then reads or writes. |
| R-GB-18 | BUG | brain.cpp:Build | medium | There is no limit of 16 lobes. A genome with more brain-lobe genes (after gene duplication) writes past m_lobes. |
| R-GB-19 | BUG | brain.cpp:Query | low | No buffer size. DdeTopic::BrainActivity's 9000-byte stack buffer overflows if more than 2999 neurons are active. |
| R-GB-20 | BUG | entity.cpp:SetAnimation | medium | No length check on the animation string. More than 31 poses overrun the 32-byte heap buffer. It also assumes a ']' is present. |
| R-GB-21 | BUG | entity.cpp:Animate / TouchAnimation | low | Letters 'a'.. (poses 10 and up) are treated as digits (base + 49), unlike AnimateAndRedraw. Simple objects and vehicles get the wrong or a nonexistent image. TouchAnimation also touches image base + 34 for 'R'. |
| R-GB-22 | QUIRK | palette.cpp:TintPalette::Load | low | The 128-byte path is built with an unchecked strcat, and a short file is not detected (EOF becomes colour value 252). |
| R-GB-23 | BUG | winbmp.cpp:SaveBitmap | low | For a top-down DIB the copy starts one row too low (rows bottom .. top+1). One extra row is saved and the top row is lost. It can read past the buffer when the rectangle reaches the bottom. |
| R-GB-24 | QUIRK | winbmp.cpp:SaveBitmap | low | The tail-byte loop is dead because width is already a multiple of 4. (Also: plain delete is used on a new[] array.) |
| R-GB-25 | QUIRK | skeleton.cpp:Animate | low | The cursor is advanced before the next pose is read, so animations started by the "anim" script command (SetAnimation) skip their first pose. |
| R-GB-26 | BUG | skeleton.cpp:SetAnimation | medium | No length check. More than 31 characters overrun m_animation[32] into m_animCursor and the fields after it. |
| R-GB-27 | QUIRK | skeleton.cpp:DestroyParts | low | m_body is deleted but not set to NULL. If BuildFromGenome fails midway, the destructor deletes it a second time. |
| R-GB-28 | BUG | skeleton.cpp:LoadBodyData / LoadLimbData | low | A missing or unopenable .ATT file is not detected. The joint tables are filled from uninitialised stack ints. |
| R-GB-29 | BUG | skeleton.cpp:BuildFromGenome | low | headerSize already counts the 2-byte image count, but the count is written separately as well. Image offsets in the personal sprite file are 2 bytes early, so each image is shifted by 2 pixels. This is usually invisible because sprite edges are transparent. |

## Pre-existing tags / comments worth noting
- skeleton.cpp, the comment above `s_reachDigits` says it gives "the arm digit while reaching". Its only use (ApproachTargetPose) writes it into `target[1]`, the head digit, when the target pose has '?'. I added a plain-English note next to it.
- brain.h `SVRule::m_unknown8 / m_unknown9` ("0 after the gene is read"): these are terminator bytes. They make the SV-rule interpreter stop safely when a rule has no 0 opcode or ends on an operand-taking opcode. Explained in svrule.cpp and brain.h.
- brain.h `Neuron::m_unknownE / m_unknownF` and `Lobe::m_unknownAF`: their meanings are worked out in added comments. m_unknownE means "excluded from winner-takes-all" (impossible actions). m_unknownF is the perception-neuron group tag. m_unknownAF is the "perceptible" flag (copied into lobe 0).
- skeleton.h `m_value4c / m_value50` are the parents' monikers, `m_value7a` is the normal drawing plane, and `m_value115` is the asleep flag (from creature.cpp usage). Comments added.
- blit.cpp QUIRK-1 is correct and clear. Nothing to add.

codegen unchanged (objects): game
