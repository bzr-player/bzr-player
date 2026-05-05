#include <cstring>
#include <fstream>
#include "fluid_seq.h"
#include "fmod_errors.h"
#include "info.h"
#include "logger.h"
#include "plugins.h"

static FMOD_RESULT F_CALL open(FMOD_CODEC_STATE *codec, FMOD_MODE usermode, FMOD_CREATESOUNDEXINFO *userexinfo);

static FMOD_RESULT F_CALL close(FMOD_CODEC_STATE *codec);

static FMOD_RESULT F_CALL read(FMOD_CODEC_STATE *codec, void *buffer, unsigned int size, unsigned int *read);

static FMOD_RESULT F_CALL getLength(FMOD_CODEC_STATE *codec, unsigned int *length, FMOD_TIMEUNIT lengthtype);

static FMOD_RESULT F_CALL setPosition(FMOD_CODEC_STATE *codec, int subsound, unsigned int position,
                                      FMOD_TIMEUNIT postype);

static constexpr unsigned int rate = 44100;
static constexpr unsigned int channels = 2;

// TODO
static constexpr unsigned int pcmFloatSize = sizeof(uint32_t);
static constexpr unsigned int pcmBlockSize = channels * pcmFloatSize;
static constexpr unsigned int samplesToWrite = 256;

FMOD_CODEC_DESCRIPTION codec =
{
    FMOD_CODEC_PLUGIN_VERSION,
    PLUGIN_fluidsynth_NAME, // name.
    0x00012300, // version 0xAAAABBBB   A = major, B = minor.
    1, // whether or not force everything using this codec to be a stream
    // the time formats we would like to accept into setposition/getposition
    FMOD_TIMEUNIT_MS | FMOD_TIMEUNIT_MUTE_VOICE,
    &open, // open callback
    &close, // close callback.
    &read, // read callback
    // getlength callback (If not specified FMOD returns the length in FMOD_TIMEUNIT_PCM, FMOD_TIMEUNIT_MS or FMOD_TIMEUNIT_PCMBYTES units based on the lengthpcm member of the FMOD_CODEC structure)
    &getLength,
    &setPosition, // setposition callback
    // getposition callback (only used for timeunit types that are not FMOD_TIMEUNIT_PCM, FMOD_TIMEUNIT_MS and FMOD_TIMEUNIT_PCMBYTES)
    nullptr,
    nullptr, // sound create callback (don't need it)
    nullptr // getwaveformat
};

class pluginFluidsynth {
    FMOD_CODEC_STATE *_codec;

public:
    pluginFluidsynth(FMOD_CODEC_STATE *codec) {
        _codec = codec;
        memset(&waveformat, 0, sizeof(waveformat));
    }

    ~pluginFluidsynth() {
        delete sequencer;
    }

    Info *info;
    FMOD_CODEC_WAVEFORMAT waveformat;
    FluidMidiSeq *sequencer = nullptr;
};

#ifdef __cplusplus
extern "C" {
#endif

F_EXPORT FMOD_CODEC_DESCRIPTION * F_CALL FMODGetCodecDescription() {
    return &codec;
}

#ifdef __cplusplus
}
#endif

static FMOD_RESULT F_CALL open(FMOD_CODEC_STATE *codec, FMOD_MODE usermode, FMOD_CREATESOUNDEXINFO *userexinfo) {
    logDebug("Try", PLUGIN_fluidsynth_NAME);

    auto *plugin = new pluginFluidsynth(codec);

    plugin->sequencer = new FluidMidiSeq(rate, true);

    plugin->info = static_cast<Info *>(userexinfo->userdata);

    if (!plugin->sequencer->openMusicMem(plugin->info->fileBuffer, plugin->info->filesize)) {
        delete plugin;
        return FMOD_ERR_FORMAT;
    }

    //TODO load gm.sf2 from mem not path (thru new_fluid_defsfloader?  see https://www.fluidsynth.org/wiki/api/examples/fluidsynth_sfload_mem/)
    if (const string gmSf2Path = plugin->info->dataPath + GM_SF2_PATH;
        fluid_synth_sfload(plugin->sequencer->getSynth(), gmSf2Path.c_str(), 1) == FLUID_FAILED) {
        delete plugin;
        return FMOD_ERR_FORMAT;
    }

    string filename = plugin->info->userPath + PLUGIN_CONFIGS_DIR "/" CONFIG_FILENAME;
    ifstream ifs(filename.c_str());
    bool useDefaults = false;

    if (ifs.fail()) {
        // the file could not be opened
        useDefaults = true;
    }

    // defaults
    plugin->info->isContinuousPlaybackActive = false;

    if (!useDefaults) {
        string line;
        while (getline(ifs, line)) {
            auto i = line.find_first_of('=');
            if (i == string::npos) continue;

            string word = line.substr(0, i);
            string value = line.substr(i + 1);

            if (word == "continuousPlayback") {
                plugin->info->isContinuousPlaybackActive = plugin->info->isPlayModeRepeatSongEnabled && value == "true";
            }
        }

        ifs.close();
    }

    plugin->sequencer->setLoop(plugin->info->isContinuousPlaybackActive);

    // for gm.sf2 only (mimics fmod defaults)
    fluid_synth_reverb_on(plugin->sequencer->getSynth(), -1, false);
    fluid_synth_chorus_on(plugin->sequencer->getSynth(), -1, false);
    fluid_synth_set_gain(plugin->sequencer->getSynth(), 0.8f);

    // TODO
    // plugin->sequencer->setLoop(true);

    plugin->waveformat.format = FMOD_SOUND_FORMAT_PCMFLOAT;
    plugin->waveformat.channels = channels;
    plugin->waveformat.frequency = rate;
    plugin->waveformat.pcmblocksize = pcmBlockSize;
    plugin->waveformat.lengthpcm = -1;

    codec->waveformat = &plugin->waveformat;
    codec->numsubsounds = 0;
    // number of 'subsounds' in this sound.  For most codecs this is 0, only multi sound codecs such as FSB or CDDA have subsounds
    codec->plugindata = plugin; // user data value

    plugin->info->artist = "";
    plugin->info->title = "";
    plugin->info->fileFormat = "";

    //TODO display extended metadata

    plugin->info->plugin = PLUGIN_fluidsynth;
    plugin->info->pluginName = PLUGIN_fluidsynth_NAME;
    plugin->info->setSeekable(true);

    return FMOD_OK;
}

static FMOD_RESULT F_CALL close(FMOD_CODEC_STATE *codec) {
    delete static_cast<pluginFluidsynth *>(codec->plugindata);
    return FMOD_OK;
}

static FMOD_RESULT F_CALL read(FMOD_CODEC_STATE *codec, void *buffer, unsigned int size, unsigned int *read) {
    const auto *plugin = static_cast<pluginFluidsynth *>(codec->plugindata);

    const auto renderedBytes = plugin->sequencer->playBuffer(static_cast<uint8_t *>(buffer), size);

    if (renderedBytes == 0) {
        return FMOD_ERR_FILE_EOF;
    }

    // TODO
    *read = renderedBytes / 8;
    return FMOD_OK;
}

static FMOD_RESULT F_CALL getLength(FMOD_CODEC_STATE *codec, unsigned int *length, FMOD_TIMEUNIT lengthtype) {
    const auto *plugin = static_cast<pluginFluidsynth *>(codec->plugindata);

    if (lengthtype == FMOD_TIMEUNIT_MS_REAL) {
        *length = static_cast<unsigned int>(plugin->sequencer->timeLength() * 1000);
        return FMOD_OK;
    }
    if (lengthtype == FMOD_TIMEUNIT_MUTE_VOICE) {
        *length = -1; // ignored
        return FMOD_OK;
    }

    return FMOD_ERR_UNSUPPORTED;
}

static FMOD_RESULT F_CALL setPosition(FMOD_CODEC_STATE *codec, int subsound, unsigned int position,
                                      FMOD_TIMEUNIT postype) {
    const auto *plugin = static_cast<pluginFluidsynth *>(codec->plugindata);

    if (postype == FMOD_TIMEUNIT_MS) {
        plugin->sequencer->seek(static_cast<double>(position) / 1000);
        return FMOD_OK;
    }
    if (postype == FMOD_TIMEUNIT_MUTE_VOICE) {
        return FMOD_OK;
    }

    return FMOD_ERR_UNSUPPORTED;
}
