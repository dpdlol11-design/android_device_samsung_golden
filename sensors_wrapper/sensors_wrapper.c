/* GOLDEN sensors wrapper: present an old (v0.1) sensors HAL as v1.3 for Android 9. */
#define LOG_TAG "sensors_wrapper"
#include <dirent.h>
#include <dlfcn.h>
#include <errno.h>
#include <pthread.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <log/log.h>
#include <hardware/sensors.h>

static struct sensors_module_t *g_vmod;          /* Samsung module */
static struct sensors_poll_device_t *g_vdev;     /* Samsung device (v0 API) */
static struct sensor_t *g_list;
static int g_count = -1;
static pthread_mutex_t g_lock = PTHREAD_MUTEX_INITIALIZER;
static int g_flush[64], g_nflush;                /* pending flush-complete events */

static int load_vendor(void)
{
    if (g_vmod) return 0;
    DIR *d = opendir("/system/lib/hw");
    if (!d) return -ENODEV;
    struct dirent *e;
    char path[256];
    while ((e = readdir(d)) != NULL) {
        const char *n = e->d_name;
        size_t l = strlen(n);
        if (strncmp(n, "sensors.", 8) != 0 || l < 4 || strcmp(n + l - 3, ".so") != 0) continue;
        if (strstr(n, "goldenwrap")) continue;
        snprintf(path, sizeof(path), "/system/lib/hw/%s", n);
        void *h = dlopen(path, RTLD_NOW);
        if (!h) { ALOGE("dlopen %s: %s", path, dlerror()); continue; }
        struct sensors_module_t *m = (struct sensors_module_t *) dlsym(h, HAL_MODULE_INFO_SYM_AS_STR);
        if (!m) { ALOGE("%s has no HMI", path); dlclose(h); continue; }
        m->common.dso = h;
        g_vmod = m;
        ALOGI("using vendor sensors HAL %s (%s)", path, m->common.name ? m->common.name : "?");
        break;
    }
    closedir(d);
    return g_vmod ? 0 : -ENODEV;
}

static const char *type_string(int t)
{
    switch (t) {
    case SENSOR_TYPE_ACCELEROMETER: return SENSOR_STRING_TYPE_ACCELEROMETER;
    case SENSOR_TYPE_MAGNETIC_FIELD: return SENSOR_STRING_TYPE_MAGNETIC_FIELD;
    case SENSOR_TYPE_ORIENTATION: return SENSOR_STRING_TYPE_ORIENTATION;
    case SENSOR_TYPE_GYROSCOPE: return SENSOR_STRING_TYPE_GYROSCOPE;
    case SENSOR_TYPE_LIGHT: return SENSOR_STRING_TYPE_LIGHT;
    case SENSOR_TYPE_PRESSURE: return SENSOR_STRING_TYPE_PRESSURE;
    case SENSOR_TYPE_PROXIMITY: return SENSOR_STRING_TYPE_PROXIMITY;
    case SENSOR_TYPE_GRAVITY: return SENSOR_STRING_TYPE_GRAVITY;
    case SENSOR_TYPE_LINEAR_ACCELERATION: return SENSOR_STRING_TYPE_LINEAR_ACCELERATION;
    case SENSOR_TYPE_ROTATION_VECTOR: return SENSOR_STRING_TYPE_ROTATION_VECTOR;
    default: return "";
    }
}

static int w_get_sensors_list(struct sensors_module_t *module, struct sensor_t const **list)
{
    if (g_count >= 0) { *list = g_list; return g_count; }
    if (load_vendor() != 0) { *list = NULL; return 0; }
    struct sensor_t const *vl = NULL;
    int n = g_vmod->get_sensors_list(g_vmod, &vl);
    if (n < 0) n = 0;
    g_list = (struct sensor_t *) calloc(n ? n : 1, sizeof(struct sensor_t));
    for (int i = 0; i < n; i++) {
        struct sensor_t *s = &g_list[i];
        /* copy only the fields the old HAL really had; the rest were "reserved" */
        s->name = vl[i].name; s->vendor = vl[i].vendor; s->version = vl[i].version;
        s->handle = vl[i].handle; s->type = vl[i].type; s->maxRange = vl[i].maxRange;
        s->resolution = vl[i].resolution; s->power = vl[i].power; s->minDelay = vl[i].minDelay;
        s->stringType = type_string(s->type);
        s->requiredPermission = "";
        s->maxDelay = 0;
        switch (s->type) {
        case SENSOR_TYPE_PROXIMITY:
            s->flags = SENSOR_FLAG_ON_CHANGE_MODE | SENSOR_FLAG_WAKE_UP; s->minDelay = 0; break;
        case SENSOR_TYPE_LIGHT:
            s->flags = SENSOR_FLAG_ON_CHANGE_MODE; s->minDelay = 0; break;
        default:
            s->flags = SENSOR_FLAG_CONTINUOUS_MODE; break;
        }
        ALOGI("sensor %d: '%s' type %d handle %d", i, s->name, s->type, s->handle);
    }
    g_count = n;
    *list = g_list;
    return n;
}

static int w_activate(struct sensors_poll_device_t *dev, int handle, int enabled)
{
    if (!g_vdev) return -EINVAL;
    return g_vdev->activate(g_vdev, handle, enabled);
}

static int w_setDelay(struct sensors_poll_device_t *dev, int handle, int64_t ns)
{
    if (!g_vdev) return -EINVAL;
    return g_vdev->setDelay(g_vdev, handle, ns);
}

static int w_batch(struct sensors_poll_device_1 *dev, int handle, int flags,
                   int64_t period_ns, int64_t latency_ns)
{
    if (!g_vdev) return -EINVAL;
    return g_vdev->setDelay(g_vdev, handle, period_ns);
}

static int w_flush(struct sensors_poll_device_1 *dev, int handle)
{
    pthread_mutex_lock(&g_lock);
    if (g_nflush < 64) g_flush[g_nflush++] = handle;
    pthread_mutex_unlock(&g_lock);
    return 0;
}

static int w_poll(struct sensors_poll_device_t *dev, sensors_event_t *data, int count)
{
    int n = 0;
    pthread_mutex_lock(&g_lock);
    while (g_nflush > 0 && n < count) {
        sensors_event_t *e = &data[n++];
        memset(e, 0, sizeof(*e));
        e->version = META_DATA_VERSION;
        e->type = SENSOR_TYPE_META_DATA;
        e->meta_data.what = META_DATA_FLUSH_COMPLETE;
        e->meta_data.sensor = g_flush[0];
        memmove(g_flush, g_flush + 1, (size_t)(--g_nflush) * sizeof(int));
    }
    pthread_mutex_unlock(&g_lock);
    if (n > 0) return n;
    if (!g_vdev) { sleep(3600); return 0; }  /* no sensors: just block */
    int r = g_vdev->poll(g_vdev, data, count);
    for (int i = 0; i < r; i++) data[i].version = sizeof(sensors_event_t);
    return r;
}

static int w_close(struct hw_device_t *dev)
{
    free(dev);
    return 0;
}

static int w_open(const struct hw_module_t *module, const char *id, struct hw_device_t **device)
{
    /* never fail: without a working vendor HAL we report zero sensors instead of
       crashing the sensor service (which would hang the boot) */
    if (!g_vdev && load_vendor() == 0) {
        int r = g_vmod->common.methods->open(&g_vmod->common, SENSORS_HARDWARE_POLL,
                                             (struct hw_device_t **) &g_vdev);
        if (r != 0 || !g_vdev) { ALOGE("vendor open failed %d", r); g_vdev = NULL; g_count = 0; }
        else ALOGI("vendor device version 0x%x", g_vdev->common.version);
    }
    struct sensors_poll_device_1 *d = calloc(1, sizeof(*d));
    if (!d) return -ENOMEM;
    d->common.tag = HARDWARE_DEVICE_TAG;
    d->common.version = SENSORS_DEVICE_API_VERSION_1_3;
    d->common.module = (struct hw_module_t *) module;
    d->common.close = w_close;
    d->activate = w_activate;
    d->setDelay = w_setDelay;
    d->poll = w_poll;
    d->batch = w_batch;
    d->flush = w_flush;
    *device = &d->common;
    return 0;
}

static struct hw_module_methods_t w_methods = { .open = w_open };

struct sensors_module_t HAL_MODULE_INFO_SYM = {
    .common = {
        .tag = HARDWARE_MODULE_TAG,
        .module_api_version = SENSORS_MODULE_API_VERSION_0_1,
        .hal_api_version = HARDWARE_HAL_API_VERSION,
        .id = SENSORS_HARDWARE_MODULE_ID,
        .name = "GOLDEN sensors wrapper",
        .author = "golden",
        .methods = &w_methods,
    },
    .get_sensors_list = w_get_sensors_list,
};
