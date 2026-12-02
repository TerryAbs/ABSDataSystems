/*
 * W65C02_Instructions.c
 *
 * Created: 06/13/2026 10:30:22 AM
 *  Author: terry
 */
#include <stdio.h>
#include <avr/pgmspace.h>
#include "W65C02_Instructions.h"

/**
 * Structure to store the instruction metadata
 */
typedef struct {
    unsigned char opcode;    // The 8-bit Hex value (equals the table index)
    char mnemonic[12];       // Instruction and addressing mode
    unsigned char cycles;    // Base number of clock cycles
} OpCodeEntry;

/**
 * W65C02S FULL OPCODE LOOKUP TABLE, indexed by opcode (0x00 - 0xFF).
 * Derived from the W65C02S datasheet opcode matrix and cycle tables.
 *
 * 'cycles' is the base count. Add:
 *   +1 when an indexed read (a,x / a,y / (zp),y) crosses a page;
 *   +1 for a taken branch, +1 more if the branch crosses a page;
 *   +1 for ADC/SBC in decimal mode.
 * Reserved opcodes are NOPs on the W65C02S and are listed with their
 * byte length/cycle behaviour ("NOP" = 1 byte, 1 cycle).
 *
 * Note: JLink stepping uses the SYNC line, not this table.
 */
const OpCodeEntry W65C02S_TABLE[256] PROGMEM = {
    // --- ROW 0 ---
    {0x00, "BRK s",      7}, {0x01, "ORA (zp,x)", 6}, {0x02, "NOP #",      2}, {0x03, "NOP",        1},
    {0x04, "TSB zp",     5}, {0x05, "ORA zp",     3}, {0x06, "ASL zp",     5}, {0x07, "RMB0 zp",    5},
    {0x08, "PHP s",      3}, {0x09, "ORA #",      2}, {0x0A, "ASL A",      2}, {0x0B, "NOP",        1},
    {0x0C, "TSB a",      6}, {0x0D, "ORA a",      4}, {0x0E, "ASL a",      6}, {0x0F, "BBR0 r",     5},

    // --- ROW 1 ---
    {0x10, "BPL r",      2}, {0x11, "ORA (zp),y", 5}, {0x12, "ORA (zp)",   5}, {0x13, "NOP",        1},
    {0x14, "TRB zp",     5}, {0x15, "ORA zp,x",   4}, {0x16, "ASL zp,x",   6}, {0x17, "RMB1 zp",    5},
    {0x18, "CLC i",      2}, {0x19, "ORA a,y",    4}, {0x1A, "INC A",      2}, {0x1B, "NOP",        1},
    {0x1C, "TRB a",      6}, {0x1D, "ORA a,x",    4}, {0x1E, "ASL a,x",    6}, {0x1F, "BBR1 r",     5},

    // --- ROW 2 ---
    {0x20, "JSR a",      6}, {0x21, "AND (zp,x)", 6}, {0x22, "NOP #",      2}, {0x23, "NOP",        1},
    {0x24, "BIT zp",     3}, {0x25, "AND zp",     3}, {0x26, "ROL zp",     5}, {0x27, "RMB2 zp",    5},
    {0x28, "PLP s",      4}, {0x29, "AND #",      2}, {0x2A, "ROL A",      2}, {0x2B, "NOP",        1},
    {0x2C, "BIT a",      4}, {0x2D, "AND a",      4}, {0x2E, "ROL a",      6}, {0x2F, "BBR2 r",     5},

    // --- ROW 3 ---
    {0x30, "BMI r",      2}, {0x31, "AND (zp),y", 5}, {0x32, "AND (zp)",   5}, {0x33, "NOP",        1},
    {0x34, "BIT zp,x",   4}, {0x35, "AND zp,x",   4}, {0x36, "ROL zp,x",   6}, {0x37, "RMB3 zp",    5},
    {0x38, "SEC i",      2}, {0x39, "AND a,y",    4}, {0x3A, "DEC A",      2}, {0x3B, "NOP",        1},
    {0x3C, "BIT a,x",    4}, {0x3D, "AND a,x",    4}, {0x3E, "ROL a,x",    6}, {0x3F, "BBR3 r",     5},

    // --- ROW 4 ---
    {0x40, "RTI s",      6}, {0x41, "EOR (zp,x)", 6}, {0x42, "NOP #",      2}, {0x43, "NOP",        1},
    {0x44, "NOP zp",     3}, {0x45, "EOR zp",     3}, {0x46, "LSR zp",     5}, {0x47, "RMB4 zp",    5},
    {0x48, "PHA s",      3}, {0x49, "EOR #",      2}, {0x4A, "LSR A",      2}, {0x4B, "NOP",        1},
    {0x4C, "JMP a",      3}, {0x4D, "EOR a",      4}, {0x4E, "LSR a",      6}, {0x4F, "BBR4 r",     5},

    // --- ROW 5 ---
    {0x50, "BVC r",      2}, {0x51, "EOR (zp),y", 5}, {0x52, "EOR (zp)",   5}, {0x53, "NOP",        1},
    {0x54, "NOP zp,x",   4}, {0x55, "EOR zp,x",   4}, {0x56, "LSR zp,x",   6}, {0x57, "RMB5 zp",    5},
    {0x58, "CLI i",      2}, {0x59, "EOR a,y",    4}, {0x5A, "PHY s",      3}, {0x5B, "NOP",        1},
    {0x5C, "NOP a",      8}, {0x5D, "EOR a,x",    4}, {0x5E, "LSR a,x",    6}, {0x5F, "BBR5 r",     5},

    // --- ROW 6 ---
    {0x60, "RTS s",      6}, {0x61, "ADC (zp,x)", 6}, {0x62, "NOP #",      2}, {0x63, "NOP",        1},
    {0x64, "STZ zp",     3}, {0x65, "ADC zp",     3}, {0x66, "ROR zp",     5}, {0x67, "RMB6 zp",    5},
    {0x68, "PLA s",      4}, {0x69, "ADC #",      2}, {0x6A, "ROR A",      2}, {0x6B, "NOP",        1},
    {0x6C, "JMP (a)",    6}, {0x6D, "ADC a",      4}, {0x6E, "ROR a",      6}, {0x6F, "BBR6 r",     5},

    // --- ROW 7 ---
    {0x70, "BVS r",      2}, {0x71, "ADC (zp),y", 5}, {0x72, "ADC (zp)",   5}, {0x73, "NOP",        1},
    {0x74, "STZ zp,x",   4}, {0x75, "ADC zp,x",   4}, {0x76, "ROR zp,x",   6}, {0x77, "RMB7 zp",    5},
    {0x78, "SEI i",      2}, {0x79, "ADC a,y",    4}, {0x7A, "PLY s",      4}, {0x7B, "NOP",        1},
    {0x7C, "JMP (a,x)",  6}, {0x7D, "ADC a,x",    4}, {0x7E, "ROR a,x",    6}, {0x7F, "BBR7 r",     5},

    // --- ROW 8 ---
    {0x80, "BRA r",      3}, {0x81, "STA (zp,x)", 6}, {0x82, "NOP #",      2}, {0x83, "NOP",        1},
    {0x84, "STY zp",     3}, {0x85, "STA zp",     3}, {0x86, "STX zp",     3}, {0x87, "SMB0 zp",    5},
    {0x88, "DEY i",      2}, {0x89, "BIT #",      2}, {0x8A, "TXA i",      2}, {0x8B, "NOP",        1},
    {0x8C, "STY a",      4}, {0x8D, "STA a",      4}, {0x8E, "STX a",      4}, {0x8F, "BBS0 r",     5},

    // --- ROW 9 ---
    {0x90, "BCC r",      2}, {0x91, "STA (zp),y", 6}, {0x92, "STA (zp)",   5}, {0x93, "NOP",        1},
    {0x94, "STY zp,x",   4}, {0x95, "STA zp,x",   4}, {0x96, "STX zp,y",   4}, {0x97, "SMB1 zp",    5},
    {0x98, "TYA i",      2}, {0x99, "STA a,y",    5}, {0x9A, "TXS i",      2}, {0x9B, "NOP",        1},
    {0x9C, "STZ a",      4}, {0x9D, "STA a,x",    5}, {0x9E, "STZ a,x",    5}, {0x9F, "BBS1 r",     5},

    // --- ROW A ---
    {0xA0, "LDY #",      2}, {0xA1, "LDA (zp,x)", 6}, {0xA2, "LDX #",      2}, {0xA3, "NOP",        1},
    {0xA4, "LDY zp",     3}, {0xA5, "LDA zp",     3}, {0xA6, "LDX zp",     3}, {0xA7, "SMB2 zp",    5},
    {0xA8, "TAY i",      2}, {0xA9, "LDA #",      2}, {0xAA, "TAX i",      2}, {0xAB, "NOP",        1},
    {0xAC, "LDY a",      4}, {0xAD, "LDA a",      4}, {0xAE, "LDX a",      4}, {0xAF, "BBS2 r",     5},

    // --- ROW B ---
    {0xB0, "BCS r",      2}, {0xB1, "LDA (zp),y", 5}, {0xB2, "LDA (zp)",   5}, {0xB3, "NOP",        1},
    {0xB4, "LDY zp,x",   4}, {0xB5, "LDA zp,x",   4}, {0xB6, "LDX zp,y",   4}, {0xB7, "SMB3 zp",    5},
    {0xB8, "CLV i",      2}, {0xB9, "LDA a,y",    4}, {0xBA, "TSX i",      2}, {0xBB, "NOP",        1},
    {0xBC, "LDY a,x",    4}, {0xBD, "LDA a,x",    4}, {0xBE, "LDX a,y",    4}, {0xBF, "BBS3 r",     5},

    // --- ROW C ---
    {0xC0, "CPY #",      2}, {0xC1, "CMP (zp,x)", 6}, {0xC2, "NOP #",      2}, {0xC3, "NOP",        1},
    {0xC4, "CPY zp",     3}, {0xC5, "CMP zp",     3}, {0xC6, "DEC zp",     5}, {0xC7, "SMB4 zp",    5},
    {0xC8, "INY i",      2}, {0xC9, "CMP #",      2}, {0xCA, "DEX i",      2}, {0xCB, "WAI i",      3},
    {0xCC, "CPY a",      4}, {0xCD, "CMP a",      4}, {0xCE, "DEC a",      6}, {0xCF, "BBS4 r",     5},

    // --- ROW D ---
    {0xD0, "BNE r",      2}, {0xD1, "CMP (zp),y", 5}, {0xD2, "CMP (zp)",   5}, {0xD3, "NOP",        1},
    {0xD4, "NOP zp,x",   4}, {0xD5, "CMP zp,x",   4}, {0xD6, "DEC zp,x",   6}, {0xD7, "SMB5 zp",    5},
    {0xD8, "CLD i",      2}, {0xD9, "CMP a,y",    4}, {0xDA, "PHX s",      3}, {0xDB, "STP i",      3},
    {0xDC, "NOP a",      4}, {0xDD, "CMP a,x",    4}, {0xDE, "DEC a,x",    7}, {0xDF, "BBS5 r",     5},

    // --- ROW E ---
    {0xE0, "CPX #",      2}, {0xE1, "SBC (zp,x)", 6}, {0xE2, "NOP #",      2}, {0xE3, "NOP",        1},
    {0xE4, "CPX zp",     3}, {0xE5, "SBC zp",     3}, {0xE6, "INC zp",     5}, {0xE7, "SMB6 zp",    5},
    {0xE8, "INX i",      2}, {0xE9, "SBC #",      2}, {0xEA, "NOP i",      2}, {0xEB, "NOP",        1},
    {0xEC, "CPX a",      4}, {0xED, "SBC a",      4}, {0xEE, "INC a",      6}, {0xEF, "BBS6 r",     5},

    // --- ROW F ---
    {0xF0, "BEQ r",      2}, {0xF1, "SBC (zp),y", 5}, {0xF2, "SBC (zp)",   5}, {0xF3, "NOP",        1},
    {0xF4, "NOP zp,x",   4}, {0xF5, "SBC zp,x",   4}, {0xF6, "INC zp,x",   6}, {0xF7, "SMB7 zp",    5},
    {0xF8, "SED i",      2}, {0xF9, "SBC a,y",    4}, {0xFA, "PLX s",      4}, {0xFB, "NOP",        1},
    {0xFC, "NOP a",      4}, {0xFD, "SBC a,x",    4}, {0xFE, "INC a,x",    7}, {0xFF, "BBS7 r",     5}
};

/**
 * Function: get_cycles
 * -------------------
 * Returns the base clock cycles for an opcode. Every opcode is defined on
 * the W65C02S, so this never fails (kept as int for the existing interface).
 */
int get_cycles(uint8_t hex) {
    return pgm_read_byte(&W65C02S_TABLE[hex].cycles);
}
