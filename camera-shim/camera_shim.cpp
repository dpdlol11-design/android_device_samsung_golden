/*
 * camera_shim for the GT-I8190 (golden) Jelly Bean STE camera HAL on Android 8.1.
 * Provides symbols that camera.vendor.montblanc.so imports but that no longer
 * exist (or changed ABI) in Oreo. Loaded into the blob via TARGET_LD_SHIM_LIBS.
 */
#define LOG_TAG "camera_shim"

#include <new>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <log/log.h>
#include <cutils/native_handle.h>
#include <binder/IMemory.h>
#include <binder/MemoryBase.h>
#include <ui/GraphicBuffer.h>
#include <ui/GraphicBufferAllocator.h>

using namespace android;

#define EXPORT extern "C" __attribute__((visibility("default")))

/* ---------- android_atomic_inc/dec (removed from libcutils exports) ---------- */
EXPORT int32_t android_atomic_inc(volatile int32_t* addr) {
    return __atomic_fetch_add(addr, 1, __ATOMIC_SEQ_CST);
}
EXPORT int32_t android_atomic_dec(volatile int32_t* addr) {
    return __atomic_fetch_sub(addr, 1, __ATOMIC_SEQ_CST);
}

/* ---------- CameraParameters keys from the STE/Samsung JB tree ---------- */
extern "C" {
extern const char _ZN7android16CameraParameters15SCENE_MODE_TEXTE[];
extern const char _ZN7android16CameraParameters17KEY_RECORD_STRIDEE[];
extern const char _ZN7android16CameraParameters19SCENE_MODE_DUSKDAWNE[];
extern const char _ZN7android16CameraParameters20SCENE_MODE_BACKLIGHTE[];
extern const char _ZN7android16CameraParameters20SCENE_MODE_FALLCOLORE[];
extern const char _ZN7android16CameraParameters21PIXEL_FORMAT_YUV420MBE[];
extern const char _ZN7android16CameraParameters23KEY_RECORD_SLICE_HEIGHTE[];
__attribute__((visibility("default"))) const char _ZN7android16CameraParameters15SCENE_MODE_TEXTE[] = "text";
__attribute__((visibility("default"))) const char _ZN7android16CameraParameters17KEY_RECORD_STRIDEE[] = "record-stride";
__attribute__((visibility("default"))) const char _ZN7android16CameraParameters19SCENE_MODE_DUSKDAWNE[] = "dusk-dawn";
__attribute__((visibility("default"))) const char _ZN7android16CameraParameters20SCENE_MODE_BACKLIGHTE[] = "back-light";
__attribute__((visibility("default"))) const char _ZN7android16CameraParameters20SCENE_MODE_FALLCOLORE[] = "fall-color";
__attribute__((visibility("default"))) const char _ZN7android16CameraParameters21PIXEL_FORMAT_YUV420MBE[] = "yuv420mb";
__attribute__((visibility("default"))) const char _ZN7android16CameraParameters23KEY_RECORD_SLICE_HEIGHTE[] = "record-slice-height";
}

/* ---------- DurationTimer (removed from libutils) ---------- */
struct JBDurationTimer { struct timeval start, stop; };
EXPORT void _ZN7android13DurationTimer5startEv(JBDurationTimer* t) { gettimeofday(&t->start, NULL); }
EXPORT void _ZN7android13DurationTimer4stopEv(JBDurationTimer* t)  { gettimeofday(&t->stop, NULL); }
EXPORT long long _ZNK7android13DurationTimer13durationUsecsEv(const JBDurationTimer* t) {
    return (long long)(t->stop.tv_sec - t->start.tv_sec) * 1000000LL +
           (t->stop.tv_usec - t->start.tv_usec);
}

/* ---------- MemoryBase with JB 'long' ssize_t mangling ---------- */
EXPORT void _ZN7android10MemoryBaseC1ERKNS_2spINS_11IMemoryHeapEEElj(
        void* self, const sp<IMemoryHeap>& heap, long offset, unsigned int size) {
    new (self) MemoryBase(heap, (ssize_t)offset, size);
}
EXPORT void _ZN7android10MemoryBaseC2ERKNS_2spINS_11IMemoryHeapEEElj(
        void* self, const sp<IMemoryHeap>& heap, long offset, unsigned int size) {
    new (self) MemoryBase(heap, (ssize_t)offset, size);
}
/* C++ linkage with an explicit symbol name (sret/this order matches the member function) */
__attribute__((visibility("default"))) sp<IMemoryHeap> jb_memorybase_getMemory(
        const MemoryBase* self, long* offset, unsigned int* size)
        __asm__("_ZNK7android10MemoryBase9getMemoryEPlPj");
sp<IMemoryHeap> jb_memorybase_getMemory(const MemoryBase* self, long* offset, unsigned int* size) {
    ssize_t o = 0; size_t s = 0;
    sp<IMemoryHeap> heap = self->getMemory(&o, &s);
    if (offset) *offset = (long)o;
    if (size) *size = (unsigned int)s;
    return heap;
}

/* ---------- GraphicBufferAllocator::alloc (JB signature) ---------- */
EXPORT int _ZN7android22GraphicBufferAllocator5allocEjjiiPPK13native_handlePi(
        GraphicBufferAllocator* self, uint32_t w, uint32_t h, int format, int usage,
        buffer_handle_t* handle, int* stride) {
    uint32_t s = 0;
    status_t err = self->allocate(w, h, format, 1, (uint64_t)(uint32_t)usage,
                                  handle, &s, 0, "camera.vendor");
    if (stride) *stride = (int)s;
    return err;
}

/* ---------- GraphicBuffer: Jelly Bean object layout replica ----------
 * The blob allocates 124 bytes and manages the reference count inline
 * (atomic on offset 100, delete through vtable slot 5 at offset 0), so the
 * object must use the JB layout instead of Oreo's GraphicBuffer.
 *   0   vptr (Flattenable)
 *   4   ANativeWindowBuffer (96 bytes, JB layout)
 *   100 refcount (LightRefBase)
 *   104 owner, 108 wrapped ANativeWindowBuffer*, rest unused
 */
struct JBNativeBuffer {             /* JB ANativeWindowBuffer */
    int magic, version;
    void* reserved[4];
    void (*incRef)(void*);
    void (*decRef)(void*);
    int width, height, stride, format, usage;
    void* reserved2[2];
    const native_handle_t* handle;
    void* reserved_proc[8];
};
struct JBGraphicBuffer {
    void** vptr;
    JBNativeBuffer nb;
    volatile int32_t refs;
    uint8_t owner;
    ANativeWindowBuffer* wrapped;
    uint32_t pad[3];
};
static_assert(sizeof(JBNativeBuffer) == 96, "JB ANWB size");
static_assert(sizeof(JBGraphicBuffer) == 124, "JB GraphicBuffer size");

enum { ownNone = 0, ownHandle = 1, ownData = 2 };

static void jbgb_destroy(JBGraphicBuffer* gb) {
    if (gb->owner == ownHandle && gb->nb.handle) {
        native_handle_close(gb->nb.handle);
        native_handle_delete(const_cast<native_handle_t*>(gb->nb.handle));
    } else if (gb->owner == ownData && gb->nb.handle) {
        GraphicBufferAllocator::get().free(gb->nb.handle);
    }
    gb->nb.handle = NULL;
    if (gb->wrapped) {
        gb->wrapped->common.decRef(&gb->wrapped->common);
        gb->wrapped = NULL;
    }
}
static int  jbgb_zero(void*) { return 0; }
static void jbgb_dtor(JBGraphicBuffer* gb) { jbgb_destroy(gb); }
static void jbgb_deleting_dtor(JBGraphicBuffer* gb) { jbgb_destroy(gb); ::operator delete(gb); }
static void* jbgb_vtable[6] = {
    (void*)jbgb_zero, (void*)jbgb_zero, (void*)jbgb_zero, (void*)jbgb_zero,
    (void*)jbgb_dtor, (void*)jbgb_deleting_dtor,
};
static void jbgb_incref(void* base) {
    JBGraphicBuffer* gb = (JBGraphicBuffer*)((char*)base - 4);
    __atomic_fetch_add(&gb->refs, 1, __ATOMIC_SEQ_CST);
}
static void jbgb_decref(void* base) {
    JBGraphicBuffer* gb = (JBGraphicBuffer*)((char*)base - 4);
    if (__atomic_fetch_sub(&gb->refs, 1, __ATOMIC_SEQ_CST) == 1)
        jbgb_deleting_dtor(gb);
}
static void jbgb_init(JBGraphicBuffer* gb) {
    memset(gb, 0, sizeof(*gb));
    gb->vptr = jbgb_vtable;
    gb->nb.magic = ('_' << 24) | ('b' << 16) | ('f' << 8) | 'r';   /* ANDROID_NATIVE_BUFFER_MAGIC */
    gb->nb.version = sizeof(JBNativeBuffer);
    gb->nb.incRef = jbgb_incref;
    gb->nb.decRef = jbgb_decref;
}

/* GraphicBuffer(ANativeWindowBuffer* buffer, bool keepOwnership) */
EXPORT void _ZN7android13GraphicBufferC1EP19ANativeWindowBufferb(
        JBGraphicBuffer* gb, ANativeWindowBuffer* buffer, bool keepOwnership) {
    jbgb_init(gb);
    gb->owner = keepOwnership ? ownHandle : ownNone;
    if (!buffer) return;
    gb->nb.width  = buffer->width;
    gb->nb.height = buffer->height;
    gb->nb.stride = buffer->stride;
    gb->nb.format = buffer->format;
    gb->nb.usage  = buffer->usage_deprecated;
    gb->nb.handle = buffer->handle;
    gb->wrapped = buffer;
    buffer->common.incRef(&buffer->common);
}

/* GraphicBuffer(w, h, format, usage, stride, native_handle_t*, bool keepOwnership) */
EXPORT void _ZN7android13GraphicBufferC1EjjijjP13native_handleb(
        JBGraphicBuffer* gb, uint32_t w, uint32_t h, int format, uint32_t usage,
        uint32_t stride, native_handle_t* handle, bool keepOwnership) {
    jbgb_init(gb);
    gb->owner = keepOwnership ? ownHandle : ownNone;
    gb->nb.width  = (int)w;
    gb->nb.height = (int)h;
    gb->nb.stride = (int)stride;
    gb->nb.format = format;
    gb->nb.usage  = (int)usage;
    gb->nb.handle = handle;
}

/* Make sure the allocator singleton is created by libui (with the right size)
 * before the blob's inlined Singleton<GraphicBufferAllocator>::getInstance runs. */
__attribute__((constructor)) static void camera_shim_init() {
    (void)GraphicBufferAllocator::get();
    ALOGI("camera shim loaded");
}

/* ---------- GOLDEN_RIL_COMPAT: libsec-ril.so uses the old unsigned-short char16_t mangling ---------- */
#include <binder/Parcel.h>
__attribute__((visibility("default"))) status_t jb_parcel_writeString16(
        Parcel* parcel, const char16_t* str, size_t len)
        __asm__("_ZN7android6Parcel13writeString16EPKtj");
status_t jb_parcel_writeString16(Parcel* parcel, const char16_t* str, size_t len) {
    return parcel->writeString16(str, len);
}
