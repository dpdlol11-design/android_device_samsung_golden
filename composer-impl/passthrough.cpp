// GOLDEN_R: in-process HWC passthrough for the U8500 (framebuffer is only usable in the
// process that opened it, so the composer must run inside SurfaceFlinger).
#define LOG_TAG "HwcPassthrough"

#include <android/hardware/graphics/composer/2.1/IComposer.h>
#include <composer-passthrough/2.1/HwcLoader.h>

using android::hardware::graphics::composer::V2_1::IComposer;
using android::hardware::graphics::composer::V2_1::passthrough::HwcLoader;

extern "C" IComposer* HIDL_FETCH_IComposer(const char* /* name */) {
    return HwcLoader::load();
}
