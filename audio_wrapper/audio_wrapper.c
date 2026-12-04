/*
 * audio.primary.DB8520H.so wrapper for LineageOS 15.1 on GT-I8190 (golden).
 * Presents an AUDIO_DEVICE_API_VERSION_2_0 device to Android 8.1 and forwards to the
 * Samsung JB-era (version 1.0) HAL loaded from audio.primary.DB8520H.so.
 * Legacy struct offsets were read from the blob's adev_open/open_*_stream code.
 */
#include <stddef.h>
#include <stdint.h>

typedef long w_ssize_t;
extern void *dlopen(const char *, int);
extern void *dlsym(void *, const char *);
extern const char *dlerror(void);
extern void *calloc(size_t, size_t);
extern void free(void *);
extern char *strstr(const char *, const char *);
extern unsigned long strtoul(const char *, char **, int);
extern int snprintf(char *, size_t, const char *, ...);
extern size_t strlen(const char *);
extern char *strdup(const char *);
extern int __android_log_print(int, const char *, const char *, ...);
#define TAG "audio_wrapper"
#define LOGI(...) __android_log_print(4, TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(6, TAG, __VA_ARGS__)
#define RTLD_NOW 2
#define LEGACY_PATH "/system/lib/hw/audio.primary.DB8520H.so"

typedef void *fp;
/* ---------- generic hw structs (unchanged since JB) ---------- */
struct hw_module_t;
struct hw_device_t {
    uint32_t tag; uint32_t version; struct hw_module_t *module;
    uint32_t reserved[12];
    int (*close)(struct hw_device_t *);
};
struct hw_module_methods_t { int (*open)(const struct hw_module_t *, const char *, struct hw_device_t **); };
struct hw_module_t {
    uint32_t tag; uint16_t module_api_version; uint16_t hal_api_version;
    const char *id, *name, *author;
    struct hw_module_methods_t *methods;
    void *dso;
    uint32_t reserved[32 - 7];
};

/* ---------- Android 8.1 layouts (with spare NULL slots at the end) ---------- */
struct audio_stream {
    fp get_sample_rate, set_sample_rate, get_buffer_size, get_channels, get_format,
       set_format, standby, dump, get_device, set_device, set_parameters, get_parameters,
       add_audio_effect, remove_audio_effect;
};
struct w_out {
    struct audio_stream common;
    fp get_latency, set_volume, write, get_render_position, get_next_write_timestamp,
       set_callback, pause, resume, drain, flush, get_presentation_position, start, stop,
       create_mmap_buffer, get_mmap_position;
    fp spare[16];
    void *legacy;
};
struct w_in {
    struct audio_stream common;
    fp set_gain, read, get_input_frames_lost, get_capture_position, start, stop,
       create_mmap_buffer, get_mmap_position;
    fp spare[16];
    void *legacy;
};
struct w_dev {
    struct hw_device_t common;
    fp get_supported_devices, init_check, set_voice_volume, set_master_volume,
       get_master_volume, set_mode, set_mic_mute, get_mic_mute, set_parameters,
       get_parameters, get_input_buffer_size, open_output_stream, close_output_stream,
       open_input_stream, close_input_stream, dump, set_master_mute, get_master_mute,
       create_audio_patch, release_audio_patch, get_audio_port, set_audio_port_config;
    fp spare[16];
    void *legacy;
};

/* ---------- legacy (Samsung JB) offsets ---------- */
#define LF(obj, off) (*(void **)((char *)(obj) + (off)))
/* device */
#define L_GET_SUPPORTED 0x40
#define L_INIT_CHECK    0x44
#define L_SET_VOICE_VOL 0x48
#define L_SET_MASTER_VOL 0x4c
#define L_GET_MASTER_VOL 0x50
#define L_SET_MODE      0x54
#define L_SET_MIC_MUTE  0x58
#define L_GET_MIC_MUTE  0x5c
#define L_SET_PARAMS    0x60
#define L_GET_PARAMS    0x64
#define L_GET_IN_BUFSZ  0x68
#define L_OPEN_OUT      0x6c
#define L_CLOSE_OUT     0x70
#define L_OPEN_IN       0x7c
#define L_CLOSE_IN      0x80
#define L_DUMP          0x84
/* stream common: same order as Android 8 (index * 4) */
#define S(i) ((i) * 4)
/* out */
#define LO_GET_LATENCY 0x38
#define LO_SET_VOLUME  0x3c
#define LO_WRITE       0x40
#define LO_GET_RENDER  0x44
/* in */
#define LI_SET_GAIN    0x38
#define LI_READ        0x3c
#define LI_FRAMES_LOST 0x40

/* JB 4.1 input device bits = (Android 4.2+ bits without AUDIO_DEVICE_BIT_IN) << 16 */
static uint32_t in_dev_to_legacy(uint32_t d)
{
    /* GOLDEN_SAMSUNG_INDEV: Samsung ANM input device bits (from the driver's own table) */
    if (d & 0x80000000u) {
        uint32_t b = d & 0x7FFFFFFFu;
        if (b & 0x10) return 0x400000;    /* WIRED_HEADSET        -> headset mic */
        if (b & 0x08) return 0x200000;    /* BLUETOOTH_SCO_HEADSET -> BT in     */
        return 0x100000;                  /* BUILTIN_MIC, BACK_MIC, default -> main mic */
    }
    if (d == 0) return 0;
    return d;
}

/* ---------- stream common forwarding ---------- */
#define LEG(s) (((struct w_out *)0, 0), *(void **)((char *)(s) + legacy_off_of(s)))
static void *out_leg(const void *s) { return ((const struct w_out *)s)->legacy; }
static void *in_leg(const void *s)  { return ((const struct w_in *)s)->legacy; }

#define COMMON_FWD(P, LEGF) \
static uint32_t P##_get_sample_rate(const void *s) { void *l = LEGF(s); return ((uint32_t (*)(void *))LF(l, S(0)))(l); } \
static int P##_set_sample_rate(void *s, uint32_t r) { void *l = LEGF(s); return ((int (*)(void *, uint32_t))LF(l, S(1)))(l, r); } \
static size_t P##_get_buffer_size(const void *s) { void *l = LEGF(s); return ((size_t (*)(void *))LF(l, S(2)))(l); } \
static uint32_t P##_get_channels(const void *s) { void *l = LEGF(s); return ((uint32_t (*)(void *))LF(l, S(3)))(l); } \
static int P##_get_format(const void *s) { void *l = LEGF(s); return ((int (*)(void *))LF(l, S(4)))(l); } \
static int P##_set_format(void *s, int f) { void *l = LEGF(s); return ((int (*)(void *, int))LF(l, S(5)))(l, f); } \
static int P##_standby(void *s) { void *l = LEGF(s); return ((int (*)(void *))LF(l, S(6)))(l); } \
static int P##_dump(const void *s, int fd) { void *l = LEGF(s); return LF(l, S(7)) ? ((int (*)(void *, int))LF(l, S(7)))(l, fd) : 0; } \
static uint32_t P##_get_device(const void *s) { void *l = LEGF(s); return LF(l, S(8)) ? ((uint32_t (*)(void *))LF(l, S(8)))(l) : 0; } \
static int P##_set_device(void *s, uint32_t d) { void *l = LEGF(s); return LF(l, S(9)) ? ((int (*)(void *, uint32_t))LF(l, S(9)))(l, d) : -38; } \
static char *P##_get_parameters(const void *s, const char *k) { void *l = LEGF(s); return ((char *(*)(void *, const char *))LF(l, S(11)))(l, k); } \
static int P##_add_effect(const void *s, void *e) { void *l = LEGF(s); return ((int (*)(void *, void *))LF(l, S(12)))(l, e); } \
static int P##_remove_effect(const void *s, void *e) { void *l = LEGF(s); return ((int (*)(void *, void *))LF(l, S(13)))(l, e); }

COMMON_FWD(out, out_leg)
COMMON_FWD(in, in_leg)

static int out_set_parameters(void *s, const char *kv)
{
    void *l = out_leg(s);
    return ((int (*)(void *, const char *))LF(l, S(10)))(l, kv);
}

/* input routing values may arrive in the Android 4.2+ encoding: translate */
static int in_set_parameters(void *s, const char *kv)
{
    if (0 && kv && strstr(kv, "input_source=")) { /* disabled in round 32 */
        /* GOLDEN_FORCE_REROUTE: make the driver rebuild its mic list with the new source */
        void *l0 = in_leg(s);
        ((int (*)(void *, const char *))LF(l0, S(10)))(l0, "routing=0");
    }
    char golden_kv[512]; /* GOLDEN_CAMCORDER_SRC: camcorder (5) -> mic (1) */
    if (kv && strlen(kv) < sizeof(golden_kv)) {
        char *q;
        strcpy(golden_kv, kv);
        q = strstr(golden_kv, "input_source=5");
        if (q && (q[14] < '0' || q[14] > '9')) q[13] = '1';
        kv = golden_kv;
    }

    void *l = in_leg(s);
    int (*f)(void *, const char *) = (int (*)(void *, const char *))LF(l, S(10));
    const char *r = kv ? strstr(kv, "routing=") : 0;
    if (r) {
        char *end;
        uint32_t d = (uint32_t)strtoul(r + 8, &end, 10);
        if (d & 0x80000000u) {
            size_t n = strlen(kv) + 16;
            char *buf = calloc(1, n), *p = buf;
            size_t pre = (size_t)(r - kv);
            int ret;
            if (!buf) return f(l, kv);
            for (size_t i = 0; i < pre; i++) *p++ = kv[i];
            snprintf(p, n - pre, "routing=%u%s", in_dev_to_legacy(d), end);
            ret = f(l, buf);
            free(buf);
            return ret;
        }
    }
    return f(l, kv);
}

#define FILL_COMMON(w, P) do { \
    (w)->common.get_sample_rate = (fp)P##_get_sample_rate; (w)->common.set_sample_rate = (fp)P##_set_sample_rate; \
    (w)->common.get_buffer_size = (fp)P##_get_buffer_size; (w)->common.get_channels = (fp)P##_get_channels; \
    (w)->common.get_format = (fp)P##_get_format; (w)->common.set_format = (fp)P##_set_format; \
    (w)->common.standby = (fp)P##_standby; (w)->common.dump = (fp)P##_dump; \
    (w)->common.get_device = (fp)P##_get_device; (w)->common.set_device = (fp)P##_set_device; \
    (w)->common.set_parameters = (fp)P##_set_parameters; (w)->common.get_parameters = (fp)P##_get_parameters; \
    (w)->common.add_audio_effect = (fp)P##_add_effect; (w)->common.remove_audio_effect = (fp)P##_remove_effect; \
} while (0)

/* ---------- out ---------- */
static uint32_t out_get_latency(const void *s) { void *l = out_leg(s); return ((uint32_t (*)(void *))LF(l, LO_GET_LATENCY))(l); }
static int out_set_volume(void *s, float a, float b) { void *l = out_leg(s); return ((int (*)(void *, float, float))LF(l, LO_SET_VOLUME))(l, a, b); }
static w_ssize_t out_write(void *s, const void *buf, size_t n) { void *l = out_leg(s); return ((w_ssize_t (*)(void *, const void *, size_t))LF(l, LO_WRITE))(l, buf, n); }
static int out_get_render_position(const void *s, uint32_t *f) { void *l = out_leg(s); return ((int (*)(void *, uint32_t *))LF(l, LO_GET_RENDER))(l, f); }

/* ---------- in ---------- */
static int in_set_gain(void *s, float g) { void *l = in_leg(s); return ((int (*)(void *, float))LF(l, LI_SET_GAIN))(l, g); }
static w_ssize_t in_read(void *s, void *buf, size_t n) { void *l = in_leg(s); return ((w_ssize_t (*)(void *, void *, size_t))LF(l, LI_READ))(l, buf, n); }
static uint32_t in_get_frames_lost(void *s) { void *l = in_leg(s); return ((uint32_t (*)(void *))LF(l, LI_FRAMES_LOST))(l); }

/* ---------- device ---------- */
#define DLEG(d) (((struct w_dev *)(d))->legacy)
#define DFWD0(name, off, rt) static rt name(void *d) { void *l = DLEG(d); return ((rt (*)(void *))LF(l, off))(l); }
DFWD0(adev_get_supported_devices, L_GET_SUPPORTED, uint32_t)
DFWD0(adev_init_check, L_INIT_CHECK, int)
static int adev_set_voice_volume(void *d, float v) { void *l = DLEG(d); return ((int (*)(void *, float))LF(l, L_SET_VOICE_VOL))(l, v); }
static int adev_set_master_volume(void *d, float v) { void *l = DLEG(d); return ((int (*)(void *, float))LF(l, L_SET_MASTER_VOL))(l, v); }
static int adev_get_master_volume(void *d, float *v) { (void)d; (void)v; return -38; /* blob stub returns 0 without a value */ }
/* GOLDEN_R_MICMUTE: remember mode + mic mute; the driver only needs mute in a call */
static int g_golden_mode = 0;
static int g_golden_mic_mute = 0;
static int adev_set_mode(void *d, int m)
{
    void *l = DLEG(d); int r;
    g_golden_mode = m;
    r = ((int (*)(void *, int))LF(l, L_SET_MODE))(l, m);
    if (m == 2 /* AUDIO_MODE_IN_CALL */ && g_golden_mic_mute)
        ((int (*)(void *, int))LF(l, L_SET_MIC_MUTE))(l, 1);
    return r;
}
static int adev_set_mic_mute(void *d, int st)
{
    void *l = DLEG(d);
    g_golden_mic_mute = st ? 1 : 0;
    if (g_golden_mode != 2 /* AUDIO_MODE_IN_CALL */)
        return 0;   /* outside calls the driver would wait 20 s for the modem */
    return ((int (*)(void *, int))LF(l, L_SET_MIC_MUTE))(l, st);
}
static int adev_get_mic_mute(const void *d, int *st)
{
    (void)d;
    *(unsigned char *)st = (unsigned char)g_golden_mic_mute;   /* bool* in the real prototype */
    return 0;
}
static int adev_set_parameters(void *d, const char *kv) { void *l = DLEG(d); return ((int (*)(void *, const char *))LF(l, L_SET_PARAMS))(l, kv); }
static char *adev_get_parameters(const void *d, const char *k) { void *l = DLEG(d); return ((char *(*)(void *, const char *))LF(l, L_GET_PARAMS))(l, k); }
static size_t adev_get_input_buffer_size(const void *d, const void *cfg) { void *l = DLEG(d); return ((size_t (*)(void *, const void *))LF(l, L_GET_IN_BUFSZ))(l, cfg); }
static int adev_dump(const void *d, int fd) { void *l = DLEG(d); return ((int (*)(void *, int))LF(l, L_DUMP))(l, fd); }

static int adev_open_output_stream(void *d, int handle, uint32_t devices, uint32_t flags,
                                   void *config, struct w_out **out, const char *address)
{
    void *l = DLEG(d), *lo = 0;
    struct w_out *w;
    int r;
    (void)address;
    *out = 0;
    r = ((int (*)(void *, int, uint32_t, uint32_t, void *, void **))LF(l, L_OPEN_OUT))(l, handle, devices, flags, config, &lo);
    LOGI("open_output_stream handle=%d devices=0x%x flags=0x%x -> %d", handle, devices, flags, r);
    if (r || !lo) return r ? r : -22;
    w = calloc(1, sizeof(*w));
    if (!w) { ((void (*)(void *, void *))LF(l, L_CLOSE_OUT))(l, lo); return -12; }
    w->legacy = lo;
    FILL_COMMON(w, out);
    w->get_latency = (fp)out_get_latency; w->set_volume = (fp)out_set_volume;
    w->write = (fp)out_write; w->get_render_position = (fp)out_get_render_position;
    *out = w;
    return 0;
}
static void adev_close_output_stream(void *d, struct w_out *w)
{
    void *l = DLEG(d);
    if (!w) return;
    ((void (*)(void *, void *))LF(l, L_CLOSE_OUT))(l, w->legacy);
    free(w);
}
static int adev_open_input_stream(void *d, int handle, uint32_t devices, void *config,
                                  struct w_in **in, uint32_t flags, const char *address, int source)
{
    void *l = DLEG(d), *li = 0;
    struct w_in *w;
    uint32_t ld = in_dev_to_legacy(devices);
    int r;
    (void)flags; (void)address; (void)source;
    *in = 0;
    r = ((int (*)(void *, int, uint32_t, void *, void **))LF(l, L_OPEN_IN))(l, handle, ld, config, &li);
    LOGI("open_input_stream handle=%d devices=0x%x (legacy 0x%x) -> %d", handle, devices, ld, r);
    if (r || !li) return r ? r : -22;
    w = calloc(1, sizeof(*w));
    if (!w) { ((void (*)(void *, void *))LF(l, L_CLOSE_IN))(l, li); return -12; }
    w->legacy = li;
    FILL_COMMON(w, in);
    w->set_gain = (fp)in_set_gain; w->read = (fp)in_read;
    w->get_input_frames_lost = (fp)in_get_frames_lost;
    *in = w;
    return 0;
}
static void adev_close_input_stream(void *d, struct w_in *w)
{
    void *l = DLEG(d);
    if (!w) return;
    ((void (*)(void *, void *))LF(l, L_CLOSE_IN))(l, w->legacy);
    free(w);
}
static int adev_close(struct hw_device_t *dev)
{
    struct w_dev *w = (struct w_dev *)dev;
    struct hw_device_t *l = w->legacy;
    int r = l->close(l);
    free(w);
    return r;
}

static int wrapper_open(const struct hw_module_t *module, const char *name, struct hw_device_t **device)
{
    static void *h;
    struct hw_module_t *lm;
    struct hw_device_t *ld = 0;
    struct w_dev *w;
    int r;

    if (!h) h = dlopen(LEGACY_PATH, RTLD_NOW);
    if (!h) { LOGE("dlopen %s failed: %s", LEGACY_PATH, dlerror()); return -22; }
    lm = dlsym(h, "HMI");
    if (!lm || !lm->methods || !lm->methods->open) { LOGE("legacy HMI missing"); return -22; }
    r = lm->methods->open(lm, name, &ld);
    if (r || !ld) { LOGE("legacy open failed %d", r); return r ? r : -22; }
    LOGI("legacy device opened, version 0x%x", ld->version);

    w = calloc(1, sizeof(*w));
    if (!w) { ld->close(ld); return -12; }
    w->legacy = ld;
    w->common.tag = 0x48574454;          /* HARDWARE_DEVICE_TAG */
    w->common.version = 0x0200;          /* AUDIO_DEVICE_API_VERSION_2_0 */
    w->common.module = (struct hw_module_t *)module;
    w->common.close = adev_close;
    w->get_supported_devices = (fp)adev_get_supported_devices;
    w->init_check = (fp)adev_init_check;
    w->set_voice_volume = (fp)adev_set_voice_volume;
    w->set_master_volume = (fp)adev_set_master_volume;
    w->get_master_volume = (fp)adev_get_master_volume;
    w->set_mode = (fp)adev_set_mode;
    w->set_mic_mute = (fp)adev_set_mic_mute;
    w->get_mic_mute = (fp)adev_get_mic_mute;
    w->set_parameters = (fp)adev_set_parameters;
    w->get_parameters = (fp)adev_get_parameters;
    w->get_input_buffer_size = (fp)adev_get_input_buffer_size;
    w->open_output_stream = (fp)adev_open_output_stream;
    w->close_output_stream = (fp)adev_close_output_stream;
    w->open_input_stream = (fp)adev_open_input_stream;
    w->close_input_stream = (fp)adev_close_input_stream;
    w->dump = (fp)adev_dump;
    *device = &w->common;
    return 0;
}

static struct hw_module_methods_t wrapper_methods = { .open = wrapper_open };

__attribute__((visibility("default")))
struct hw_module_t HMI = {
    .tag = 0x48574d54,                    /* HARDWARE_MODULE_TAG */
    .module_api_version = 0x0001,         /* AUDIO_MODULE_API_VERSION_0_1 */
    .hal_api_version = 0,
    .id = "audio",
    .name = "GT-I8190 JB audio HAL wrapper",
    .author = "golden port",
    .methods = &wrapper_methods,
};
