// SPDX-License-Identifier: GPL-2.0-only
// Gamepad Mod de fabrice35860-web — fichier ajouté ou modifié le 12 décembre 2026.
#ifndef FRF_PAD_H
#define FRF_PAD_H
#include <stdint.h>

enum { PAD_FIRE=1, PAD_NONE, PAD_KEY };
static const struct { char name[6]; uint8_t raw; } pad_actions[] = {
    {"",0}, {"FIRE",0}, {"NONE",0},
    {"ESC",0x45}, {"ENTER",0x44}, {"HELP",0x5f}, {"SPACE",0x40},
    {"F1",0x50}, {"F2",0x51}, {"F3",0x52}, {"F4",0x53}, {"F5",0x54},
    {"F6",0x55}, {"F7",0x56}, {"F8",0x57}, {"F9",0x58}, {"F10",0x59},
    {"PRTSC",0x5d} /* Astérisque du pavé numérique Amiga */
};
#define PAD_COUNT (sizeof(pad_actions)/sizeof(pad_actions[0]))

static inline uint8_t pad_parse(const char *s, unsigned len)
{
    if (!s || len < 2 || len > sizeof(pad_actions[0].name)) return 0;
    /* Une seule action pour les deux noms et les appuis simultanés. */
    if (len==2 && s[0]=='*' && !s[1]) {
        s="PRTSC";
        len=sizeof("PRTSC");
    }
    for (unsigned i=1; i<PAD_COUNT; ++i) {
        const char *name=pad_actions[i].name;
        unsigned j=0;
        while (j<len-1 && name[j]) {
            char c=s[j];
            if (c>='a' && c<='z') c-=('a'-'A');
            if (name[j]!=c) break;
            ++j;
        }
        if (j==len-1 && !name[j] && !s[j]) return i;
    }
    return 0;
}

static inline uint8_t pointer_parse(const char *s,unsigned len,int stick)
{
    if (!s || len>12) return 0;
    if (stick) return len==6 && !__builtin_memcmp(s,"MOUSE",6);
    if (len==11 && !__builtin_memcmp(s,"MOUSE_LEFT",11)) return 1;
    if (len==12 && !__builtin_memcmp(s,"MOUSE_RIGHT",12)) return 2;
    return 0;
}

#define PAD_SLOTS 4u
#define PAD_BUTTONS 9u
struct pad_state {
    uint8_t map[PAD_BUTTONS], active, fire;
    uint16_t held[PAD_SLOTS];
    uint32_t wanted, sent;
    uint8_t seen;
    uint8_t rs,lt,rt;
    uint8_t mouse_diag;
};
extern struct pad_state frf_pad;

/* CPU1 uniquement. Une touche reste enfoncée tant qu'une source la demande. */
static inline int pad_update(struct pad_state *p, unsigned slot, uint16_t buttons)
{
    if (p->held[slot] == buttons) return p->fire;
    p->held[slot]=buttons;
    unsigned all=0;
    for (unsigned i=0; i<PAD_SLOTS; ++i) all |= p->held[i];
    p->wanted=0;
    p->fire=0;
    for (unsigned i=0; i<PAD_BUTTONS; ++i) {
        if (!(all & (1u<<i))) continue;
        unsigned a=p->map[i];
        if (a == PAD_FIRE || (!a && i<6)) p->fire=1;
        if (a >= PAD_KEY) p->wanted |= 1u<<a;
    }
    return p->fire;
}

static inline int pad_report(struct pad_state *p, unsigned slot, const uint8_t *b)
{
    if (!__atomic_load_n(&p->active,__ATOMIC_ACQUIRE)) return !!(b[3]&0xf3u);
    /* A B X Y LB RB START BACK GUIDE */
    return pad_update(p,slot,(b[3]>>4) | ((b[3]&3u)<<4) |
                      ((b[2]&0x30u)<<2) | ((b[3]&4u)<<6));
}

extern int frf_vcia_pad_try(uint8_t raw);
static inline void pad_flush(struct pad_state *p)
{
    if (p->sent == p->wanted) return;
    for (unsigned phase=0; phase<2; ++phase) {
        uint32_t delta=phase ? p->wanted & ~p->sent : p->sent & ~p->wanted;
        while (delta) {
            unsigned i=__builtin_ctz(delta);
            if (!frf_vcia_pad_try(pad_actions[i].raw | (phase ? 0 : 0x80))) return;
            p->sent ^= 1u<<i;
            delta &= delta-1;
        }
    }
}
#endif
