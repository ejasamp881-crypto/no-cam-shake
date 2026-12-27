// No Cam Shake: mematikan guncangan kamera (tembakan, ledakan, dll.)
// Plugin AML untuk GTA SA Android.
#include <mod/amlmod.h>

MYMOD(net.sugushytam.nocamshake, No Cam Shake, 1.0, SugusHytam)

// Guncangan dengan posisi (mis. ledakan)
DECL_HOOK(void, CamShake, void* cam, float strength, float x, float y, float z);
void HookOf_CamShake(void* cam, float strength, float x, float y, float z)
{
    // sengaja kosong: guncangan dibuang
}

// Guncangan tanpa posisi (mis. senjata)
DECL_HOOK(void, CamShakeNoPos, void* cam, float strength);
void HookOf_CamShakeNoPos(void* cam, float strength)
{
}

extern "C" void OnModLoad()
{
    void* hGTASA = aml->GetLibHandle("libGTASA.so");
    if (!hGTASA) return;

    uintptr_t a = aml->GetSym(hGTASA, "_ZN7CCamera8CamShakeEffff");
    uintptr_t b = aml->GetSym(hGTASA, "_ZN7CCamera13CamShakeNoPosEf");
    if (a) HOOK(CamShake, a);
    if (b) HOOK(CamShakeNoPos, b);
}
