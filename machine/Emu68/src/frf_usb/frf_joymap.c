// Gamepad Mod de fabrice35860-web — fichier ajouté ou modifié le 12 décembre 2026.
/* SPDX-License-Identifier: GPL-2.0-or-later
 * External joystick bit assignment profile.
 * Persistent source: Raspberry Pi FAT32 config via emu68.dtbo properties.
 * Missing/invalid profile falls back to verified R40a low-nibble Fire1.
 */
#include <stdint.h>
#include <devicetree.h>
#include <support.h>
#include "frf_joymap.h"
#include "frf_pad.h"

static int bit_map[4]={-1,-1,-1,-1};
static int profile_active;

static int read_bit(of_node_t *n,const char *name)
{
    of_property_t *p=n?dt_find_property(n,name):0;
    if(!p || p->op_length<4u)return -1;
    uint32_t v=BE32(*(uint32_t*)p->op_value);
    return v<32u?(int)v:-1;
}
struct pad_state frf_pad;

static uint8_t pointer_option(of_node_t *node,const char *name,int stick)
{
    of_property_t *p=dt_find_property(node,name);
    return p ? pointer_parse((const char *)p->op_value,p->op_length,stick) : 0;
}

static void pad_init(void)
{
    static const char *const names[PAD_BUTTONS]={"a","b","x","y","lb","rb","start","back","guide"};
    of_node_t *node=dt_find_node("/frfpad");
    uint8_t active=0;
    if (!node) return;
    for (unsigned i=0; i<PAD_BUTTONS; ++i) {
        of_property_t *prop=dt_find_property(node,names[i]);
        if (!prop) continue;
        frf_pad.map[i]=pad_parse((const char *)prop->op_value,prop->op_length);
        if (frf_pad.map[i]) active=1;
    }
    frf_pad.rs=pointer_option(node,"rs",1);
    frf_pad.lt=pointer_option(node,"lt",0);
    frf_pad.rt=pointer_option(node,"rt",0);
    if (frf_pad.rs || frf_pad.lt || frf_pad.rt) active=1;
#ifdef FRF_MOUSE_DIAG4
    /* Test temporaire sur profil actif, même sans les options souris. */
    if (active) {
        frf_pad.mouse_diag = !dt_find_property(node,"rs") ? 1 :
            (frf_pad.rs && frf_pad.lt==1 && frf_pad.rt==2) ? 3 : 2;
        frf_pad.rs=1;
        frf_pad.lt=1;
        frf_pad.rt=2;
    }
#endif
    __atomic_store_n(&frf_pad.active,active,__ATOMIC_RELEASE);
}

void frf_joymap_init(void)
{
    pad_init();
    of_node_t *n=dt_find_node("/emu68/joystick");
    bit_map[0]=read_bit(n,"fire1-bit");
    bit_map[1]=read_bit(n,"fire2-bit");
    bit_map[2]=read_bit(n,"fire3-bit");
    bit_map[3]=read_bit(n,"fire4-bit");
    profile_active=n && dt_find_property(n,"profile-enable") &&
                   bit_map[0]>=0;
}
uint32_t frf_joymap_apply(uint32_t decoded)
{
    if(!profile_active)
        return decoded & 0x0fu; /* preserve Fire1/2/3/4 independently */
    uint32_t logical=0;
    for(unsigned i=0;i<4u;i++)
        if(bit_map[i]>=0 && (decoded&(1u<<(unsigned)bit_map[i])))
            logical|=1u<<i;
    return logical;
}
void frf_joymap_get(int out_bits[4],int *active)
{
    if(out_bits)for(unsigned i=0;i<4u;i++)out_bits[i]=bit_map[i];
    if(active)*active=profile_active;
}
