// GOLDEN_R_MEMHEAP: Android 11 changed MemoryHeapBase::init(int, void*, int, int, const char*)
// to take size_t - the old Samsung camera blob still asks for the int version.
#include <stddef.h>
extern "C" int _ZN7android14MemoryHeapBase4initEiPvjiPKc(void *thiz, int fd, void *base,
        size_t size, int flags, const char *device);
extern "C" int _ZN7android14MemoryHeapBase4initEiPviiPKc(void *thiz, int fd, void *base,
        int size, int flags, const char *device) {
    return _ZN7android14MemoryHeapBase4initEiPvjiPKc(thiz, fd, base, (size_t)size, flags, device);
}
