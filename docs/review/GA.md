# Unit GA: the creature, genome, instincts, stimuli, language, disease, biochemistry

## Summary

- `creature.cpp/.h`: the norn (or grendel). It is a Skeleton (animated body) plus a brain, a biochemistry, a disease slot, a voice, an 80-word vocabulary, 40 attention slots (one per object category), 36 stimulus genes and up to 20 instincts. The file covers the whole life cycle:
  - hatching, and expressing genes at each life stage (Express, ReadGenes);
  - the per-tick loop: senses (UpdateSenses, UpdateHearing), brain and chemistry (BrainTick), choosing a decision (Decide, ChooseAttention), acting it out through scripts (StartAction), and long-range wandering (Navigate);
  - language: hearing words and learning them in stages from baby talk to simplified to correct (HearWord, Babyfy, Simplify), understanding sentences and commands (HearSentence, HandleCommand), and speaking (SpeakAction, ExpressNeed);
  - fertility, mating and conception, ageing and death;
  - saving and loading, and import / export.
- `genome.cpp/.h`: the DNA, a byte stream of genes. Each gene has a "gene" marker, a header (type, subtype, id, generation, switch-on age, flags) and data, and the stream ends with "gend". Genes are filtered by life stage and sex. Breeding (Crossover / Cross) copies runs of 10..100 genes from each parent in turn, with rare bit-flip mutations (1/1601 per byte), duplications and deletions (1/81 at each switch).
- `biochemistry.cpp/.h` plus `chemical/receptor/emitter/reaction/decay.cpp`: 256 chemicals and up to 128 each of receptors (chemical -> brain/body byte), emitters (brain/body byte -> chemical) and reactions. Every chemical decays at its own genetic half-life, using the rate tables in decay.cpp.
- `instinct.cpp/.h`: inborn lessons. While asleep the creature "dreams" each instinct: the brain is fed the situation and the action for about 35 ticks, then the reward chemical for 5 more, so normal learning wires the instinct in.
- `stimulus.cpp`: events sent to creatures (perception neuron, attention boost, up to 4 chemicals), held in a 40-slot ring buffer.
- `vocabword.cpp`: one vocabulary word (the word, the creature's pronunciation, a strength).
- `voice.cpp/.h`: babble speech. Each letter, together with its neighbours, picks one of 32 syllable sounds from the .vce tables.
- `bacterium.cpp/.h`: disease. An active strain adds its antigen and up to 4 toxins every tick until the matching antibody rises above the cure level. It spreads to creatures within earshot and mutates.

## New findings

| ID | Kind | File:function | Severity | Plain-English description |
|---|---|---|---|---|
| R-GA-01 | QUIRK | decay.cpp:RelaxToward | low | Decay stores its result but RelaxToward only returns it. The two look alike, so a caller that forgets to assign the result silently gets no relaxation. |
| R-GA-02 | BUG | biochemistry.cpp:Serialize | medium | On load, each receptor writes its nominal value through its locus pointer without a NULL check. A receptor gene with an unknown brain locus (only possible after a mutation) crashes the load of the save file. |
| R-GA-03 | QUIRK | biochemistry.cpp:ReadGenes | low | Receptors are merged on the locus alone (emitters also compare the chemical), so a second receptor gene for the same locus silently replaces the first. |
| R-GA-04 | BUG | biochemistry.cpp:ReadGenes / Update | medium | An emitter gene with an unknown brain locus is still added with m_address NULL. Update reads *m_address for every emitter, so the game crashes on the next biochemistry tick (needs a mutated gene). |
| R-GA-05 | BUG | biochemistry.cpp:Update | low | A product's count x amount is computed in a BYTE and wraps past 255 (e.g. 1 A -> 16 B with 20 units reacting adds 64 instead of capping at 255). |
| R-GA-06 | BUG | genome.cpp:NextGene / SkipToGene | low | No bounds check: a genome without "gend" (damaged file) makes the scan run off the buffer. Data bytes that happen to spell "gene" are taken as a gene start. |
| R-GA-07 | QUIRK | genome.cpp:CopyCodon | low | 1 in 256 mutation events flips no bit (the BYTE 'bit' overflows to 0). |
| R-GA-08 | BUG | genome.cpp:GenerateMoniker | low | Only creatures in the world are checked for clashes, not genome files already on disk, so a clash (about 1/175760 per birth) overwrites another creature's .gen file. |
| R-GA-09 | BUG | genome.cpp:Cross | low | Nothing checks that the child fits in its buffer (longer parent + 50000 bytes). Many duplications, or a switch back to an earlier duplicate (FindGene finds the first copy of a key), could overflow it. |
| R-GA-10 | BUG | bacterium.cpp:MutateInto | medium | A mutated toxin gets id rand()%4 (chemicals 0..3) instead of a toxin id (232..235, as in the constructor). The mutation removes the toxin or swaps in an ordinary low-numbered chemical. |
| R-GA-11 | QUIRK | bacterium.cpp:MutateInto | low | +/-10 nudges wrap in BYTE arithmetic (cure level near 255 -> small -> floored at 0x82; establish level below 10 -> about 250 -> capped at 0x82). |
| R-GA-12 | QUIRK | bacterium.cpp:Affect | low | The "no antigen" check comes after m_chemicals[id - 8] has already been read, so it is dead code (and would read index -8 for id 0). |
| R-GA-13 | BUG | instinct.cpp:CInstinct(genome, brain) | low | An instinct naming a lobe the brain does not have (neuron count 0) calls ReadClamped(0, -1), a division by zero. |
| R-GA-14 | QUIRK | instinct.cpp:Fire | low | `m_action >= 0` is always true. |
| R-GA-15 | BUG | vocabword.cpp:Set | medium | Unbounded copies into the 25-byte word fields: 29+ characters overwrite the next VocabWord. The creature's name (SetRegisterText) is a realistic trigger. Existing note says the copies are "unbounded" but not that this is a defect. |
| R-GA-16 | QUIRK | voice.cpp:ChooseSound | low | One-letter words can never match a sound (start and end groups do not overlap), so they always use the fallback. |
| R-GA-17 | BUG | voice.cpp:GetSound | low | The word-end fallback picks slots 10..16, but the word-end group is 11..17, so it can pick a word-start sound and never picks slot 17. |
| R-GA-18 | BUG | creature.cpp:StartGait | medium | Off by one: it checks that gait g+1 exists but plays gait g (an empty gait can be started), and for g = 7 it reads m_gaits[8], past the array (into m_target). |
| R-GA-19 | BUG | creature.cpp:StartAction | low | If there is no script for action 0 either, the fallback loop never ends (game hangs). Only broken script files trigger it. |
| R-GA-20 | QUIRK | creature.cpp:ApplyStimulus / ChooseAttention | low | Perception inputs 0..32 are accepted, but ClearSensoryLobes only clears neurons 0..31. |
| R-GA-21 | BUG | creature.cpp:ChooseAttention | medium | The stored intensity goes through a signed char, so 128..255 becomes negative and is clamped to 0. Strong stimuli (most use 0xff) are replayed as no perception when attention moves to their source. |
| R-GA-22 | BUG | creature.cpp:HearWord | medium | Unbounded strcpy of a heard word into the 25-byte m_word. A long typed word overruns the vocabulary entry. |
| R-GA-23 | BUG | creature.cpp:Babyfy | medium | _mbschr also matches the terminating zero, so for an all-vowel word the vowel-skipping loop runs past the end of the word into following memory. |
| R-GA-24 | BUG | creature.cpp:Babyfy | low | The copy loop advances both pointers before copying, so m_spoken[0] keeps the first letter of the old pronunciation (e.g. "goo" + "ball" -> "gaga"). Original behaviour if it matches the binary. |
| R-GA-25 | QUIRK | creature.cpp:LearnAllWords | low | Debug leftover: renames the creature's own name word to "Ron" and shows "WAIT FOR 40 SECS!". |
| R-GA-26 | BUG | creature.cpp:HearSentence | medium | The sentence is split in place. The player's text is a single shared buffer sent to every creature, so only the first creature to handle it hears the whole sentence; the rest hear only its first word (and may learn it as a new word). |
| R-GA-27 | QUIRK | creature.cpp:SpeakAction | low | The sentence is spoken twice (SpeakTimed, then Speak). |
| R-GA-28 | QUIRK | creature.cpp:ExpressNeed | low | Drives 12..15 have no phrase, so the creature shows an empty speech bubble. |
| R-GA-29 | QUIRK | creature.cpp:UpdateHearing | low | 0 is used as "position unknown" while ForgetObject uses -1, so one bogus maximal approach / move-away stimulus can fire. |
| R-GA-30 | QUIRK | creature.cpp:UpdateHearing | low | Creatures with no recorded parents (0) all count as siblings of each other. |
| R-GA-31 | QUIRK | creature.cpp:Decide | low | An involuntary action without a script leaves m_involuntary set, which freezes Decide until something else calls StartAction. |
| R-GA-32 | BUG | creature.cpp:GetStatusText | medium | strcpy of the name into a 36-byte stack buffer; a long name overruns the stack. |
| R-GA-33 | BUG | creature.cpp:GetStatusText | low | When the pregnancy chemical is 0 the stage text is never written, and the creature's name is shown instead. |
| R-GA-34 | BUG | creature.cpp:GetStatusText | low | The illness check scans toxins 232..234 only, missing 235. |
| R-GA-35 | BUG | creature.cpp:Navigate | low | The "boost" is not max(weight)/4: it compares against the running value and then stores weight/4, so the result depends on drive order. |
| R-GA-36 | QUIRK | creature.cpp:ImportGenomes | low | After an import rename, register string 0 still shows the old moniker. |
| R-GA-37 | BUG | creature.cpp:Serialize | medium | m_bacterium is never saved, so an infection disappears on save / load. |

## Pre-existing tags / notes worth explaining

- vocabword.cpp:Set: "Copies are unbounded (strlen + 1 bytes), as in the binary". This is accurate but not tagged as a defect; I added R-GA-15 to explain the consequence in plain words.
- bacterium.h: the m_value4..m_value7 notes are accurate. My reading is that m_value6 is the cure level (antibody above it ends the infection) and m_value7 is the "establish" level (antibody below it turns state 1 into 2, and state 2 can no longer be replaced by another strain). I added these as plain-English comments.
- creature.cpp:ApplyStimulus: the comment says the member names are not confirmed. The stimulus gene reader (Creature::ReadGenes) and the default stimuli are consistent with those names.
- Tooling (now fixed by the coordinator): check_codegen.sh used to report every recompiled object as CHANGED, because ccache plus clang's COFF TimeDateStamp put the wall-clock time in bytes 4..7.

codegen unchanged (objects): game
