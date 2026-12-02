/* Host replacements for the NitroSDK card (cartridge) layer. On the DS, ROM reads go through
 * the ARM7 and a card thread; here they read the user's ROM file directly and finish at once.
 * The SDK's FS archive code (compiled unchanged) sits on top of these. */
#include <nitro.h>
#include "pc_platform.h"

void CARD_Init(void) {}
BOOL CARD_IsPulledOut(void) { return FALSE; }
void CARD_LockRom(u16 lock_id) { (void)lock_id; }
void CARD_UnlockRom(u16 lock_id) { (void)lock_id; }
BOOL CARD_TryWaitRomAsync(void) { return TRUE; }
void CARD_WaitRomAsync(void) {}

void CARDi_ReadRom(u32 dma, const void *src, void *dst, u32 len, MIDmaCallback callback, void *arg, BOOL is_async) {
    (void)dma;
    (void)is_async;
    pc_rom_read((u32)src, dst, len);
    if (callback != NULL) {
        callback(arg);
    }
}

/* Anti-piracy checks (lib/dsprot, and a card status read): answer as a genuine cartridge in a real DS.
 * Answering 0 to all of them (the generated offline stubs) reads as a pirated copy, and the game then
 * punishes it: every field map load and exit adds system tasks that never end, until the task pool
 * runs out and a map change crashes. The "not" checks run their callback when they pass. */
static u32 Passes(void *callback) {
    if (callback != NULL) ((void (*)(void))callback)();
    return 1;
}
u32 DSProt_DetectFlashcart(void *callback) { (void)callback; return 0; }
u32 DSProt_DetectEmulator(void *callback) { (void)callback; return 0; }
u32 DSProt_DetectDummy(void *callback) { (void)callback; return 0; }
u32 DSProt_DetectNotFlashcart(void *callback) { return Passes(callback); }
u32 DSProt_DetectNotEmulator(void *callback) { return Passes(callback); }
u32 DSProt_DetectNotDummy(void *callback) { return Passes(callback); }
int CARD_SpiWaitGetStatus(void) { return 0xAA; } /* what the game expects from its own cartridge */
