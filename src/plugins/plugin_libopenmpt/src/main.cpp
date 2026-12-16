#include <cstring>
#include <fstream>
#include <queue>
#include "libopenmpt_ext.hpp"
#include "fmod_errors.h"
#include "info.h"
#include "logger.h"
#include "plugins.h"

using namespace std;

static FMOD_RESULT F_CALL open(FMOD_CODEC_STATE *codec, FMOD_MODE usermode, FMOD_CREATESOUNDEXINFO *userexinfo);

static FMOD_RESULT F_CALL close(FMOD_CODEC_STATE *codec);

static FMOD_RESULT F_CALL read(FMOD_CODEC_STATE *codec, void *buffer, unsigned int size, unsigned int *read);

static FMOD_RESULT F_CALL getLength(FMOD_CODEC_STATE *codec, unsigned int *length, FMOD_TIMEUNIT lengthtype);

static FMOD_RESULT F_CALL setPosition(FMOD_CODEC_STATE *codec, int subsound, unsigned int position,
                                      FMOD_TIMEUNIT postype);

static FMOD_RESULT F_CALL getPosition(FMOD_CODEC_STATE *codec, unsigned int *position, FMOD_TIMEUNIT postype);

FMOD_CODEC_DESCRIPTION codecDescription =
{
    FMOD_CODEC_PLUGIN_VERSION,
    PLUGIN_libopenmpt_NAME, // name.
    0x00010000, // version 0xAAAABBBB   A = major, B = minor.
    1, // whether or not force everything using this codec to be a stream
    // the time formats we would like to accept into setposition/getposition
    FMOD_TIMEUNIT_MS | FMOD_TIMEUNIT_MUTE_VOICE | FMOD_TIMEUNIT_MODROW | FMOD_TIMEUNIT_MODPATTERN |
    FMOD_TIMEUNIT_MODPATTERN_INFO | FMOD_TIMEUNIT_CURRENT_PATTERN_ROWS | FMOD_TIMEUNIT_MODVUMETER |
    FMOD_TIMEUNIT_MODORDER | FMOD_TIMEUNIT_SPEED | FMOD_TIMEUNIT_BPM,
    &open, // open callback
    &close, // close callback.
    &read, // read callback
    // getlength callback (If not specified FMOD returns the length in FMOD_TIMEUNIT_PCM, FMOD_TIMEUNIT_MS or FMOD_TIMEUNIT_PCMBYTES units based on the lengthpcm member of the FMOD_CODEC structure)
    &getLength,
    &setPosition, // setposition callback
    // getposition callback (only used for timeunit types that are not FMOD_TIMEUNIT_PCM, FMOD_TIMEUNIT_MS and FMOD_TIMEUNIT_PCMBYTES)
    &getPosition,
    nullptr, // sound create callback (don't need it)
    nullptr // getwaveformat
};

class pluginLibopenmpt {
    FMOD_CODEC_STATE *_codec;

public:
    pluginLibopenmpt(FMOD_CODEC_STATE *codec) {
        _codec = codec;
        memset(&waveformat, 0, sizeof(waveformat));
    }

    ~pluginLibopenmpt() {
        info->modRows.clear();

        for (auto &pattern: info->patterns) {
            for (const auto &itr2: pattern) {
                delete itr2;
            }
            pattern.clear();
        }

        info->patterns.clear();
        delete mod;
        mod = nullptr;
    }

    queue<unsigned char *> vuMeterBuffer;
    queue<int> rowBuffer;
    queue<int> patternBuffer;
    queue<int> orderBuffer;
    double maxVuMeter;
    Info *info;
    openmpt::module_ext *mod;
    FMOD_CODEC_WAVEFORMAT waveformat;
};

#ifdef __cplusplus
extern "C" {
#endif

F_EXPORT FMOD_CODEC_DESCRIPTION * F_CALL FMODGetCodecDescription() {
    return &codecDescription;
}

#ifdef __cplusplus
}
#endif

static FMOD_RESULT F_CALL open(FMOD_CODEC_STATE *codec, FMOD_MODE usermode, FMOD_CREATESOUNDEXINFO *userexinfo) {
    logDebug("Try", PLUGIN_libopenmpt_NAME);

    auto *plugin = new pluginLibopenmpt(codec);
    plugin->info = static_cast<Info *>(userexinfo->userdata);
    const auto info = static_cast<Info *>(userexinfo->userdata);

    string filename = plugin->info->userPath + PLUGIN_CONFIGS_DIR "/" CONFIG_FILENAME;
    ifstream ifs(filename.c_str());
    bool useDefaults = false;

    if (ifs.fail()) {
        // the file could not be opened
        useDefaults = true;
    }

    // defaults
    int stereo_separation = 100;
    int interpolation_filter = 0;
    string emulate_amiga_filter = "1";
    string amiga_filter = "auto";
    string dither = "1";
    info->isContinuousPlaybackActive = false;

    if (!useDefaults) {
        string line;
        while (getline(ifs, line)) {
            auto i = line.find_first_of('=');
            if (i == string::npos) continue;

            string word = line.substr(0, i);
            string value = line.substr(i + 1);

            if (word == "stereoSeparation") {
                stereo_separation = stoi(value);
            } else if (word == "continuousPlayback") {
                info->isContinuousPlaybackActive = info->isPlayModeRepeatSongEnabled && value == "true";
            } else if (word == "interpolationFilter") {
                interpolation_filter = stoi(value);
            } else if (word == "emulateAmigaFilter") {
                if (value == "true") {
                    emulate_amiga_filter = "1";
                } else {
                    emulate_amiga_filter = "0";
                }
            } else if (word == "amigaFilter") {
                if (value == "a500") {
                    amiga_filter = "a500";
                } else if (value == "a1200") {
                    amiga_filter = "a1200";
                } else if (value == "unfiltered") {
                    amiga_filter = "unfiltered";
                } else if (value == "auto") {
                    amiga_filter = "auto";
                }
            } else if (word == "dither") {
                if (value == "0") {
                    dither = "0";
                } else if (value == "1") {
                    dither = "1";
                } else if (value == "2") {
                    dither = "2";
                } else if (value == "3") {
                    dither = "3";
                }
            }
        }

        ifs.close();
    }

    map<string, string> ctls
    {
        {"seek.sync_samples", "1"},
        {"play.at_end", info->isContinuousPlaybackActive ? "continue" : "stop"},
        {"render.resampler.emulate_amiga", emulate_amiga_filter},
        {"render.resampler.emulate_amiga_type", amiga_filter},
        {"dither", dither}
    };
    plugin->mod = nullptr;

    try {
        plugin->mod = new openmpt::module_ext(plugin->info->fileBuffer, plugin->info->filesize, clog, ctls);

        plugin->mod->set_repeat_count(0); // it is 0 by default, and ignored with "continue" play mode
        plugin->mod->set_render_param(openmpt::module::RENDER_STEREOSEPARATION_PERCENT, stereo_separation);
        plugin->mod->set_render_param(openmpt::module::RENDER_INTERPOLATIONFILTER_LENGTH, interpolation_filter);

        plugin->mod->select_subsong(plugin->info->currentSubsong);

        plugin->waveformat.format = FMOD_SOUND_FORMAT_PCM16;
        plugin->waveformat.channels = 2;
        plugin->waveformat.frequency = 44100;
        plugin->waveformat.pcmblocksize = plugin->waveformat.format * plugin->waveformat.channels;
        plugin->waveformat.lengthpcm = -1;

        codec->waveformat = &plugin->waveformat;
        codec->numsubsounds = 0;
        // number of 'subsounds' in this sound.  For most codecs this is 0, only multi sound codecs such as FSB or CDDA have subsounds
        codec->plugindata = plugin; // user data value

        info->numSamples = plugin->mod->get_num_samples();
        info->numInstruments = plugin->mod->get_num_instruments();
        info->title = plugin->mod->get_metadata("title");
        info->artist = plugin->mod->get_metadata("artist");
        info->comments = plugin->mod->get_metadata("message_raw");

        info->numSubsongs = plugin->mod->get_num_subsongs();
        info->numChannels = plugin->mod->get_num_channels();
        info->numPatterns = plugin->mod->get_num_patterns();
        info->numOrders = plugin->mod->get_num_orders();
        //        info->restart = fc->mi.mod->rst;

        if (info->numSamples > 0) {
            vector<string> samplenames = plugin->mod->get_sample_names();

            info->samples = new string[info->numSamples];
            info->samplesSize = new unsigned int[info->numSamples];
            info->samplesLoopStart = new unsigned int[info->numSamples];
            info->samplesLoopEnd = new unsigned int[info->numSamples];
            info->samplesVolume = new unsigned short[info->numSamples];
            info->samplesFineTune = new signed int[info->numSamples];
            info->samplesData = new unsigned char *[info->numSamples];
            //        info->samples16Bit = new bool[numSamples];
            //        info->samplesStereo = new bool[numSamples];
            for (int j = 0; j < info->numSamples; j++) {
                info->samples[j] = samplenames.at(j);
                info->samplesSize[j] = plugin->mod->get_mod_sample_size(j + 1);
                info->samplesLoopStart[j] = plugin->mod->get_mod_sample_loopstart(j + 1);
                info->samplesLoopEnd[j] = plugin->mod->get_mod_sample_loopend(j + 1);
                info->samplesVolume[j] = static_cast<unsigned short>(plugin->mod->get_mod_sample_volume(j + 1) / 4.0);
                int finetune = plugin->mod->get_mod_sample_finetune(j + 1);
                if (finetune > 127) {
                    finetune -= 256;
                    finetune /= 16;
                } else {
                    finetune /= 16;
                }
                info->samplesFineTune[j] = finetune;

                //info->samplesData[j] = fc->mi.mod->xxs[j].data;
            }
        }

        if (info->numInstruments > 0) {
            vector<string> instrumentnames = plugin->mod->get_instrument_names();

            info->instruments = new string[info->numInstruments];

            for (int j = 0; j < info->numInstruments; j++) {
                info->instruments[j] = instrumentnames.at(j);
            }
        }

        info->fileFormat = plugin->mod->get_metadata("type_long");
        info->fileFormatSpecific = plugin->mod->get_metadata("tracker");
        info->containerFileformats = plugin->mod->get_metadata("container_long");

        //get_current_channel_vu_mono seems to return 1.40317 for max volume for most formats, but max for protracker it is 1.11105
        if (info->fileFormat.substr(0, 10) == "ProTracker" || info->fileFormat.substr(0, 12) == "Soundtracker") {
            plugin->maxVuMeter = 1.11105;
        } else {
            plugin->maxVuMeter = 1.40317;
        }

        info->plugin = PLUGIN_libopenmpt;
        info->pluginName = PLUGIN_libopenmpt_NAME;
        info->setSeekable(true);
        //plugin->vuMeterBuffer = CreateQueue(22);
        return FMOD_OK;
    } catch (...) {
        delete plugin->mod;
        plugin->mod = nullptr;
        delete plugin;
        return FMOD_ERR_FORMAT;
    }
}

static FMOD_RESULT F_CALL close(FMOD_CODEC_STATE *codec) {
    delete static_cast<pluginLibopenmpt *>(codec->plugindata);
    return FMOD_OK;
}

static FMOD_RESULT F_CALL read(FMOD_CODEC_STATE *codec, void *buffer, unsigned int size, unsigned int *read) {
    auto *plugin = static_cast<pluginLibopenmpt *>(codec->plugindata);
    plugin->mod->read_interleaved_stereo(plugin->waveformat.frequency, size, static_cast<short *>(buffer));
    const auto vuMeters = new unsigned char[plugin->info->numChannels];


    for (int i = 0; i < plugin->info->numChannels; i++) {
        vuMeters[i] = (plugin->mod->get_current_channel_vu_mono(i) / plugin->maxVuMeter) * 100;
    }

    if (plugin->vuMeterBuffer.size() >= 70) {
        plugin->vuMeterBuffer.pop();
        plugin->rowBuffer.pop();
        plugin->patternBuffer.pop();
        plugin->orderBuffer.pop();
    }
    plugin->vuMeterBuffer.push(vuMeters);
    plugin->rowBuffer.push(plugin->mod->get_current_row());
    plugin->patternBuffer.push(plugin->mod->get_current_pattern());
    plugin->orderBuffer.push(plugin->mod->get_current_order());

    *read = size;
    return FMOD_OK;
}

static FMOD_RESULT F_CALL getLength(FMOD_CODEC_STATE *codec, unsigned int *length, FMOD_TIMEUNIT lengthtype) {
    const auto *plugin = static_cast<pluginLibopenmpt *>(codec->plugindata);

    if (lengthtype == FMOD_TIMEUNIT_MS_REAL) {
        *length = static_cast<unsigned int>(plugin->mod->get_duration_seconds() * 1000.0);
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
    const auto *plugin = static_cast<pluginLibopenmpt *>(codec->plugindata);

    if (postype == FMOD_TIMEUNIT_MUTE_VOICE) {
        //         // position is a mask
        //         for(int i = 0 ; i<plugin->info->numChannels ; i++)
        //         {
        //               openmpt::ext::interactive *interactive = static_cast<openmpt::ext::interactive *>( plugin->mod->get_interface( openmpt::ext::interactive_id ) );
        //
        //               if ( interactive ) {
        //                 interactive->set_channel_mute_status(i,(position >> i & 1));
        //                 cout << "muting channel : " << i << " " << (position >> i & 1) << endl;
        //                 cout << "muting channel mask: " << i << " " << (position) << endl;
        //               } else {
        //                 // interface not available
        //               }
        //         }

        for (int i = 0; i < plugin->info->numChannels; i++) {
            auto *interactive = static_cast<openmpt::ext::interactive *>(plugin->mod->
                get_interface(openmpt::ext::interactive_id));

            if (interactive) {
                bool mute = false;
                if (plugin->info->mutedChannelsMask.at(i) == '0') {
                    mute = true;
                }
                interactive->set_channel_mute_status(i, mute);
            } else {
                // interface not available
            }
        }

        return FMOD_OK;
    }
    if (postype == FMOD_TIMEUNIT_MS) {
        plugin->mod->set_position_seconds(position / 1000.0);
        return FMOD_OK;
    }

    return FMOD_ERR_UNSUPPORTED;
}

static FMOD_RESULT F_CALL getPosition(FMOD_CODEC_STATE *codec, unsigned int *position, FMOD_TIMEUNIT postype) {
    const auto *plugin = static_cast<pluginLibopenmpt *>(codec->plugindata);

    if (postype == FMOD_TIMEUNIT_MODVUMETER) {
        plugin->info->modVuMeters = plugin->vuMeterBuffer.front();
        return FMOD_OK;
    }
    if (postype == FMOD_TIMEUNIT_MODROW) {
        *position = plugin->rowBuffer.front();
        return FMOD_OK;
    }
    if (postype == FMOD_TIMEUNIT_MODPATTERN) {
        *position = plugin->patternBuffer.front();
        return FMOD_OK;
    }
    if (postype == FMOD_TIMEUNIT_MODORDER) {
        *position = plugin->orderBuffer.front();
        return FMOD_OK;
    }
    if (postype == FMOD_TIMEUNIT_SPEED) {
        *position = plugin->mod->get_current_speed();
        return FMOD_OK;
    }
    if (postype == FMOD_TIMEUNIT_BPM) {
        *position = plugin->mod->get_current_estimated_bpm();
        return FMOD_OK;
    }
    if (postype == FMOD_TIMEUNIT_MODPATTERN_INFO) {
        // set the mod pattern (notes etc.) in the info struct and just return 0

        plugin->info->modRows.clear();

        for (auto &pattern: plugin->info->patterns) {
            for (const auto &itr2: pattern) {
                delete itr2;
            }
            pattern.clear();
        }

        plugin->info->patterns.clear();

        for (int i = 0; i < plugin->mod->get_num_patterns(); i++) {
            const int numberRows = plugin->mod->get_pattern_num_rows(i);
            vector<BaseRow *> modRows(numberRows * plugin->info->numChannels);
            int counter = 0;
            for (int j = 0; j < numberRows; j++) {
                for (int k = 0; k < plugin->info->numChannels; k++) {
                    const auto row = new BaseRow();
                    //int trackidx = fc->mi.mod->xxp[i]->index[k];
                    row->note = plugin->mod->
                            get_pattern_row_channel_command(i, j, k, openmpt::module_ext::command_note);
                    row->sample = plugin->mod->get_pattern_row_channel_command(
                        i, j, k, openmpt::module_ext::command_instrument);
                    int effect = plugin->mod->get_pattern_row_channel_command(
                        i, j, k, openmpt::module_ext::command_effect);
                    if (effect > 0) {
                        effect--;
                    }
                    if (effect == 0x12) {
                        effect = 0x0e;
                    } else if (effect == 0x10) {
                        effect = 0x0f;
                    }

                    row->effect = effect;
                    row->param = plugin->mod->get_pattern_row_channel_command(
                        i, j, k, openmpt::module_ext::command_parameter);
                    row->effect2 = plugin->mod->get_pattern_row_channel_command(
                        i, j, k, openmpt::module_ext::command_volumeffect);
                    row->param2 = 0;
                    row->vol = plugin->mod->get_pattern_row_channel_command(
                        i, j, k, openmpt::module_ext::command_volume);

                    modRows[counter] = row;
                    counter++;
                }
            }
            plugin->info->patterns.push_back(modRows);
        }

        *position = 0;
        return FMOD_OK;
    }

    return FMOD_ERR_UNSUPPORTED;
}
