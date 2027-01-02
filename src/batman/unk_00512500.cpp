// batman/unk_00512500.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include <new>
#include "../nu2api/nu3d/numtl.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

struct WORLDINFO_s;

// Slot order from the PC vtable at 0x0085d75c (src/batman/unk_004f6ca0.cpp).
#include "interactivedisplay_unk.h"
f32 g_unk00944bb0[4] = {1.0f, 1.0f, 0.0f, 1.0f}; // unreferenced

// Mac: LoadScreenDisplay (same file on the Mac, right after
// LightFlickerOverlay).
class LoadScreenDisplay : public InteractiveDisplay {
  public:
    void Unk00512530();
    virtual void InitializePerm(char *name, variptr_u *buf, variptr_u *end);
    virtual void Update(f32 dt);
    virtual void Render();
};

static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

void LoadScreenDisplay::Unk00512530() {
    depth += 0.05f;
}

void LoadScreenDisplay::InitializePerm(char *name, variptr_u *buf, variptr_u *end) {
    LoadSettings(name);
    InteractiveDisplay::InitializePerm(name, buf, end);
}

void LoadScreenDisplay::Update(f32 dt) {
    InteractiveDisplay::Update(dt);
}

void LoadScreenDisplay::Render() {
    depth = 0.0f;
    RenderBackground(0, 0, 0, 0);
    depth += 0.05f;
    m_bForceAllVisible = 0;
}
