// SPDX-License-Identifier: GPL-2.0-only
// Gamepad Mod de fabrice35860-web — fichier ajouté ou modifié le 12 décembre 2026.
#include <assert.h>
#include <stdio.h>
#include "frf_tinyusb_xpad_vendor.c"
struct pad_state frf_pad;
static int joy, fire, blocked, n;
static uint8_t events[64];
void aga_virtual_joy_set(int port,uint16_t j,int f)
{
    assert(port==1);
    joy=j;
    fire=f;
}
int frf_vcia_pad_try(uint8_t raw)
{
    if(blocked) return 0;
    assert(n<64);
    events[n++]=raw;
    return 1;
}
static void report(unsigned slot,unsigned dp,unsigned btn)
{
    uint8_t b[20]={0,20,dp,btn};
    assert(frf_xpad_decode_report(slot,1,b,sizeof b));
}
static int mx,my;
static unsigned mb;
void aga_virtual_mouse_update(int dx,int dy,unsigned buttons)
{
    mx+=dx;
    my+=dy;
    mb=buttons;
}
static void test_pointer(void)
{
    assert(pointer_parse("MOUSE",6,1)==1);
    assert(pointer_parse("MOUSE_LEFT",11,0)==1);
    assert(pointer_parse("MOUSE_RIGHT",12,0)==2);
    assert(!pointer_parse("MOUSE_LEFT",11,1));
    assert(!pointer_parse("MOUSE_RIGHT!",12,0));
    assert(!pointer_parse("MOUSE",6,0));
    assert(!pointer_parse(NULL,6,1) && !pointer_parse("MOUSE",~0u,1));
    uint8_t b[20]={0,20,1,16,255,255,0,0,0,0,255,127,0,128};
    assert(frf_xpad_decode_report(0,1,b,20));
    pointer_tick(8);
    assert(!mx && !my && !mb && joy==256 && fire);
    frf_pad.active=frf_pad.rs=frf_pad.lt=1;
    frf_pad.rt=2;
    assert(!frf_xpad_decode_report(0,1,b,13));
    assert(!mb);
    assert(frf_xpad_decode_report(0,1,b,20));
    pointer_tick(16);
    assert(mx==3 && my==3 && mb==3 && joy==256 && fire);
    pointer_report(0,4000,-4000,47,0);
    pointer_tick(24);
    assert(mx==3 && my==3 && !mb);
    mx=my=0;
    pointer_report(0,-32768,0,79,0);
    assert(!mb);
    for(unsigned t=25;t<=1024;t++) pointer_tick(t);
    assert(mx==-600 && !my);
    pointer_report(0,0,-7000,80,0);
    assert(mb==1);
    for(unsigned t=1032;t<=2024;t+=8) pointer_tick(t);
    assert(my==-12);
    pointer_report(0,0,0,48,0);
    assert(mb==1);
    pointer_hid(3,0,2,1,2);
    assert(mb==3 && mx==-598 && my==-11);
    pointer_report(0,0,0,0,0);
    assert(mb==2);
    pointer_report(1,0,0,0,100);
    pointer_unmount(3,0);
    assert(mb==2);
    pointer_report(0,32767,0,100,100);
    xpads[0].addr=1; xpads[0].kind=1;
    driver_close(1);
    pointer_tick(50000);
    assert(mb==2 && mx==-598 && my==-11);
    pointer_reset(1);
    assert(!mb);
    pointer_state.last=UINT32_MAX-3;
    pointer_report(0,0,-32768,0,0);
    pointer_tick(4);
    assert(my==-15);
    pointer_tick(10004);
    assert(my==-25);
    driver_deinit();
    pointer_tick(10020);
    assert(my==-25 && !mb);
    frf_pad=(struct pad_state){0};
    puts("Stick, gâchettes, coexistence HID et déconnexion OK");
}
int main(void)
{
    test_pointer();
    assert(frf_xpad_interface_kind(0x045e,0,0,255,93,1)==1);
    assert(!pad_parse(NULL,3) && !pad_parse("F10",0xffffffff));
    assert(!pad_parse("F10!",4) && !pad_parse("F10",3));
    assert(!pad_parse("PRINTSCREEN",12) && !pad_parse("ZZ",3));
    for(unsigned i=1;i<PAD_COUNT;i++)
        assert(pad_parse(pad_actions[i].name,strlen(pad_actions[i].name)+1)==i);
    for(unsigned i=0;i<256;i++) {
        report(0,0x30,i);
        assert(fire==!!(i&0xf3) && !n);
    }
    frf_pad.active=1;
    frf_pad.map[2]=frf_pad.map[3]=pad_parse("F10",4);
    frf_pad.map[1]=pad_parse("ESC",4);
    frf_pad.map[4]=pad_parse("NONE",5);
    frf_pad.map[6]=pad_parse("ENTER",6);
    frf_pad.map[7]=pad_parse("FIRE",5);
    report(0,1,0x41);
    assert(!fire && joy==256 && n==1 && events[0]==0x59);
    report(0,1,0xc0);
    report(0,0,0x80);
    report(1,0,0x40);
    report(0,0,0x30);
    assert(fire && n==2 && events[1]==0x45);
    xpads[1].addr=2; xpads[1].kind=1;
    xpads[0].addr=1; xpads[0].kind=1;
    driver_close(2);
    assert(n==3 && events[2]==0xd9 && fire);
    blocked=1;
    driver_close(1);
    assert(n==3 && !fire);
    blocked=0;
    pad_flush(&frf_pad);
    assert(n==4 && events[3]==0xc5);
    report(0,0x30,0);
    assert(fire && events[4]==0x44);
    report(0,0,2);
    assert(fire && events[5]==0xc4);
    uint8_t b[20]={0,20,0,0,0,0,0,100};
    assert(!frf_xpad_decode_report(0,1,b,13));
    assert(frf_xpad_decode_report(0,1,b,20) && joy==3 && !fire);
    b[0]=0x20; b[4]=0x40;
    assert(frf_xpad_decode_report(0,2,b,20) && fire && n==6);
    report(0,0,4);
    assert(!fire && n==6); /* GUIDE absent du profil */
    frf_pad.map[7]=pad_parse("SPACE",6);
    frf_pad.map[8]=pad_parse("F10",4);
    report(0,0,0);
    report(0,0x20,4);
    assert(!fire && n==8 && events[6]==0x40 && events[7]==0x59);
    report(0,0,0x44);
    assert(!fire && n==9 && events[8]==0xc0);
    report(0,0,0x40);
    assert(!fire && n==9);
    report(0,0,0);
    assert(!fire && n==10 && events[9]==0xd9);
    report(0,0,4);
    assert(!fire && n==11 && events[10]==0x59);
    xpads[0].addr=1; xpads[0].kind=1;
    driver_close(1);
    assert(!fire && n==12 && events[11]==0xd9);
    frf_pad.map[8]=pad_parse("NONE",5);
    report(0,0,4);
    assert(!fire && n==12);
    puts("XInput, BACK, GUIDE, F10 partagé et déconnexion OK");
    report(0,0,0);
    uint8_t prt=pad_parse("PrtSc",6);
    assert(prt>=PAD_KEY && pad_actions[prt].raw==0x5d);
    assert(prt==pad_parse("PRTSC",6) && prt==pad_parse("prtsc",6));
    assert(prt==pad_parse("*",2));
    assert(!pad_parse("**",3) && !pad_parse("*!",2) && !pad_parse("PrtSc",5));
    frf_pad.map[8]=prt;
    frf_pad.map[2]=pad_parse("*",2);
    report(0,0,4);
    assert(!fire && n==13 && events[12]==0x5d);
    report(0,0,0x44);
    report(0,0,0x40);
    assert(!fire && n==13);
    report(0,0,0);
    assert(n==14 && events[13]==0xdd);
    report(0,0,0x40);
    assert(!fire && n==15 && events[14]==0x5d);
    xpads[0].addr=1; xpads[0].kind=1;
    driver_close(1);
    assert(n==16 && events[15]==0xdd);
    puts("PrtSc et * : appui, chevauchement, relâchement et retrait OK");
}
