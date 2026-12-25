#!/usr/bin/env python3
"""ROM-free fixture: an IPS patch that grows the ROM (src/iog_ips.c).

Applies a synthetic patch with the actual loader, then reads an HDMA table
from the cartridge through the framework's own table walk (cut out of
snesrecomp/runner/src/common_rtl.c). No game data is involved.
"""
from pathlib import Path
import argparse
import subprocess

ROOT = Path(__file__).resolve().parents[1]

HARNESS = r"""
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "iog_ips.c"
#include "snes/dma.h"
#include "common_rtl.h"
enum { kStock = 0x200000, kGrown = 0x280000, kTable = 0x1F0000 };
#define CHECK(c) do{if(!(c)){fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#c);exit(1);}checks++;}while(0)
static unsigned checks, writes;
static uint8_t written[16];
static const char *ips_path;
static SNESModActivationCallback activate_russian;
static Snes machine;
static Cart cart;
static Ppu ppu;
Snes *g_snes = &machine;
Ppu *g_ppu = &ppu;
uint8_t g_ram[0x20000];
const uint8_t *g_rom;
uint32_t g_cart_map_generation;
uint8_t g_ppu_wlog_src;
void ppu_write(Ppu *p, uint8_t reg, uint8_t value) { CHECK(p == &ppu && reg == 0x32); if (writes < 16) written[writes] = value; writes++; }
void snes_set_hdma_beam_enabled(Snes *snes, bool on) { (void)snes; (void)on; }
uint8_t *RomPtr(uint32_t p) { return cart.rom + ((p & 0x3fffff) % (uint32_t)cart.romSize); }   /* HiROM $C0-$FF */
#include "simple_hdma.inc"
void interp_bridge_set_interpret_all(int on) { (void)on; }
void SnesRa_SetBlocked(const char *why) { (void)why; }
void IogWorldInitialize(void) {}
bool IogWorldEnabled(void) { return false; }
bool IogWorldStockVerified(void) { return false; }
bool IogRandomizerActive(void) { return false; }
bool IogGaiaLabsSkippedForRussian(void) { return false; }
void IogNoticePush(const char *text) { (void)text; }
int snes_mod_runtime_feature_enabled_c(const char *p, const char *f) { (void)p; (void)f; return 0; }
int snes_mod_runtime_package_root_c(const char *p, const char *v, char *o, uint32_t n) { (void)p; (void)v; (void)o; (void)n; return 0; }
int snes_mod_runtime_feature_resource_path_c(const char *p, const char *f, const char *r, char *o, uint32_t n)
{ (void)p; (void)f; (void)r; snprintf(o, n, "%s", ips_path); return 1; }
int snes_mod_register_activation_plugin(const char *id, SNESModActivationCallback fn)
{ if (!strcmp(id, "iog.russian")) activate_russian = fn; return 1; }

static void raster(void)
{
    /* High in the stock image. One line of $11, one of $22, end: fixed colour ($2132), direct table. */
    static const uint8_t table[] = {1, 0x11, 1, 0x22, 0};
    memcpy(cart.rom + kTable, table, sizeof(table));
    DmaChannel channel = {.hdmaActive = true, .bAdr = 0x32, .aBank = 0xC0 + (kTable >> 16), .aAdr = (uint16_t)kTable};
    SimpleHdma walk;
    writes = 0;
    SimpleHdma_Init(&walk, &channel);
    for (int line = 0; line < 4; line++) SimpleHdma_DoLine(&walk);
}
int main(int argc, char **argv)
{
    CHECK(argc == 2);
    ips_path = argv[1];
    cart.type = CART_HIROM;
    cart.rom = calloc(1, kStock);
    cart.romSize = cart.romImageSize = kStock;
    g_rom = cart.rom;
    machine.cart = &cart;
    /* Keep the block after the image taken, so growing it has to move it. */
    void *behind = malloc(kStock);
    raster();
    CHECK(writes == 2 && written[0] == 0x11 && written[1] == 0x22);
    const uint8_t patch[] = {'P','A','T','C','H', 0x27,0xFF,0xFF, 0,1, 0x5A, 'E','O','F'};
    FILE *f = fopen(ips_path, "wb");
    CHECK(f && fwrite(patch, 1, sizeof(patch), f) == sizeof(patch));
    fclose(f);
    CHECK(activate_russian != NULL);
    activate_russian();
    CHECK(cart.romSize == kGrown && cart.rom[kGrown - 1] == 0x5A);
    raster();
    CHECK(writes == 2 && written[0] == 0x11 && written[1] == 0x22);   /* tables in the grown ROM still run */
    CHECK(g_rom == cart.rom);
    free(behind);
    free(cart.rom);
    printf("%u IPS growth assertions passed\n", checks);
    return 0;
}
"""


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--compiler', default='cc')
    p.add_argument('--out', type=Path, default=ROOT/'.local/ips-tests')
    args = p.parse_args()
    out = args.out.resolve()
    if not out.is_relative_to((ROOT/'.local').resolve()):
        p.error('test output must stay under ignored .local/')
    out.mkdir(parents=True, exist_ok=True)
    rtl = (ROOT/'snesrecomp/runner/src/common_rtl.c').read_text(encoding='utf-8')
    walk = rtl[rtl.index('static const uint8 *SimpleHdma_GetPtr('):]
    end = walk.index('void SimpleHdma_DoLine(')
    end = walk.index('\n}\n', end) + 3
    (out/'simple_hdma.inc').write_text(walk[:end], encoding='utf-8')
    source = out/'ips.c'
    source.write_text(HARNESS, encoding='utf-8')
    exe = out/'ips.exe'
    subprocess.run([args.compiler, '-std=c11', '-O1', '-Wall', '-Wextra', '-I'+str(out), '-I'+str(ROOT/'src'),
                    '-I'+str(ROOT/'snesrecomp/runner/src'), str(source), '-o', str(exe)], check=True)
    patch = out/'synthetic.ips'
    subprocess.run([str(exe), str(patch)], check=True)
    patch.unlink()


if __name__ == '__main__':
    main()
