#include <stdlib.h>
#include <lv2/core/lv2.h>

#define VOLUME_URI "http://lv2basic.org/plugins/volume"

typedef enum {
    INPUT_PORT = 0,
    OUTPUT_PORT = 1,
    VOLUME_PORT = 2
} PortIndex;

typedef struct {
    const float *input;
    float *output;
    const float *volume;
} Volume;

static LV2_Handle instantiate(const LV2_Descriptor *descriptor,
                              double sample_rate,
                              const char *bundle_path,
                              const LV2_Feature *const *features)
{
    (void)descriptor;
    (void)sample_rate;
    (void)bundle_path;
    (void)features;

    Volume *plugin = (Volume *)malloc(sizeof(Volume));
    if (!plugin) {
        return NULL;
    }
    plugin->input = NULL;
    plugin->output = NULL;
    plugin->volume = NULL;
    return (LV2_Handle)plugin;
}

static void connect_port(LV2_Handle instance, uint32_t port, void *data_location)
{
    Volume *plugin = (Volume *)instance;
    switch ((PortIndex)port) {
    case INPUT_PORT:
        plugin->input = (const float *)data_location;
        break;
    case OUTPUT_PORT:
        plugin->output = (float *)data_location;
        break;
    case VOLUME_PORT:
        plugin->volume = (const float *)data_location;
        break;
    }
}

static void activate(LV2_Handle instance)
{
    (void)instance;
}

static void run(LV2_Handle instance, uint32_t n_samples)
{
    Volume *plugin = (Volume *)instance;
    const float volume = plugin->volume ? *plugin->volume : 1.0f;
    const float *input = plugin->input;
    float *output = plugin->output;

    for (uint32_t i = 0; i < n_samples; ++i) {
        output[i] = input[i] * volume;
    }
}

static void deactivate(LV2_Handle instance)
{
    (void)instance;
}

static void cleanup(LV2_Handle instance)
{
    free(instance);
}

static const void *extension_data(const char *uri)
{
    (void)uri;
    return NULL;
}

static const LV2_Descriptor descriptor = {
    VOLUME_URI,
    instantiate,
    connect_port,
    activate,
    run,
    deactivate,
    cleanup,
    extension_data
};

LV2_SYMBOL_EXPORT const LV2_Descriptor *lv2_descriptor(uint32_t index)
{
    return index == 0 ? &descriptor : NULL;
}
