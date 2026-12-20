// ---- Overview (plain English) ----
// An SV rule ("state-variable rule") is a tiny 8-instruction program stored in the genome. The brain runs these
// programs every tick to compute a neuron's new state and a dendrite's susceptibility, reinforcement and strength
// changes. Each instruction is one byte 0..29: 0 ends the program, 1..21 load a value (the neuron's state, the input
// from its dendrites, a chemical level, a constant...), 22 stops if the value so far is zero, 23..25 add, subtract
// or multiply by the operand in the next byte, 26 / 27 add or take one. The interpreter is written out inline in
// Lobe::Update (lobe.cpp). This file only reads a rule from the genome.
// Creatures.exe (Creatures 1) brain: state-variable rules (reconstruction). Declaration: src/brain.h.
#include <windows.h>
#include "brain.h"
#include "genome.h"

// RE_CLASS(SVRule)
// RE_HOOK(Read, 0x004275b0)

// Reads the 8 opcodes of a rule (each clamped to 0..29) and zeroes the two bytes after them. Those two zero bytes
// act as a safety stop: a rule with no 0 opcode, or whose last opcode wants an operand, runs into them and ends
// (reads operand 0 = the constant zero, then opcode 0 = end) instead of running off into the next field.
// 0x004275b0
void SVRule::Read(CGenome* genome)
{
    int i = 0;
    do {
        int next = i + 1;
        m_ops[i] = (BYTE)genome->ReadClamped(0, 0x1d);  // 0x1d = 29, the highest opcode
        i = next;
    } while (i < 8);
    m_unknown8 = 0;
    m_unknown9 = 0;
}
