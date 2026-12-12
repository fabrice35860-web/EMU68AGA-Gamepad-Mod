// SPDX-License-Identifier: GPL-2.0-only
// Gamepad Mod de fabrice35860-web — fichier ajouté ou modifié le 12 décembre 2026.
#ifndef FRF_POINTER_H
#define FRF_POINTER_H
#include "frf_pad.h"

/* Les deux producteurs s'exécutent sur CPU1. */
extern void aga_virtual_mouse_update(int dx,int dy,unsigned buttons);
struct pointer_source {
    int vx,vy,rx,ry;
    uint8_t lt,rt;
};
struct pointer_state {
    struct pointer_source source[PAD_SLOTS];
    unsigned physical,synthetic;
    uint8_t addr,idx;
    uint32_t last;
};
extern struct pointer_state pointer_state;

static inline void pointer_hid(uint8_t addr,uint8_t idx,int dx,int dy,unsigned buttons)
{
    struct pointer_state *p=&pointer_state;
    p->addr=addr;
    p->idx=idx;
    p->physical=buttons;
    aga_virtual_mouse_update(dx,dy,buttons | p->synthetic);
}

static inline void pointer_unmount(uint8_t addr,uint8_t idx)
{
    if (pointer_state.addr==addr && pointer_state.idx==idx && pointer_state.physical)
        pointer_hid(0,0,0,0,0);
}

static inline void pointer_buttons(void)
{
    struct pointer_state *p=&pointer_state;
    unsigned mask=0;
    for (unsigned i=0;i<PAD_SLOTS;++i)
        mask |= p->source[i].lt | p->source[i].rt;
    if (mask==p->synthetic) return;
    p->synthetic=mask;
    aga_virtual_mouse_update(0,0,p->physical | mask);
}

static inline void pointer_reset(unsigned slot)
{
    pointer_state.source[slot]=(struct pointer_source){0};
    pointer_buttons();
}

/* Racine entière, seulement au changement de rapport. */
static inline unsigned pointer_radius(unsigned sum)
{
    unsigned r=0;
    for (unsigned bit=32768;bit;bit>>=1) {
        unsigned t=r|bit;
        if (t*t<=sum) r=t;
    }
    return r;
}

static inline void pointer_report(unsigned slot,int x,int y,unsigned lt,unsigned rt)
{
    struct pointer_source *s=&pointer_state.source[slot];
    s->lt=lt >= (s->lt ? 48u : 80u) ? frf_pad.lt : 0;
    s->rt=rt >= (s->rt ? 48u : 80u) ? frf_pad.rt : 0;
    pointer_buttons();
    if (!frf_pad.rs) return;

    unsigned r=pointer_radius((unsigned)(x*x)+(unsigned)(y*y));
    int vx=0,vy=0;
    if (r>6554u) {
        unsigned d=(r>32768u ? 32768u : r)-6554u;
        /* 12 à 600 pas/s, courbe quadratique, diagonale normalisée. */
        int speed=12+(int)(588ull*d*d/(26214ull*26214u));
        vx=x*speed/(int)r;
        vy=y*speed/(int)r;
    }
    if (!vx || (vx<0)!=(s->vx<0)) s->rx=0;
    if (!vy || (vy<0)!=(s->vy<0)) s->ry=0;
    s->vx=vx;
    s->vy=vy;
}

static inline void pointer_tick(uint32_t now)
{
    struct pointer_state *p=&pointer_state;
    unsigned elapsed=now-p->last;
    if (elapsed<8) return;
    p->last=now;
    if (elapsed>16) elapsed=16;
    int dx=0,dy=0;
    for (unsigned i=0;i<PAD_SLOTS;++i) {
        struct pointer_source *s=&p->source[i];
        s->rx+=s->vx*(int)elapsed;
        s->ry+=s->vy*(int)elapsed;
        dx+=s->rx/1000;
        dy+=s->ry/1000;
        s->rx%=1000;
        s->ry%=1000;
    }
    if (dx || dy) aga_virtual_mouse_update(dx,dy,p->physical | p->synthetic);
}
#endif
