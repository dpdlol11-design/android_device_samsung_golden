/*
 * hwcomposer.golden - minimal HWC 1.1 for the Samsung Galaxy S3 mini (U8500).
 *
 * Android 9 only accepts hwcomposer 1.1 or newer (through hwc2on1adapter); the
 * ST-Ericsson HWC is 1.0 and depends on SurfaceFlinger rendering straight into
 * the framebuffer. This module lets the GPU compose everything into
 * SurfaceFlinger's framebuffer target and posts it with the gralloc fb device,
 * with a software vsync at the panel refresh rate.
 */
#define LOG_TAG "hwc_golden"

#include <cutils/properties.h> /* GOLDEN_R_HWVSYNC */
#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/fb.h>
#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <linux/fb.h>

#include <log/log.h>
#include <hardware/hardware.h>
#include <hardware/gralloc.h>
#include <hardware/fb.h>
#include <hardware/hwcomposer.h>

struct golden_hwc {
    hwc_composer_device_1_t dev;      /* must be first */
    const hwc_procs_t *procs;
    framebuffer_device_t *fb;
    pthread_t vsync_thread;
    pthread_mutex_t lock;
    pthread_cond_t cond;
    int vsync_enabled;
    int running;
    int64_t period_ns;
};

static int64_t now_ns(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (int64_t)ts.tv_sec * 1000000000LL + ts.tv_nsec;
}

static void *vsync_loop(void *arg)
{
    struct golden_hwc *ctx = arg;
    int64_t next = now_ns();

    pthread_mutex_lock(&ctx->lock);
    while (ctx->running) {
        while (ctx->running && !ctx->vsync_enabled)
            pthread_cond_wait(&ctx->cond, &ctx->lock);
        if (!ctx->running)
            break;
        pthread_mutex_unlock(&ctx->lock);

        int64_t now = now_ns();
        int golden_hw = 0;                       /* GOLDEN_R_HWVSYNC */
        {
            static int g_fd = -1, g_cnt = 0, g_on = 0, g_bad = 0, g_hwn = 0;
            static int64_t g_rest_until = 0, g_last = 0, g_sum = 0;
            if (g_cnt++ % 60 == 0)
                g_on = property_get_bool("persist.golden.hwvsync", false);
            if (g_on && now >= g_rest_until) {
                if (g_fd < 0) g_fd = open("/dev/graphics/fb0", O_RDWR | O_CLOEXEC);
                int zero = 0;
                if (g_fd >= 0 && ioctl(g_fd, FBIO_WAITFORVSYNC, &zero) == 0) {
                    int64_t t = now_ns();
                    if (t - now > 1000000 && t - now < 2 * ctx->period_ns) {
                        golden_hw = 1;
                        next = t;
                        if (g_last && t - g_last < 3 * ctx->period_ns) { g_sum += t - g_last; g_hwn++; }
                        g_last = t;
                    }
                }
                if (!golden_hw) {
                    g_last = 0;
                    if (++g_bad >= 3) { g_bad = 0; g_rest_until = now_ns() + 2000000000LL; }
                } else {
                    g_bad = 0;
                }
                if (g_hwn >= 300) {
                    ALOGI("hw vsync: panel period %lld ns (%.2f Hz)", (long long)(g_sum / g_hwn),
                          1e9 / (double)(g_sum / g_hwn));
                    g_hwn = 0; g_sum = 0;
                }
            }
        }
        if (!golden_hw) {
            now = now_ns();
            next += ctx->period_ns;
            if (next < now)   /* fell behind (e.g. after being disabled): re-align */
                next = now + ctx->period_ns - (now - next) % ctx->period_ns;
            struct timespec ts = { (time_t)(next / 1000000000LL), (long)(next % 1000000000LL) };
            while (clock_nanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME, &ts, NULL) == EINTR)
                ;
        }

        pthread_mutex_lock(&ctx->lock);
        if (ctx->vsync_enabled && ctx->procs && ctx->procs->vsync) {
            const hwc_procs_t *procs = ctx->procs;
            pthread_mutex_unlock(&ctx->lock);
            procs->vsync(procs, HWC_DISPLAY_PRIMARY, next);
            pthread_mutex_lock(&ctx->lock);
        }
    }
    pthread_mutex_unlock(&ctx->lock);
    return NULL;
}

static int hwc_prepare(hwc_composer_device_1_t *dev, size_t numDisplays,
                       hwc_display_contents_1_t **displays)
{
    (void)dev;
    for (size_t d = 0; d < numDisplays; d++) {
        hwc_display_contents_1_t *list = displays[d];
        if (!list)
            continue;
        for (size_t i = 0; i < list->numHwLayers; i++) {
            hwc_layer_1_t *l = &list->hwLayers[i];
            if (l->compositionType != HWC_FRAMEBUFFER_TARGET)
                l->compositionType = HWC_FRAMEBUFFER;   /* GPU composes everything */
        }
    }
    return 0;
}

static void close_fences(hwc_display_contents_1_t *list)
{
    for (size_t i = 0; i < list->numHwLayers; i++) {
        hwc_layer_1_t *l = &list->hwLayers[i];
        if (l->acquireFenceFd >= 0) {
            close(l->acquireFenceFd);
            l->acquireFenceFd = -1;
        }
        l->releaseFenceFd = -1;
    }
    if (list->outbufAcquireFenceFd >= 0) {
        close(list->outbufAcquireFenceFd);
        list->outbufAcquireFenceFd = -1;
    }
    list->retireFenceFd = -1;
}

static int hwc_set(hwc_composer_device_1_t *dev, size_t numDisplays,
                   hwc_display_contents_1_t **displays)
{
    struct golden_hwc *ctx = (struct golden_hwc *)dev;
    int ret = 0;

    for (size_t d = 0; d < numDisplays; d++) {
        hwc_display_contents_1_t *list = displays[d];
        if (!list)
            continue;
        if (d == HWC_DISPLAY_PRIMARY && ctx->fb) {
            buffer_handle_t target = NULL;
            for (size_t i = 0; i < list->numHwLayers; i++) {
                hwc_layer_1_t *l = &list->hwLayers[i];
                if (l->compositionType == HWC_FRAMEBUFFER_TARGET) {
                    target = l->handle;
                    break;
                }
            }
            if (target) {
                ret = ctx->fb->post(ctx->fb, target);
                if (ret)
                    ALOGE("fb post failed: %d", ret);
            }
        }
        close_fences(list);
    }
    return ret;
}

static int hwc_eventControl(hwc_composer_device_1_t *dev, int dpy, int event, int enabled)
{
    struct golden_hwc *ctx = (struct golden_hwc *)dev;
    if (dpy != HWC_DISPLAY_PRIMARY || event != HWC_EVENT_VSYNC)
        return -EINVAL;
    pthread_mutex_lock(&ctx->lock);
    ctx->vsync_enabled = enabled ? 1 : 0;
    pthread_cond_signal(&ctx->cond);
    pthread_mutex_unlock(&ctx->lock);
    return 0;
}

static int hwc_blank(hwc_composer_device_1_t *dev, int dpy, int blank)
{
    /* GOLDEN_R_BLANK: Android 11 expects the composer to switch the panel off/on */
    (void)dev;
    if (dpy != HWC_DISPLAY_PRIMARY)
        return 0;
    int fd = open("/dev/graphics/fb0", O_RDWR | O_CLOEXEC);
    if (fd < 0) {
        ALOGW("blank(%d): cannot open fb0: %s", blank, strerror(errno));
        return 0;
    }
    if (ioctl(fd, FBIOBLANK, blank ? FB_BLANK_POWERDOWN : FB_BLANK_UNBLANK) < 0)
        ALOGW("blank(%d): FBIOBLANK failed: %s", blank, strerror(errno));
    else
        ALOGI("panel %s", blank ? "off" : "on");
    close(fd);
    return 0;
}

static int hwc_query(hwc_composer_device_1_t *dev, int what, int *value)
{
    struct golden_hwc *ctx = (struct golden_hwc *)dev;
    switch (what) {
    case HWC_BACKGROUND_LAYER_SUPPORTED:
        *value = 0;
        return 0;
    case HWC_VSYNC_PERIOD:
        *value = (int)ctx->period_ns;
        return 0;
    case HWC_DISPLAY_TYPES_SUPPORTED:
        *value = HWC_DISPLAY_PRIMARY_BIT;
        return 0;
    default:
        return -EINVAL;
    }
}

static void hwc_registerProcs(hwc_composer_device_1_t *dev, hwc_procs_t const *procs)
{
    struct golden_hwc *ctx = (struct golden_hwc *)dev;
    pthread_mutex_lock(&ctx->lock);
    ctx->procs = procs;
    pthread_mutex_unlock(&ctx->lock);
}

static void hwc_dump(hwc_composer_device_1_t *dev, char *buff, int buff_len)
{
    struct golden_hwc *ctx = (struct golden_hwc *)dev;
    if (buff_len > 0)
        snprintf(buff, buff_len, "hwc_golden: GPU composition, fb %ux%u, vsync %lld ns\n",
                 ctx->fb ? ctx->fb->width : 0, ctx->fb ? ctx->fb->height : 0,
                 (long long)ctx->period_ns);
}

static int hwc_getDisplayConfigs(hwc_composer_device_1_t *dev, int disp,
                                 uint32_t *configs, size_t *numConfigs)
{
    (void)dev;
    if (disp != HWC_DISPLAY_PRIMARY)
        return -EINVAL;
    if (*numConfigs > 0)
        configs[0] = 0;
    *numConfigs = 1;
    return 0;
}

static int hwc_getDisplayAttributes(hwc_composer_device_1_t *dev, int disp,
                                    uint32_t config, const uint32_t *attributes,
                                    int32_t *values)
{
    struct golden_hwc *ctx = (struct golden_hwc *)dev;
    if (disp != HWC_DISPLAY_PRIMARY || config != 0 || !ctx->fb)
        return -EINVAL;
    for (int i = 0; attributes[i] != HWC_DISPLAY_NO_ATTRIBUTE; i++) {
        switch (attributes[i]) {
        case HWC_DISPLAY_VSYNC_PERIOD: values[i] = (int32_t)ctx->period_ns; break;
        case HWC_DISPLAY_WIDTH:        values[i] = (int32_t)ctx->fb->width; break;
        case HWC_DISPLAY_HEIGHT:       values[i] = (int32_t)ctx->fb->height; break;
        case HWC_DISPLAY_DPI_X:        values[i] = (int32_t)(ctx->fb->xdpi * 1000.0f); break;
        case HWC_DISPLAY_DPI_Y:        values[i] = (int32_t)(ctx->fb->ydpi * 1000.0f); break;
        default:                       values[i] = 0; break;
        }
    }
    return 0;
}

static int hwc_device_close(struct hw_device_t *dev)
{
    struct golden_hwc *ctx = (struct golden_hwc *)dev;
    pthread_mutex_lock(&ctx->lock);
    ctx->running = 0;
    pthread_cond_signal(&ctx->cond);
    pthread_mutex_unlock(&ctx->lock);
    pthread_join(ctx->vsync_thread, NULL);
    if (ctx->fb)
        framebuffer_close(ctx->fb);
    free(ctx);
    return 0;
}

static int hwc_device_open(const struct hw_module_t *module, const char *name,
                           struct hw_device_t **device)
{
    if (strcmp(name, HWC_HARDWARE_COMPOSER))
        return -EINVAL;

    struct golden_hwc *ctx = calloc(1, sizeof(*ctx));
    if (!ctx)
        return -ENOMEM;

    const hw_module_t *gralloc = NULL;
    int err = hw_get_module(GRALLOC_HARDWARE_MODULE_ID, &gralloc);
    if (!err)
        err = framebuffer_open(gralloc, &ctx->fb);
    if (err) {
        ALOGE("cannot open framebuffer device: %d", err);
        free(ctx);
        return err;
    }

    float fps = ctx->fb->fps > 1.0f ? ctx->fb->fps : 60.0f;
    ctx->period_ns = (int64_t)(1000000000.0f / fps);
    { /* GOLDEN_R_REFRESH: Developer options "Display refresh rate" (persist.golden.refresh_hz) */
        int hz = property_get_int32("persist.golden.refresh_hz", 60);
        if (hz == 65) {
            int pf = open("/sys/module/mcde/parameters/golden_refresh_hz", O_WRONLY | O_CLOEXEC);
            if (pf >= 0) { write(pf, "65", 2); close(pf); }
            int fd = open("/dev/graphics/fb0", O_RDWR | O_CLOEXEC);
            if (fd >= 0) {
                struct fb_var_screeninfo v;
                if (ioctl(fd, FBIOGET_VSCREENINFO, &v) == 0) {
                    ALOGI("refresh 65 Hz: pixclock %u ps -> %u ps", v.pixclock,
                          (unsigned)((unsigned long long)v.pixclock * 60 / 65));
                    v.pixclock = (unsigned)((unsigned long long)v.pixclock * 60 / 65); /* GOLDEN_R_REFRESH2 */
                    v.activate = FB_ACTIVATE_NOW | FB_ACTIVATE_FORCE;
                    if (ioctl(fd, FBIOPUT_VSCREENINFO, &v) != 0)
                        ALOGE("refresh 65 Hz: FBIOPUT_VSCREENINFO failed: %s", strerror(errno));
                }
                close(fd);
            }
            ctx->period_ns = 15455000; /* measured panel rate at "65 Hz": 64.7 Hz */
            ALOGI("display refresh rate: 65 Hz (panel ~64.7 Hz)");
        }
    }
    { /* GOLDEN_R_VSYNCHZ: match the panel's real refresh rate (persist.golden.vsync_hz) */
        char golden_hz[PROPERTY_VALUE_MAX];
        if (property_get("persist.golden.vsync_hz", golden_hz, "") > 0) {
            double hz = atof(golden_hz);
            if (hz >= 40.0 && hz <= 75.0) {
                ctx->period_ns = (int64_t)(1000000000.0 / hz);
                ALOGI("vsync rate from persist.golden.vsync_hz: %.2f Hz (%lld ns)", hz, (long long)ctx->period_ns);
            }
        }
    }

    pthread_mutex_init(&ctx->lock, NULL);
    pthread_cond_init(&ctx->cond, NULL);
    ctx->running = 1;

    ctx->dev.common.tag = HARDWARE_DEVICE_TAG;
    ctx->dev.common.version = HWC_DEVICE_API_VERSION_1_1;
    ctx->dev.common.module = (struct hw_module_t *)module;
    ctx->dev.common.close = hwc_device_close;
    ctx->dev.prepare = hwc_prepare;
    ctx->dev.set = hwc_set;
    ctx->dev.eventControl = hwc_eventControl;
    ctx->dev.blank = hwc_blank;
    ctx->dev.query = hwc_query;
    ctx->dev.registerProcs = hwc_registerProcs;
    ctx->dev.dump = hwc_dump;
    ctx->dev.getDisplayConfigs = hwc_getDisplayConfigs;
    ctx->dev.getDisplayAttributes = hwc_getDisplayAttributes;

    if (pthread_create(&ctx->vsync_thread, NULL, vsync_loop, ctx)) {
        ALOGE("cannot start vsync thread");
        framebuffer_close(ctx->fb);
        free(ctx);
        return -EAGAIN;
    }

    ALOGI("hwc_golden: %ux%u @ %.1f fps, GPU composition", ctx->fb->width, ctx->fb->height, fps);
    *device = &ctx->dev.common;
    return 0;
}

static struct hw_module_methods_t hwc_module_methods = {
    .open = hwc_device_open,
};

hwc_module_t HAL_MODULE_INFO_SYM = {
    .common = {
        .tag = HARDWARE_MODULE_TAG,
        .module_api_version = HWC_MODULE_API_VERSION_0_1,
        .hal_api_version = HARDWARE_HAL_API_VERSION,
        .id = HWC_HARDWARE_MODULE_ID,
        .name = "Golden minimal HWC 1.1",
        .author = "golden port",
        .methods = &hwc_module_methods,
    },
};
