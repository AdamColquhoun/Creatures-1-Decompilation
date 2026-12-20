// ---- Overview (plain English) ----
// A lobe is a rectangle of neurons that share one genome description. This file builds a lobe from its gene
// (size, position, neuron and dendrite settings), creates its neurons and dendrites, wires the dendrites to a
// source lobe, and runs the lobe every brain tick. Input lobes (0..5) are simple: their neurons are set from
// outside (senses, drives, words) and only fire and leak. The higher lobes (6 and up) sum the weighted input of
// their dendrites, run the genome's SV rule programs to get each neuron's new state, and let each dendrite learn:
// its susceptibility rises when the susceptibility rule says so, reward/punishment (the reinforcement rule) then
// pushes the short-term weight up, the short-term weight relaxes towards the long-term weight, and the long-term
// weight slowly follows. Dendrites whose strength runs out die and can migrate (see neuron.cpp).
// Creatures.exe (Creatures 1) brain: lobes (reconstruction). Declaration: src/brain.h.
#include <windows.h>
#include "brain.h"
#include "genome.h"

// RE_CLASS(Lobe)
// RE_HOOK(Lobe, 0x00427790)
// RE_HOOK(~Lobe, 0x00427840)
// RE_HOOK(FitSize, 0x00427880)
// RE_HOOK(Read, 0x004278c0)
// RE_HOOK(CreateNeurons, 0x00427a00)
// RE_HOOK(Connect, 0x00429370)
// RE_HOOK(UpdateInput, 0x00429af0)
// RE_HOOK(Update, 0x00429c20)

// Starts an empty lobe: no neurons or dendrites yet, nothing rewired (99999 = none), all loci 0.
// 0x00427790
Lobe::Lobe()
{
    m_neurons = NULL;
    m_dendrites = NULL;
    m_firing = NULL;
    m_firingCount = 0;
    m_neuronCount = 0;
    m_dendriteCount = 0;
    m_lastRewired[1] = 99999;
    m_lastRewired[0] = 99999;
    m_unknownAF = 0;
    m_loci[2] = 0;
    m_loci[1] = 0;
    m_loci[0] = 0;
    m_loci[6] = 0;
    m_loci[5] = 0;
    m_loci[4] = 0;
    m_loci[3] = 0;
}

// Frees the neuron, dendrite and firing-list arrays.
// 0x00427840
Lobe::~Lobe()
{
    operator delete(m_neurons);  // xpvalidate F07: MSVC 4 calls operator delete (MFC40 #731) unguarded for a type without a destructor
    operator delete(m_dendrites);  // xpvalidate F07: MSVC 4 calls operator delete (MFC40 #731) unguarded for a type without a destructor
    operator delete(m_firing);  // xpvalidate F07: MSVC 4 calls operator delete (MFC40 #731) unguarded for a type without a destructor
}

// Makes sure a lobe has at least `area` neurons by widening it one column at a time; if that makes it bigger than
// 1024 (0x400) neurons it is reset to 32 x 32. Used so that the input lobes always have enough neurons for the
// senses, drives, words etc. that Creature writes into them.
// 0x00427880
void Lobe::FitSize(int* width, int* height, int area)
{
    while (*height * *width < area) {
        (*width)++;
    }
    if (*height * *width > 0x400) {
        *height = 32;
        *width = 32;
    }
}

// Reads one brain lobe gene: position and size on the 64 x 64 brain map, the "perceptible" flag, the neuron
// settings and the two dendrite descriptions. `index` is the lobe's number; lobes 1..7 get a guaranteed minimum
// size because the game addresses fixed neuron numbers in them.
// 0x004278c0
void Lobe::Read(CGenome* genome, int index)
{
    m_x = genome->ReadClamped(0, 63);
    m_y = genome->ReadClamped(0, 63);
    m_width = genome->ReadClamped(1, 63);
    m_height = genome->ReadClamped(1, 63);
    // keep the rectangle inside the 64-wide map
    if (m_x + m_width > 63) {
        m_x = 64 - m_width;
    }
    if (m_y + m_height > 63) {
        m_y = 64 - m_height;
    }
    // minimum neuron counts: 1 drives 16, 2 attention source 40 (one per object category), 3 verbs 16,
    // 4 nouns 40, 5 general senses 32, 6 decision 16 (actions), 7 attention 40
    // REVIEW-QUIRK R-GB-07: this widening happens after the edge check above, so a lobe that is widened (or reset to
    // 32 x 32) can stick out past the right / bottom edge of the 64 x 64 brain map. Only the brain map display (the
    // coordinates sent by CBrain::Query) is affected.
    if (index == 1) {
        FitSize(&m_width, &m_height, 16);
    }
    if (index == 2) {
        FitSize(&m_width, &m_height, 40);
    }
    if (index == 3) {
        FitSize(&m_width, &m_height, 16);
    }
    if (index == 4) {
        FitSize(&m_width, &m_height, 40);
    }
    if (index == 5) {
        FitSize(&m_width, &m_height, 32);
    }
    if (index == 6) {
        FitSize(&m_width, &m_height, 16);
    }
    if (index == 7) {
        FitSize(&m_width, &m_height, 40);
    }
    m_unknownAF = genome->ReadClamped(0, 2);
    m_neuronGene.Read(genome);
    for (int i = 0; i < 2; i++) {
        m_dendriteGenes[i].Read(genome);
    }
}

// Creates the lobe's neurons (width x height, row by row) and decides how many dendrites of each type each neuron
// gets (a random number between the gene's min and max, distributed according to the gene's "spread"), then
// allocates one array for all the lobe's dendrites and points each neuron at its slice of it. The dendrites are
// connected to source neurons later, by Connect.
// 0x00427a00
void Lobe::CreateNeurons()
{
    int n = m_width * m_height;
    m_neuronCount = n;

    Neuron* neurons = (Neuron*)::operator new(n * sizeof(Neuron));
    Neuron* cursor = neurons;
    if (neurons == NULL) {
        neurons = NULL;
    } else {
        while (n = n - 1, -1 < n) {
            new (cursor) Neuron();
            cursor = cursor + 1;
        }
    }
    m_neurons = neurons;
    m_firing = (Neuron**)::operator new(m_neuronCount * sizeof(Neuron*));

    // give every neuron its column / row inside the lobe
    int y = 0;
    Neuron* row = m_neurons;
    if (0 < m_height) {
        do {
            int x = 0;
            Neuron* cell = row;
            if (0 < m_width) {
                do {
                    cell->m_x = (BYTE)x;
                    row = cell + 1;
                    x = x + 1;
                    cell->m_y = (BYTE)y;
                    cell = row;
                } while (x < m_width);
            }
            y = y + 1;
        } while (y < m_height);
    }

    int count = 0;
    int t = 0;
    m_dendriteCount = 0;
    do {
        DendriteGene* gene = &m_dendriteGenes[t];
        int range = (int)gene->m_maxCount - (int)gene->m_minCount;
        BYTE spread = gene->m_spread;
        int done = 0;
        if (0 < m_neuronCount) {
            int offset = 0;
            do {
                int a, b, d;
                // spread 0: uniform; 1: average of two rolls (most often mid-range); 2: |a + b - range| (most often near
                // the minimum); 3: range - |a + b - range| (most often near the maximum)
                switch (spread) {
                case 0:
                    a = rand();
                    count = a % (range + 1);
                    break;
                case 1:
                    a = rand();
                    b = rand();
                    count = (a % (range + 1) + b % (range + 1)) / 2;
                    break;
                case 2:
                    a = rand();
                    b = rand();
                    d = (a % (range + 1) + b % (range + 1)) - range;
                    count = abs(d);
                    break;
                case 3:
                    a = rand();
                    b = rand();
                    d = (a % (range + 1) + b % (range + 1)) - range;
                    count = range - abs(d);
                    break;
                }
                count = count + (int)gene->m_minCount;
                m_neurons[offset].m_dendriteCount[t] = (BYTE)count;
                m_dendriteCount = m_dendriteCount + count;
                offset = offset + 1;
                done = done + 1;
            } while (done < m_neuronCount);
        }
        t = t + 1;
    } while (t < 2);

    int dn = m_dendriteCount;
    if (dn != 0) {
        Dendrite* dendrites = (Dendrite*)::operator new(dn * sizeof(Dendrite));
        Dendrite* dcursor = dendrites;
        if (dendrites == NULL) {
            dendrites = NULL;
        } else {
            while (dn = dn - 1, -1 < dn) {
                new (dcursor) Dendrite();
                dcursor = dcursor + 1;
            }
        }
        m_dendrites = dendrites;
    }

    // hand out consecutive slices of the dendrite array: neuron 0 type 0, neuron 0 type 1, neuron 1 type 0, ...
    int i = 0;
    Dendrite* d = m_dendrites;
    if (0 < m_neuronCount) {
        do {
            int j = 0;
            do {
                m_neurons[i].m_dendrites[j] = d;
                d = d + m_neurons[i].m_dendriteCount[j];
                j = j + 1;
            } while (j < 2);
            i = i + 1;
        } while (i < m_neuronCount);
    }
}

// Wires every neuron's dendrites of one type to the source lobe. Neuron i of this lobe is mapped onto the source
// lobe proportionally (neuron i / count of the way through the source's neurons), so the two lobes line up even if
// they have different sizes. The first dendrite goes exactly to that source neuron; each further dendrite goes to a
// random neuron up to `fanout` columns / rows away, clamped to the source lobe's edges.
// 0x00429370
void Lobe::Connect(int type, Lobe* source)
{
    int srcWidth = source->m_width;
    int count = m_width * m_height;
    int fanout = m_dendriteGenes[type].m_fanout;
    int srcHeight = source->m_height;

    if (0 < count) {
        int sum = 0;
        int i = 0;
        Dendrite* d = NULL;
        do {
            Neuron* neuron = &m_neurons[i];
            // sum = i * source neuron count, so position = i * sourceCount / count
            int position = sum / count;

            if (neuron->m_dendriteCount[type] != 0) {
                d = neuron->m_dendrites[type];
                d->m_x = (BYTE)(position % srcWidth);
                d->m_y = (BYTE)(position / srcWidth);
                d->Init(source->m_neurons + position, source, this, type);
            }

            for (int j = 1; j < (int)neuron->m_dendriteCount[type]; j++) {
                int range = fanout * 2 + 1;
                int x = position % srcWidth + (rand() % range - fanout);
                int y = position / srcWidth + (rand() % range - fanout);

                if (x < 0) {
                    x = 0;
                }
                if (srcWidth <= x) {
                    x = srcWidth - 1;
                }
                if (y < 0) {
                    y = 0;
                }
                if (srcHeight <= y) {
                    y = srcHeight - 1;
                }

                d++;
                d->m_x = (BYTE)x;
                d->m_y = (BYTE)y;
                d->Init(source->m_neurons + srcWidth * y + x, source, this, type);
            }

            sum += srcHeight * srcWidth;
            i++;
        } while (i < count);
    }
}

// One tick of an input lobe (lobes 0..5, which have no working dendrites): a neuron fires with output =
// state - threshold when that is positive, and every neuron's state then leaks back towards the rest state. Also
// records what share of the neurons fired (locus 0, readable by chemistry) and applies winner-takes-all if the gene
// asks for it.
// 0x00429af0
void Lobe::UpdateInput(CBrain* brain, DWORD tick)
{
    // REVIEW-QUIRK R-GB-08: operands is a leftover of the SV-rule operand table: only operands[0] is ever written and nothing reads it. The `brain` parameter is unused too.
    BYTE operands[30] = {0};
    int fired = 0;
    int i = 0;
    Neuron* neuron = m_neurons;
    m_firingCount = 0;
    if (0 < m_neuronCount) {
        do {
            int out = (int)neuron->m_state - (int)m_neuronGene.m_threshold;
            if (out < 1) {
                neuron->m_output = 0;
            } else {
                fired++;
                neuron->m_output = (BYTE)out;
                m_firing[m_firingCount] = neuron;
                m_firingCount++;
            }
            BYTE restState = m_neuronGene.m_restState;
            BYTE rate = m_neuronGene.m_leakage;
            BYTE state = neuron->m_state;
            operands[0] = rate;
            if (state != restState) {
                state = RelaxToward(&state, rate, restState, tick);
            }
            neuron->m_state = state;
            i++;
            neuron++;
        } while (i < m_neuronCount);
    }

    // share of neurons that fired, scaled to 0..256 and capped at 255
    // REVIEW-BUG R-GB-09: divides by m_neuronCount with no check. CBrain::Update always runs lobes 0..5, so a genome
    // with fewer than 6 lobe genes leaves some of them with 0 neurons and this line crashes with a division by zero.
    int level = (fired << 8) / m_neuronCount;
    if (level > 254) {
        level = 255;
    }
    m_loci[0] = (BYTE)level;

    // winner takes all: clear every output except the strongest one; neurons flagged m_unknownE cannot win.
    // REVIEW-QUIRK R-GB-10: the losers stay in m_firing (with output 0), and locus 0 above already counted them, so
    // other lobes growing dendrites from this lobe's firing list (Neuron::GrowDendrite / Rewire) can still pick them.
    if (m_firingCount != 0 && (m_neuronGene.m_flags & 1) != 0) {
        BYTE best = 0;
        neuron = m_neurons;
        Neuron* winner = neuron;
        i = 0;
        if (0 < m_neuronCount) {
            do {
                if (neuron->m_unknownE == 0) {
                    if (best < neuron->m_output) {
                        winner = neuron;
                        best = neuron->m_output;
                    }
                }
                neuron->m_output = 0;
                i++;
                neuron++;
            } while (i < m_neuronCount);
        }
        if (best != 0) {
            winner->m_output = best;
        }
    }
}

// One tick of a higher lobe (lobe 6 and up). For each neuron: sum the input of each dendrite type (STW x source
// output / 256, scaled by the input gain), run the neuron SV rule to get its new state, fire if above threshold,
// and leak. Then for each dendrite: run the susceptibility rule, the reinforcement rule (reward / punishment
// raise the short-term weight of susceptible dendrites), relax STW towards LTW, move LTW one step towards STW, and
// run the strength gain / loss rules (a dendrite whose strength reaches 0 dies). Finally apply winner-takes-all and
// dendrite migration (re-grow dead dendrites, or rewire one neuron per type).
// 0x00429c20
void Lobe::Update(CBrain* brain, DWORD tick)
{
    int firstLost[2];
    int fired;
    BYTE v[30];
    BYTE acc;
    BYTE code;
    BYTE* op;
    int i, t, j, n;
    int sum;
    int s;
    int dd;
    int lost;
    int count;
    int level;
    int output;
    BYTE allActive;
    BYTE input;
    BYTE re;
    BYTE state;
    BYTE stw;
    BYTE ltw;
    BYTE best;
    Neuron* neuron;
    Neuron* winner;
    Dendrite* d;
    DendriteGene* gene;

    firstLost[0] = -1;
    firstLost[1] = -1;
    fired = 0;
    // The SV-rule operand table v[]: an opcode 1..21 loads v[opcode], and opcodes 23..25 use v[next byte].
    //  0 zero (opcode 0 itself means "end")  1 always 0 (never set)  2 one  3 64  4 255
    //  5..8 chemical loci 3..6 of this lobe  9 neuron state  10 neuron output  11 threshold
    //  12 / 13 type-0 / type-1 dendrite input  14 / 15 the same, but 0 unless every dendrite's source is firing
    //  16 this dendrite's source output  17 always 0 (never set)  18 susceptibility  19 STW  20 LTW  21 strength
    //  22..29 always 0
    for (n = 0; n < 30; n++) {
        v[n] = 0;
    }
    v[2] = 1;
    v[3] = 0x40;
    v[4] = 0xff;
    v[5] = m_loci[3];
    v[6] = m_loci[4];
    m_firingCount = 0;
    m_loci[2] = 0;
    m_loci[1] = 0;
    v[7] = m_loci[5];
    v[8] = m_loci[6];
    // migration type 1 tracks the smallest dead-dendrite count of any neuron, so it starts at the maximum
    if (m_dendriteGenes[0].m_migration == 1) {
        m_loci[1] = 0xff;
    }
    if (m_dendriteGenes[1].m_migration == 1) {
        m_loci[2] = 0xff;
    }

    i = 0;
    neuron = m_neurons;
    if (0 < m_neuronCount) {
        do {
            v[9] = neuron->m_state;
            v[11] = m_neuronGene.m_threshold;
            v[10] = neuron->m_output;

            // summed input of each dendrite type into v[12..15]
            // REVIEW-BUG R-GB-11: when a neuron has no dendrites of type 0 the `break` below leaves the whole loop, so its
            // type-1 input is never computed either. v[12..15] then still hold the previous neuron's inputs, and the neuron
            // rule computes this neuron's state from another neuron's input. It also happens when type 1 is empty (v[13] and
            // v[15] keep stale values), which matters only if the neuron rule reads them.
            t = 0;
            do {
                count = neuron->m_dendriteCount[t];
                if (count == 0) {
                    break;
                }
                sum = 0;
                allActive = 0xff;
                d = neuron->m_dendrites[t];
                j = count;
                do {
                    if (d->m_source->m_output == 0) {
                        allActive = 0;
                    } else {
                        sum = sum + ((unsigned)d->m_STW * (unsigned)d->m_source->m_output >> 8);
                    }
                    d++;
                    j--;
                } while (j != 0);
                // cap at 255 (the 'sum < 0' case cannot happen: every term is unsigned)
                if (sum < 0x100) {
                    if (sum < 0) {
                        sum = 0;
                    }
                } else {
                    sum = 0xff;
                }
                input = (BYTE)((unsigned)m_neuronGene.m_inputGain * sum >> 8);
                v[12 + t] = input;
                v[14 + t] = allActive & input;
                t++;
            } while (t < 2);

            // The SV-rule interpreter (repeated inline below for each rule): acc starts at 0; opcodes 1..21 load
            // v[opcode]; 22 stops early if acc is 0; 23 / 24 add / subtract v[next byte], clamped to 0..255; 25 multiplies
            // by v[next byte] / 256; 26 / 27 add / take one; 28, 29 do nothing; 0 (or the zero bytes after the 8 opcodes)
            // ends the program. The result is acc.
            // REVIEW-QUIRK R-GB-12: v[16..21] (the dendrite operands) are not reset per neuron, so a neuron rule that reads
            // them sees the values of the last dendrite processed for the previous neuron.
            // neuron rule
            acc = 0;
            op = m_neuronGene.m_rule.m_ops;
            code = *op;
            while (op = op + 1, code != 0) {
                if (code < 22) {
                    acc = v[code];
                } else {
                    switch (code) {
                    case 22:
                        if (acc == 0) goto L_neuron_done;
                        break;
                    case 23:
                        s = acc + v[*op++];
                        if (s > 254) {
                            s = 255;
                        }
                        acc = (BYTE)s;
                        break;
                    case 24:
                        dd = acc - v[*op++];
                        if (dd < 1) {
                            dd = 0;
                        }
                        acc = (BYTE)dd;
                        break;
                    case 25:
                        acc = (BYTE)(v[*op++] * acc >> 8);
                        break;
                    case 26:
                        if (acc != 255) acc++;
                        break;
                    case 27:
                        if (acc != 0) acc--;
                        break;
                    }
                }
                code = *op;
            }
L_neuron_done:
            neuron->m_state = acc;
            v[9] = neuron->m_state;
            // fire: output = state - threshold when positive, and remember the neuron in the firing list
            output = (int)neuron->m_state - (int)v[11];
            if (output < 1) {
                neuron->m_output = 0;
            } else {
                neuron->m_output = (BYTE)output;
                fired++;
                m_firing[m_firingCount] = neuron;
                m_firingCount++;
            }
            // leak the state back towards the rest state (the output was taken before the leak)
            state = neuron->m_state;
            if (state != m_neuronGene.m_restState) {
                state = RelaxToward(&state, m_neuronGene.m_leakage, m_neuronGene.m_restState, tick);
            }
            neuron->m_state = state;

            t = 0;
            do {
                gene = &m_dendriteGenes[t];
                lost = 0;
                d = neuron->m_dendrites[t];
                if (neuron->m_dendriteCount[t] != 0) {
                    j = 0;
                    do {
                        v[16] = d->m_source->m_output;
                        v[18] = d->m_susceptibility;
                        v[19] = d->m_STW;
                        v[20] = d->m_LTW;
                        v[21] = d->m_strength;
                        // count dendrites that are already dead (they still run their rules below and can be revived by strength gain)
                        if (d->m_strength == 0) {
                            lost++;
                        }

                        // susceptibility rule
                        acc = 0;
                        op = gene->m_susceptibilityRule.m_ops;
                        code = *op;
                        while (op = op + 1, code != 0) {
                            if (code < 22) {
                                acc = v[code];
                            } else {
                                switch (code) {
                                case 22:
                                    if (acc == 0) goto L_sus_done;
                                    break;
                                case 23:
                                    s = acc + v[*op++];
                                    if (s > 254) {
                                        s = 255;
                                    }
                                    acc = (BYTE)s;
                                    break;
                                case 24:
                                    dd = acc - v[*op++];
                                    if (dd < 1) {
                                        dd = 0;
                                    }
                                    acc = (BYTE)dd;
                                    break;
                                case 25:
                                    acc = (BYTE)(v[*op++] * acc >> 8);
                                    break;
                                case 26:
                                    if (acc != 255) acc++;
                                    break;
                                case 27:
                                    if (acc != 0) acc--;
                                    break;
                                }
                            }
                            code = *op;
                        }
// the susceptibility climbs 1/8 of the way to the rule's result, or decays when the result is lower
L_sus_done:
                        if (d->m_susceptibility < acc) {
                            dd = acc - d->m_susceptibility;
                            d->m_susceptibility = (BYTE)(dd / 8 + d->m_susceptibility);
                        } else if (d->m_susceptibility != 0) {
                            d->m_susceptibility = Decay(&d->m_susceptibility, gene->m_relaxSusceptibility, tick);
                        }

                        if (d->m_susceptibility != 0) {
                            // reinforcement rule
                            acc = 0;
                            op = gene->m_reinforcementRule.m_ops;
                            code = *op;
                            while (op = op + 1, code != 0) {
                                if (code < 22) {
                                    acc = v[code];
                                } else {
                                    switch (code) {
                                    case 22:
                                        if (acc == 0) goto L_reinf_done;
                                        break;
                                    case 23:
                                        s = acc + v[*op++];
                                        if (s > 254) {
                                            s = 255;
                                        }
                                        acc = (BYTE)s;
                                        break;
                                    case 24:
                                        dd = acc - v[*op++];
                                        if (dd < 1) {
                                            dd = 0;
                                        }
                                        acc = (BYTE)dd;
                                        break;
                                    case 25:
                                        acc = (BYTE)(v[*op++] * acc >> 8);
                                        break;
                                    case 26:
                                        if (acc != 255) acc++;
                                        break;
                                    case 27:
                                        if (acc != 0) acc--;
                                        break;
                                    }
                                }
                                code = *op;
                            }
// reinforcement = rule result x susceptibility / 256. If STW is less than LTW + reinforcement, raise STW to
// LTW + reinforcement (capped at 255).
L_reinf_done:
                            re = (BYTE)((unsigned)acc * d->m_susceptibility >> 8);
                            if (re != 0) {
                                dd = (int)d->m_STW - (int)d->m_LTW;
                                if (dd < (int)re) {
                                    // REVIEW-BUG R-GB-13: (BYTE) wraps re - dd when it is above 255. dd is negative whenever STW < LTW, so with a
                                    // large LTW and reinforcement, e.g. re = 200, STW = 10, LTW = 200, the step is 390 -> 134 and STW ends at 144
                                    // instead of saturating at 255. Strong reward on a dendrite below its long-term weight is weakened.
                                    s = (BYTE)(re - dd) + (int)d->m_STW;
                                    if (s > 254) {
                                        s = 255;
                                    }
                                    d->m_STW = (BYTE)s;
                                }
                            }
                        }

                        // the short-term weight relaxes towards the long-term weight
                        stw = d->m_STW;
                        if (stw != d->m_LTW) {
                            stw = RelaxToward(&stw, gene->m_relaxSTW, d->m_LTW, tick);
                        }
                        d->m_STW = stw;

                        // every m_LTWGainRate ticks the long-term weight moves one step towards the short-term weight (slow learning)
                        ltw = d->m_LTW;
                        if (ltw != d->m_STW && gene->m_LTWGainRate != 0 &&
                            tick % (unsigned)gene->m_LTWGainRate == 0) {
                            if (ltw < d->m_STW) {
                                ltw = ltw + 1;
                            } else {
                                ltw = ltw - 1;
                            }
                            d->m_LTW = ltw;
                        }

                        // every m_strengthGain ticks: strength becomes the gain rule's result if that is higher
                        if (gene->m_strengthGain != 0 && d->m_strength != 0xff &&
                            tick % (unsigned)gene->m_strengthGain == 0) {
                            // strength gain rule
                            acc = 0;
                            op = gene->m_strengthGainRule.m_ops;
                            code = *op;
                            while (op = op + 1, code != 0) {
                                if (code < 22) {
                                    acc = v[code];
                                } else {
                                    switch (code) {
                                    case 22:
                                        if (acc == 0) goto L_gain_done;
                                        break;
                                    case 23:
                                        s = acc + v[*op++];
                                        if (s > 254) {
                                            s = 255;
                                        }
                                        acc = (BYTE)s;
                                        break;
                                    case 24:
                                        dd = acc - v[*op++];
                                        if (dd < 1) {
                                            dd = 0;
                                        }
                                        acc = (BYTE)dd;
                                        break;
                                    case 25:
                                        acc = (BYTE)(v[*op++] * acc >> 8);
                                        break;
                                    case 26:
                                        if (acc != 255) acc++;
                                        break;
                                    case 27:
                                        if (acc != 0) acc--;
                                        break;
                                    }
                                }
                                code = *op;
                            }
L_gain_done:
                            if (d->m_strength < acc) {
                                d->m_strength = acc;
                            }
                        }

                        // every m_strengthLoss ticks: strength drops by one if the loss rule gives a non-zero result
                        if (gene->m_strengthLoss != 0 && d->m_strength != 0 &&
                            tick % (unsigned)gene->m_strengthLoss == 0) {
                            // strength loss rule
                            acc = 0;
                            op = gene->m_strengthLossRule.m_ops;
                            code = *op;
                            while (op = op + 1, code != 0) {
                                if (code < 22) {
                                    acc = v[code];
                                } else {
                                    switch (code) {
                                    case 22:
                                        if (acc == 0) goto L_loss_done;
                                        break;
                                    case 23:
                                        s = acc + v[*op++];
                                        if (s > 254) {
                                            s = 255;
                                        }
                                        acc = (BYTE)s;
                                        break;
                                    case 24:
                                        dd = acc - v[*op++];
                                        if (dd < 1) {
                                            dd = 0;
                                        }
                                        acc = (BYTE)dd;
                                        break;
                                    case 25:
                                        acc = (BYTE)(v[*op++] * acc >> 8);
                                        break;
                                    case 26:
                                        if (acc != 255) acc++;
                                        break;
                                    case 27:
                                        if (acc != 0) acc--;
                                        break;
                                    }
                                }
                                code = *op;
                            }
L_loss_done:
                            if (acc != 0) {
                                d->m_strength--;
                                // the dendrite has just died: clear its weights and silence the neuron for this tick (the neuron
                                // stays in the firing list, see R-GB-04)
                                if (d->m_strength == 0) {
                                    d->m_susceptibility = 0;
                                    d->m_STW = 0;
                                    d->m_LTW = 0;
                                    neuron->m_output = 0;
                                    neuron->m_state = 0;
                                    lost++;
                                }
                            }
                        }

                        d++;
                        j++;
                    } while (j < (int)neuron->m_dendriteCount[t]);
                }

                // migration 1: locus 1 + t ends as the smallest dead-dendrite count of any neuron.
                // Otherwise: locus 1 + t counts the neurons with dead dendrites (saturating at 255) and firstLost[t] picks the
                // neuron to rewire this tick. Despite its name it ends as the HIGHEST such neuron below the one rewired last
                // tick, so successive ticks walk down through the lobe; m_lastRewired goes back to 99999 when none is left.
                if (gene->m_migration == 1) {
                    if (lost < (int)m_loci[1 + t]) {
                        m_loci[1 + t] = (BYTE)lost;
                    }
                } else if (lost != 0) {
                    if (m_loci[1 + t] != 0xff) {
                        m_loci[1 + t] = m_loci[1 + t] + 1;
                    }
                    if (i < m_lastRewired[t]) {
                        firstLost[t] = i;
                    }
                }
                t++;
            } while (t < 2);

            i++;
            neuron++;
        } while (i < m_neuronCount);
    }

    // share of neurons that fired, capped at 255 (same as UpdateInput; never 0 neurons here: Update runs only for lobes that exist)
    level = (fired << 8) / m_neuronCount;
    if (level > 254) {
        level = 0xff;
    }
    m_loci[0] = (BYTE)level;

    // winner takes all (same as UpdateInput): the decision lobe uses this to pick one action
    if (m_firingCount != 0 && (m_neuronGene.m_flags & 1) != 0) {
        best = 0;
        neuron = m_neurons;
        winner = neuron;
        i = 0;
        if (0 < m_neuronCount) {
            do {
                if (neuron->m_unknownE == 0) {
                    if (best < neuron->m_output) {
                        winner = neuron;
                        best = neuron->m_output;
                    }
                }
                neuron->m_output = 0;
                i++;
                neuron++;
            } while (i < m_neuronCount);
        }
        if (best != 0) {
            winner->m_output = best;
        }
    }

    // migration 1: every neuron that is still firing re-grows one dead dendrite towards a firing source neuron
    t = 0;
    do {
        if (m_dendriteGenes[t].m_migration == 1) {
            j = 0;
            neuron = m_neurons;
            if (0 < m_neuronCount) {
                do {
                    if (neuron->m_output != 0) {
                        neuron->GrowDendrite(brain, this, t);
                    }
                    j++;
                    neuron++;
                } while (j < m_neuronCount);
            }
        }
        t++;
    } while (t < 2);

    // migration 2: rewire the chosen neuron; if the other dendrite type also uses migration 2, rewire that type too.
    // REVIEW-QUIRK R-GB-14: when both types use migration 2, each pass also rewires the other type, so the same
    // neuron's dendrites can be rewired twice in one tick (once from each pass).
    t = 0;
    do {
        if (m_dendriteGenes[t].m_migration == 2) {
            if (firstLost[t] == -1) {
                m_lastRewired[t] = 99999;
            } else {
                m_neurons[firstLost[t]].Rewire(brain, this, t);
                if (m_dendriteGenes[t == 0].m_migration == 2) {
                    m_neurons[firstLost[t]].Rewire(brain, this, t == 0);
                }
                m_lastRewired[t] = firstLost[t];
            }
        }
        t++;
    } while (t < 2);
}
