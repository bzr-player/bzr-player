#include <fstream>
#include <QColorDialog>
#include <QFileDialog>
#include <QMessageBox>
#include <QSettings>
#include "album.h"
#include "fmod_common.h"
#include "plugins.h"
#include "settingswindow.h"
#include "ui_settingswindow.h"

settingsWindow::settingsWindow(QWidget *parent) : QDialog(parent),
                                                  ui(new Ui::settingsWindow) {
    setWindowFlags(windowFlags().setFlag(Qt::WindowContextHelpButtonHint, false));
    ui->setupUi(this);
    mainWindow = static_cast<MainWindow *>(this->parent());
    connect(ui->textEditScrollerCustomText, &QTextEdit::textChanged, this, &settingsWindow::updateScrollText);

    ui->sliderVuMeterWidth->installEventFilter(this);
    ui->sliderVuMeterOpacity->installEventFilter(this);
    ui->sliderScrollerAmplitude->installEventFilter(this);
    ui->sliderScrollerFrequency->installEventFilter(this);
    ui->sliderScrollerSinusSpeed->installEventFilter(this);
    ui->sliderScrollerScrollSpeed->installEventFilter(this);
    ui->sliderScrollerVerticalPosition->installEventFilter(this);
    ui->sliderScrollerFontXScale->installEventFilter(this);
    ui->sliderScrollerFontYScale->installEventFilter(this);
    ui->sliderPrinterFontXScale->installEventFilter(this);
    ui->sliderPrinterFontYScale->installEventFilter(this);
    ui->sliderVuMeterPeakHeight->installEventFilter(this);
    ui->sliderReflectionOpacity->installEventFilter(this);
    ui->sliderAppearancePlaylistRowHeight->installEventFilter(this);
    ui->sliderAppearancePlaylistItemRowHeight->installEventFilter(this);
    ui->sliderAppearanceInfoRowHeight->installEventFilter(this);
    ui->sliderAppearanceSamplesRowHeight->installEventFilter(this);
    ui->sliderAppearanceInstrumentsRowHeight->installEventFilter(this);
    ui->sliderAppearanceNowPlayingFontSize->installEventFilter(this);
    ui->sliderDefaultAudioLevel->installEventFilter(this);
    ui->sliderNormalizerFadeTime->installEventFilter(this);
    ui->sliderNormalizerMaxAmp->installEventFilter(this);
    ui->sliderNormalizerThreshold->installEventFilter(this);
    ui->sliderStarfieldAmount->installEventFilter(this);
    ui->sliderStarfieldSpeed->installEventFilter(this);
    ui->sliderVisualizerResolutionWidth->installEventFilter(this);
    ui->sliderVisualizerResolutionHeight->installEventFilter(this);
    ui->sliderRasterBarsHeight->installEventFilter(this);
    ui->sliderRasterBarsSpeed->installEventFilter(this);
    ui->sliderRasterBarsOpacity->installEventFilter(this);
    ui->sliderRasterBarsVerticalSpacing->installEventFilter(this);
    ui->sliderRasterBarsAmount->installEventFilter(this);
    ui->sliderRotatingObjectFocalLength->installEventFilter(this);
    ui->sliderRotatingObjectModelSize->installEventFilter(this);
    ui->sliderRotatingObjectOrbitSize->installEventFilter(this);
    ui->sliderRotatingObjectOrbitSpeed->installEventFilter(this);

    ui->comboBoxAdPlugEmulator->installEventFilter(this);
    ui->comboBoxAdPlugEmulator->addItem("Tatsuyuki Satoh", "0");
    ui->comboBoxAdPlugEmulator->addItem("Ken Silverman", "1");
    ui->comboBoxAdPlugEmulator->addItem("Woody (DOSBox)", "2");
    ui->comboBoxAdPlugEmulator->addItem("Nuked OPL3", "3");

    ui->comboBoxAdPlugFreq->installEventFilter(this);
    ui->comboBoxAdPlugFreq->addItem("11025", "11025");
    ui->comboBoxAdPlugFreq->addItem("22050", "22050");
    ui->comboBoxAdPlugFreq->addItem("44100", "44100");

    ui->comboBoxAdPlugPlayback->installEventFilter(this);
    ui->comboBoxAdPlugPlayback->addItem("Mono", "0");
    ui->comboBoxAdPlugPlayback->addItem("Stereo", "1");
    ui->comboBoxAdPlugPlayback->addItem("Surround", "2");

    ui->comboBoxAtariAudioDefaultAudioChipClock->installEventFilter(this);
    ui->comboBoxAtariAudioDefaultAudioChipClock->addItem("1 MHz (Amstrad CPC / Oric)", "1000000");
    ui->comboBoxAtariAudioDefaultAudioChipClock->addItem("1.22 MHz (FM-7)", "1228800");
    ui->comboBoxAtariAudioDefaultAudioChipClock->addItem("1.5 MHz (Vectrex)", "1500000");
    ui->comboBoxAtariAudioDefaultAudioChipClock->addItem("1.75 MHz (Pentagon)", "1750000");
    ui->comboBoxAtariAudioDefaultAudioChipClock->addItem("1.76 MHz (T/S 2068)", "1764000");
    ui->comboBoxAtariAudioDefaultAudioChipClock->addItem("1.77 MHz (ZX Spectrum)", "1773450");
    ui->comboBoxAtariAudioDefaultAudioChipClock->addItem("1.78 MHz (MSX)", "1789772");
    ui->comboBoxAtariAudioDefaultAudioChipClock->addItem("2 MHz (Atari ST / Sharp X1)", "2000000");
    ui->comboBoxAtariAudioDefaultAudioChipClock->addItem("3.5 MHz (Taganrog)", "3500000");

    ui->comboBoxHivelyTrackerStereoSeparation->installEventFilter(this);
    ui->comboBoxHivelyTrackerStereoSeparation->addItem("0% (Mono)", "0");
    ui->comboBoxHivelyTrackerStereoSeparation->addItem("25%", "1");
    ui->comboBoxHivelyTrackerStereoSeparation->addItem("50%", "2");
    ui->comboBoxHivelyTrackerStereoSeparation->addItem("75%", "3");
    ui->comboBoxHivelyTrackerStereoSeparation->addItem("100% (Paula)", "4");

    ui->sliderKlystronOversampling->installEventFilter(this);

    ui->comboBoxLibopenmptFilter->installEventFilter(this);
    ui->comboBoxLibopenmptFilter->addItem("Auto", "auto");
    ui->comboBoxLibopenmptFilter->addItem("A500 Filter", "a500");
    ui->comboBoxLibopenmptFilter->addItem("A1200 Filter", "a1200");
    ui->comboBoxLibopenmptFilter->addItem("Unfiltered", "unfiltered");

    ui->comboBoxLibopenmptResampling->installEventFilter(this);
    ui->comboBoxLibopenmptResampling->addItem("Internal Default", "0");
    ui->comboBoxLibopenmptResampling->addItem("No Interpolation (1 tap)", "1");
    ui->comboBoxLibopenmptResampling->addItem("Linear (2 taps)", "2");
    ui->comboBoxLibopenmptResampling->addItem("Cubic (4 taps)", "4");
    ui->comboBoxLibopenmptResampling->addItem("Sinc (8 taps)", "8");

    ui->comboBoxLibopenmptDither->installEventFilter(this);
    ui->comboBoxLibopenmptDither->addItem("No dithering", "0");
    ui->comboBoxLibopenmptDither->addItem("Default", "1");
    ui->comboBoxLibopenmptDither->addItem("Rectangular, 0.5 bit depth", "2");
    ui->comboBoxLibopenmptDither->addItem("Rectangular, 1 bit depth", "3");

    ui->sliderLibopenmptStereoSeparation->installEventFilter(this);

    ui->comboBoxUadeFreq->installEventFilter(this);
    ui->comboBoxUadeFreq->addItem("11025", "11025");
    ui->comboBoxUadeFreq->addItem("22050", "22050");
    ui->comboBoxUadeFreq->addItem("32000", "32000");
    ui->comboBoxUadeFreq->addItem("44100", "44100");
    ui->comboBoxUadeFreq->addItem("48000", "48000");

    ui->comboBoxUadeResampler->installEventFilter(this);
    ui->comboBoxUadeResampler->addItem("None", "none");
    ui->comboBoxUadeResampler->addItem("Default", "default");
    ui->comboBoxUadeResampler->addItem("Sinc", "sinc");

    ui->sliderUadePanning->installEventFilter(this);

    ui->sliderUadeSilenceTimeOut->installEventFilter(this);

    ui->comboBoxUadeFilterEmuMode->installEventFilter(this);
    ui->comboBoxUadeFilterEmuMode->addItem("A500", "a500");
    ui->comboBoxUadeFilterEmuMode->addItem("A1200", "a1200");

    ui->comboBoxUadeLedFilter->installEventFilter(this);
    ui->comboBoxUadeLedFilter->addItem("Auto", "Auto");
    ui->comboBoxUadeLedFilter->addItem("Always On", "Always On");
    ui->comboBoxUadeLedFilter->addItem("Always Off", "Always Off");

    ui->comboBoxOutputDevice->installEventFilter(this);
    ui->comboBoxReverb->installEventFilter(this);

    ui->comboBoxOutputDevice->addItem("Default", FMOD_OUTPUTTYPE_AUTODETECT);
    ui->comboBoxOutputDevice->addItem("No Sound", FMOD_OUTPUTTYPE_NOSOUND);
    ui->comboBoxOutputDevice->addItem("WAV Writer", FMOD_OUTPUTTYPE_WAVWRITER);
#ifdef WIN32
    ui->comboBoxOutputDevice->addItem("WASAPI", FMOD_OUTPUTTYPE_WASAPI);
    ui->comboBoxOutputDevice->addItem("ASIO 2.0", FMOD_OUTPUTTYPE_ASIO);
    ui->comboBoxOutputDevice->addItem("Windows Sonic", FMOD_OUTPUTTYPE_WINSONIC);
#else
    ui->comboBoxOutputDevice->addItem("ALSA", FMOD_OUTPUTTYPE_PULSEAUDIO);
    ui->comboBoxOutputDevice->addItem("PulseAudio", FMOD_OUTPUTTYPE_ALSA);
#endif

    ui->comboBoxDefaultPlayMode->installEventFilter(this);
    ui->comboBoxDefaultPlayMode->addItem("Last used", -1);
    ui->comboBoxDefaultPlayMode->addItem("Repeat disabled", mainWindow->normal);
    ui->comboBoxDefaultPlayMode->addItem("Repeat all", mainWindow->repeatPlaylist);
    ui->comboBoxDefaultPlayMode->addItem("Repeat one", mainWindow->repeatSong);

    int index = ui->comboBoxOutputDevice->findData(mainWindow->getOutputDevice());
    ui->comboBoxOutputDevice->setCurrentIndex(index);

    ui->comboBoxReverb->addItem("Generic", "Generic");
    ui->comboBoxReverb->addItem("Padded cell", "Padded cell");
    ui->comboBoxReverb->addItem("Room", "Room");
    ui->comboBoxReverb->addItem("Bathroom", "Bathroom");
    ui->comboBoxReverb->addItem("Living room", "Living room");
    ui->comboBoxReverb->addItem("Stone room", "Stone room");
    ui->comboBoxReverb->addItem("Auditorium", "Auditorium");
    ui->comboBoxReverb->addItem("Concert hall", "Concert hall");
    ui->comboBoxReverb->addItem("Cave", "Cave");
    ui->comboBoxReverb->addItem("Arena", "Arena");
    ui->comboBoxReverb->addItem("Hangar", "Hangar");
    ui->comboBoxReverb->addItem("Carpeted hallway", "Carpeted hallway");
    ui->comboBoxReverb->addItem("Hallway", "Hallway");
    ui->comboBoxReverb->addItem("Stone corridor", "Stone corridor");
    ui->comboBoxReverb->addItem("Alley", "Alley");
    ui->comboBoxReverb->addItem("Forest", "Forest");
    ui->comboBoxReverb->addItem("City", "City");
    ui->comboBoxReverb->addItem("Mountains", "Mountains");
    ui->comboBoxReverb->addItem("Quarry", "Quarry");
    ui->comboBoxReverb->addItem("Plain", "Plain");
    ui->comboBoxReverb->addItem("Parking lot", "Parking lot");
    ui->comboBoxReverb->addItem("Sewer pipe", "Sewer pipe");
    ui->comboBoxReverb->addItem("Underwater", "Underwater");

    logDebugQ("Settings window getReverbPreset: " + mainWindow->getReverbPreset(), getClassName());
    index = ui->comboBoxReverb->findData(mainWindow->getReverbPreset());

    ui->comboBoxReverb->setCurrentIndex(index);

    ui->checkBoxOnlyOneInstance->setChecked(mainWindow->isOnlyOneInstanceEnabled());
    ui->checkBoxEnqueueItems->setChecked(mainWindow->getEnqueueItems());
    ui->checkBoxEnqueueItems->setEnabled(mainWindow->isOnlyOneInstanceEnabled());

    ui->checkBoxDefaultTrackLength->setChecked(mainWindow->getDefaultTrackLengthEnabled());

    ui->sliderDefaultTrackLength->installEventFilter(this);
    ui->sliderDefaultTrackLength->setValue(mainWindow->getDefaultTrackLengthValue());
    on_sliderDefaultTrackLength_valueChanged(mainWindow->getDefaultTrackLengthValue());

    ui->checkBoxStartWithCleanDefaultPlaylist->setChecked(mainWindow->getStartWithCleanDefaultPlaylistEnabled());

    ui->checkBoxShowLoopPoints->setChecked(mainWindow->getShowCheckBoxLoopPoints());
    mainWindow->showCheckBoxLoopPoints(mainWindow->getShowCheckBoxLoopPoints());

    ui->checkBoxDefaultAudioLevel->setChecked(mainWindow->getResetVolume());
    ui->sliderDefaultAudioLevel->setValue(mainWindow->getResetVolumeValue());

    const int comboBoxDefaultPlayModeIndex = ui->comboBoxDefaultPlayMode->findData(mainWindow->getDefaultPlayMode());
    ui->comboBoxDefaultPlayMode->setCurrentIndex(comboBoxDefaultPlayModeIndex);

    ui->checkBoxNormalizer->setChecked(mainWindow->isNormalizeEnabled());
    logDebugQ("mainWindow->getNormalizeEnabled(): " + QString::number(mainWindow->isNormalizeEnabled()),
              getClassName());

    ui->checkBoxReverb->setChecked(mainWindow->isReverbEnabled());
    logDebugQ("mainWindow->getReverbEnabled(): " + QString::number(mainWindow->isReverbEnabled()), getClassName());

    ui->checkBoxMilliseconds->setChecked(mainWindow->getDisplayMilliseconds());

    ui->checkBoxSystray->setChecked(mainWindow->getSystrayChecked());
    ui->checkBoxMinimizeToSystray->setChecked(mainWindow->getSystrayOnMinimizeChecked());
    ui->checkBoxMinimizeToSystray->setEnabled(mainWindow->getSystrayChecked());

    ui->checkBoxMenuBarHidden->setChecked(mainWindow->getMenuBarHiddenChecked());

    ui->sliderNormalizerFadeTime->setValue(mainWindow->getNormalizeFadeTime());
    ui->sliderNormalizerThreshold->setValue(mainWindow->getNormalizeThreshold());
    ui->sliderNormalizerMaxAmp->setValue(mainWindow->getNormalizeMaxAmp());

    ui->lineEditIgnoreSuffixes->setText(mainWindow->getIgnoreSuffix());
    ui->lineEditIgnorePrefixes->setText(mainWindow->getIgnorePrefix());

    ui->sliderAppearancePlaylistItemRowHeight->setValue(mainWindow->getPlaylistRowHeight());
    ui->sliderAppearancePlaylistRowHeight->setValue(mainWindow->getPlaylistsRowHeight());
    ui->sliderAppearanceInfoRowHeight->setValue(mainWindow->getInfoRowHeight());
    ui->sliderAppearanceSamplesRowHeight->setValue(mainWindow->getSamplesRowHeight());
    ui->sliderAppearanceInstrumentsRowHeight->setValue(mainWindow->getInstrumentsRowHeight());
    ui->sliderAppearanceNowPlayingFontSize->setValue(mainWindow->getNowPlayingFontSize());

    ui->sliderVuMeterWidth->setValue(mainWindow->getEffect()->getVuMeterWidth());
    ui->sliderVuMeterOpacity->setValue(mainWindow->getEffect()->getVuMeterOpacity());
    ui->sliderVuMeterPeakHeight->setValue(mainWindow->isVuMeterPeaksHeight());
    ui->checkBoxVuMeterPeaks->setChecked(mainWindow->isVuMeterPeaksEnabled());
    ui->sliderScrollerAmplitude->setValue(mainWindow->getEffect()->getAmplitude());
    ui->sliderScrollerFrequency->setValue(mainWindow->getEffect()->getFrequency() * 10000);
    ui->sliderScrollerSinusSpeed->setValue(mainWindow->getEffect()->getSinusSpeed() * 100);
    ui->sliderScrollerScrollSpeed->setValue(mainWindow->getEffect()->getScrollSpeed());
    ui->sliderScrollerVerticalPosition->setValue(mainWindow->getEffect()->getVerticalScrollPosition());
    ui->sliderScrollerFontXScale->setValue(mainWindow->getEffect()->getFontScaleX());
    ui->sliderScrollerFontYScale->setValue(mainWindow->getEffect()->getFontScaleY());
    ui->sliderPrinterFontXScale->setValue(mainWindow->getEffect()->getPrinterFontScaleX());
    ui->sliderPrinterFontYScale->setValue(mainWindow->getEffect()->getPrinterFontScaleY());
    ui->checkBoxReflectionEnabled->setChecked(mainWindow->getEffect()->getReflectionEnabled());
    ui->sliderReflectionOpacity->setValue(mainWindow->getEffect()->getReflectionOpacity());
    ui->sliderStarfieldAmount->setValue(mainWindow->getEffect()->getNumberOfStars());
    ui->sliderStarfieldSpeed->setValue(mainWindow->getEffect()->getStarSpeed());
    ui->checkBoxStarsEnabled->setChecked(mainWindow->getEffect()->getStarsEnabled());

    ui->checkBoxRotatingObjectOrbit->setChecked(mainWindow->getEffect()->getRotatingObjectOrbit());
    ui->checkBoxRotatingObjectWireframeEnabled->
            setChecked(mainWindow->getEffect()->getRotatingObjectWireframeEnabled());
    ui->comboBoxRotatingObjectModel->installEventFilter(this);
    ui->comboBoxRotatingObjectModel->addItem("Cube", "cube");
    ui->comboBoxRotatingObjectModel->addItem("Sphere", "sphere");
    ui->comboBoxRotatingObjectModel->addItem("Pyramid", "pyramid");
    const int dirindex = ui->comboBoxRotatingObjectModel->findData(mainWindow->getEffect()->getRotatingObjectModel());
    ui->comboBoxRotatingObjectModel->setCurrentIndex(dirindex);

    ui->comboBoxRotatingObjectMaterial->installEventFilter(this);
    ui->comboBoxRotatingObjectMaterial->addItem("None", "none");
    ui->comboBoxRotatingObjectMaterial->addItem("Flat", "flat");
    ui->comboBoxRotatingObjectMaterial->addItem("Lambert", "lambert");
    ui->comboBoxRotatingObjectMaterial->addItem("Blinn", "blinn");
    const int materialindex = ui->comboBoxRotatingObjectMaterial->findData(
        mainWindow->getEffect()->getRotatingObjectMaterial());
    ui->comboBoxRotatingObjectMaterial->setCurrentIndex(materialindex);

    ui->sliderRotatingObjectFocalLength->setValue(mainWindow->getEffect()->getRotatingObjectFocalLength());
    ui->sliderRotatingObjectModelSize->setValue(mainWindow->getEffect()->getRotatingObjectSize());
    ui->sliderRotatingObjectOrbitSize->setValue(mainWindow->getEffect()->getRotatingObjectOrbitSize());
    ui->sliderRotatingObjectOrbitSpeed->setValue(mainWindow->getEffect()->getRotatingObjectOrbitSpeed());
    ui->checkBoxRotatingObjectEnabled->setChecked(mainWindow->getEffect()->getRotatingObjectEnabled());
    // don't understand why it's not triggered, hence the following row
    on_checkBoxRotatingObjectEnabled_toggled(mainWindow->getEffect()->getRotatingObjectEnabled());

    ui->textEditScrollerCustomText->setText(mainWindow->getEffect()->getCustomScrolltext());
    ui->checkBoxScrollerCustomTextEnabled->setChecked(mainWindow->getEffect()->getCustomScrolltextEnabled());
    ui->checkBoxScrollerEnabled->setChecked(mainWindow->getEffect()->getScrollerEnabled());

    on_checkBoxScrollerEnabled_toggled(mainWindow->getEffect()->getScrollerEnabled());

    ui->checkBoxPrinterEnabled->setChecked(mainWindow->getEffect()->getPrinterEnabled());
    ui->checkBoxVuMeterEnabled->setChecked(mainWindow->getEffect()->isVuMeterEnabled());
    on_checkBoxVuMeterEnabled_toggled(mainWindow->getEffect()->isVuMeterEnabled());

    ui->checkBoxScrollerSinusFontScaling->setChecked(mainWindow->getEffect()->getSinusFontScalingEnabled());
    ui->comboBoxStarfieldDirection->installEventFilter(this);
    ui->comboBoxStarfieldDirection->addItem("Left", "left");
    ui->comboBoxStarfieldDirection->addItem("Right", "right");
    ui->comboBoxStarfieldDirection->addItem("Up", "up");
    ui->comboBoxStarfieldDirection->addItem("Down", "down");
    ui->comboBoxStarfieldDirection->addItem("In", "in");
    ui->comboBoxStarfieldDirection->addItem("Out", "out");
    const int modelindex = ui->comboBoxStarfieldDirection->findData(mainWindow->getEffect()->getStarsDirection());
    ui->comboBoxStarfieldDirection->setCurrentIndex(modelindex);
    ui->sliderVisualizerResolutionWidth->setValue(mainWindow->getEffect()->getResolutionWidth());
    ui->sliderVisualizerResolutionHeight->setValue(mainWindow->getEffect()->getResolutionHeight());
    ui->checkBoxVisualizerMaintainAspectRatio->setChecked(mainWindow->getEffect()->getKeepAspectRatio());
    ui->checkBoxRasterBarsEnabled->setChecked(mainWindow->getEffect()->getRasterBarsEnabled());
    ui->sliderRasterBarsAmount->setValue(mainWindow->getEffect()->getNumberOfRasterBars());
    ui->sliderRasterBarsHeight->setValue(mainWindow->getEffect()->getRasterBarsHeight());
    ui->sliderRasterBarsVerticalSpacing->setValue(mainWindow->getEffect()->getRasterBarsVerticalSpacing());
    ui->sliderRasterBarsSpeed->setValue(mainWindow->getEffect()->getRasterBarsSpeed());
    ui->sliderRasterBarsOpacity->setValue(mainWindow->getEffect()->getRasterbarsOpacity());
    forceUpdateToSliders();

    if (PLUGIN_libsidplayfp_LIB != "") {
        ui->comboBoxLibsidplayfpHvscFilesUpdate->installEventFilter(this);
        ui->comboBoxLibsidplayfpHvscFilesUpdate->addItem("At every start", "At every start");
        ui->comboBoxLibsidplayfpHvscFilesUpdate->addItem("Daily", "Daily");
        ui->comboBoxLibsidplayfpHvscFilesUpdate->addItem("Weekly", "Weekly");
        ui->comboBoxLibsidplayfpHvscFilesUpdate->addItem("Monthly", "Monthly");
        ui->comboBoxLibsidplayfpHvscFilesUpdate->addItem("Never", "Never");

        index = ui->comboBoxLibsidplayfpHvscFilesUpdate->findData(mainWindow->getBundledHvscFilesUpdateFrequency());
        ui->comboBoxLibsidplayfpHvscFilesUpdate->setCurrentIndex(index);
    }

    int extensionPos = mainWindow->getEffect()->getScrollerFont().lastIndexOf('.');
    const QString thumb(mainWindow->getEffect()->getScrollerFont().left(extensionPos) + ".thumb.png");
    ui->buttonScrollerFontImage->setIcon(QIcon(thumb));
    extensionPos = mainWindow->getEffect()->getPrinterFont().lastIndexOf('.');
    const QString thumbP(mainWindow->getEffect()->getPrinterFont().left(extensionPos) + ".thumb.png");
    ui->buttonPrinterFontImage->setIcon(QIcon(thumbP));

    if (PLUGIN_adplug_LIB != "") {
        loadSettingsAdplug();
    }

    if (PLUGIN_asap_LIB != "") {
        loadSettingsAsap();
    }

    if (PLUGIN_fluidsynth_LIB != "") {
        loadSettingsFluidsynth();
    }

    if (PLUGIN_atari_audio_LIB != "") {
        loadSettingsAtariAudio();
    }

    if (PLUGIN_furnace_LIB != "") {
        loadSettingsFurnace();
    }

    if (PLUGIN_game_music_emu_LIB != "") {
        loadSettingsGameMusicEmu();
    }

    if (PLUGIN_highly_experimental_LIB != "") {
        loadSettingsHighlyExperimental();
    }

    if (PLUGIN_highly_quixotic_LIB != "") {
        loadSettingsHighlyQuixotic();
    }

    if (PLUGIN_highly_theoretical_LIB != "") {
        loadSettingsHighlyTheoretical();
    }

    if (PLUGIN_hivelytracker_LIB != "") {
        loadSettingsHivelytracker();
    }

    if (PLUGIN_jaytrax_LIB != "") {
        loadSettingsJaytrax();
    }

    if (PLUGIN_klystron_LIB != "") {
        loadSettingsKlystron();
    }

    if (PLUGIN_lazyusf2_LIB != "") {
        loadSettingsLazyusf2();
    }

    if (PLUGIN_libkss_LIB != "") {
        loadSettingsLibkss();
    }

    if (PLUGIN_libopenmpt_LIB != "") {
        loadSettingsLibopenmpt();
    }

    if (PLUGIN_libsidplayfp_LIB != "") {
        loadSettingsLibsidplayfp();
    }

    if (PLUGIN_libvgm_LIB != "") {
        loadSettingsLibvgm();
    }

    if (PLUGIN_libxmp_LIB != "") {
        loadSettingsLibxmp();
    }

    if (PLUGIN_mdxmini_LIB != "") {
        loadSettingsMdxmini();
    }

    if (PLUGIN_uade_LIB != "") {
        loadSettingsUade();
    }

    if (PLUGIN_vgmstream_LIB != "") {
        loadSettingsVgmstream();
    }

    if (PLUGIN_vio2sf_LIB != "") {
        loadSettingsVio2sf();
    }

    if (PLUGIN_zxtune_LIB != "") {
        loadSettingsZxtune();
    }

    updateColorButtons();

    QStringList columns;
    columns << tr("TITLE") << tr("VERSION");

    ui->tableWidgetPlugins->setShowGrid(false);
    ui->tableWidgetPlugins->setFrameShape(QFrame::NoFrame);
    ui->tableWidgetPlugins->setFrameShadow(QFrame::Plain);
    ui->tableWidgetPlugins->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableWidgetPlugins->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableWidgetPlugins->setVerticalScrollMode(QAbstractItemView::ScrollPerPixel);
    ui->tableWidgetPlugins->setHorizontalScrollMode(QAbstractItemView::ScrollPerPixel);
    ui->tableWidgetPlugins->setFont(getDefaultFont());
    ui->tableWidgetPlugins->setFocusPolicy(Qt::NoFocus);
    ui->tableWidgetPlugins->horizontalHeader()->setStretchLastSection(true);
    ui->tableWidgetPlugins->horizontalHeader()->setSortIndicatorShown(false);
    ui->tableWidgetPlugins->verticalHeader()->setVisible(false);
    ui->tableWidgetPlugins->setWordWrap(false);

    ui->tableWidgetPlugins->setHorizontalHeaderLabels(columns);
    ui->tableWidgetPlugins->horizontalHeaderItem(0)->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    ui->tableWidgetPlugins->horizontalHeaderItem(1)->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);

    ui->tableWidgetPlugins->setColumnWidth(0, 135);
    ui->tableWidgetPlugins->setColumnWidth(1, 65);

    ui->tableWidgetPlugins->setRowCount(PLUGINS_COUNT);
    int row = 0;

    ui->tableWidgetPlugins->setItem(row, 1, new QTableWidgetItem(PLUGIN_fmod_VERSION));
    ui->tableWidgetPlugins->setItem(row++, 0, new QTableWidgetItem(PLUGIN_fmod_NAME));

    if (PLUGIN_adplug_LIB != "") {
        ui->tableWidgetPlugins->setItem(row, 1, new QTableWidgetItem(PLUGIN_adplug_VERSION));
        ui->tableWidgetPlugins->setItem(row++, 0, new QTableWidgetItem(PLUGIN_adplug_NAME));
    }

    if (PLUGIN_asap_LIB != "") {
        ui->tableWidgetPlugins->setItem(row, 1, new QTableWidgetItem(PLUGIN_asap_VERSION));
        ui->tableWidgetPlugins->setItem(row++, 0, new QTableWidgetItem(PLUGIN_asap_NAME));
    }

    if (PLUGIN_atari_audio_LIB != "") {
        ui->tableWidgetPlugins->setItem(row, 1, new QTableWidgetItem(PLUGIN_atari_audio_VERSION));
        ui->tableWidgetPlugins->setItem(row++, 0, new QTableWidgetItem(PLUGIN_atari_audio_NAME));
    }

    if (PLUGIN_audiodecoder_wsr_LIB != "") {
        ui->tableWidgetPlugins->setItem(row, 1, new QTableWidgetItem(PLUGIN_audiodecoder_wsr_VERSION));
        ui->tableWidgetPlugins->setItem(row++, 0, new QTableWidgetItem(PLUGIN_audiodecoder_wsr_NAME));
    }

    if (PLUGIN_audiofile_LIB != "") {
        ui->tableWidgetPlugins->setItem(row, 1, new QTableWidgetItem(PLUGIN_audiofile_VERSION));
        ui->tableWidgetPlugins->setItem(row++, 0, new QTableWidgetItem(PLUGIN_audiofile_NAME));
    }

    if (PLUGIN_flod_LIB != "") {
        ui->tableWidgetPlugins->setItem(row, 1, new QTableWidgetItem(PLUGIN_flod_VERSION));
        ui->tableWidgetPlugins->setItem(row++, 0, new QTableWidgetItem(PLUGIN_flod_NAME));
    }

    if (PLUGIN_fluidsynth_LIB != "") {
        ui->tableWidgetPlugins->setItem(row, 1, new QTableWidgetItem(PLUGIN_fluidsynth_VERSION));
        ui->tableWidgetPlugins->setItem(row++, 0, new QTableWidgetItem(PLUGIN_fluidsynth_NAME));
    }

    if (PLUGIN_furnace_LIB != "") {
        ui->tableWidgetPlugins->setItem(row, 1, new QTableWidgetItem(PLUGIN_furnace_VERSION));
        ui->tableWidgetPlugins->setItem(row++, 0, new QTableWidgetItem(PLUGIN_furnace_NAME));
    }

    if (PLUGIN_game_music_emu_LIB != "") {
        ui->tableWidgetPlugins->setItem(row, 1, new QTableWidgetItem(PLUGIN_game_music_emu_VERSION));
        ui->tableWidgetPlugins->setItem(row++, 0, new QTableWidgetItem(PLUGIN_game_music_emu_NAME));
    }

    if (PLUGIN_highly_experimental_LIB != "") {
        ui->tableWidgetPlugins->setItem(row, 1, new QTableWidgetItem(PLUGIN_highly_experimental_VERSION));
        ui->tableWidgetPlugins->setItem(row++, 0, new QTableWidgetItem(PLUGIN_highly_experimental_NAME));
    }

    if (PLUGIN_highly_quixotic_LIB != "") {
        ui->tableWidgetPlugins->setItem(row, 1, new QTableWidgetItem(PLUGIN_highly_quixotic_VERSION));
        ui->tableWidgetPlugins->setItem(row++, 0, new QTableWidgetItem(PLUGIN_highly_quixotic_NAME));
    }

    if (PLUGIN_highly_theoretical_LIB != "") {
        ui->tableWidgetPlugins->setItem(row, 1, new QTableWidgetItem(PLUGIN_highly_theoretical_VERSION));
        ui->tableWidgetPlugins->setItem(row++, 0, new QTableWidgetItem(PLUGIN_highly_theoretical_NAME));
    }

    if (PLUGIN_hivelytracker_LIB != "") {
        ui->tableWidgetPlugins->setItem(row, 1, new QTableWidgetItem(PLUGIN_hivelytracker_VERSION));
        ui->tableWidgetPlugins->setItem(row++, 0, new QTableWidgetItem(PLUGIN_hivelytracker_NAME));
    }

    if (PLUGIN_jaytrax_LIB != "") {
        ui->tableWidgetPlugins->setItem(row, 1, new QTableWidgetItem(PLUGIN_jaytrax_VERSION));
        ui->tableWidgetPlugins->setItem(row++, 0, new QTableWidgetItem(PLUGIN_jaytrax_NAME));
    }

    if (PLUGIN_kdm_LIB != "") {
        ui->tableWidgetPlugins->setItem(row, 1, new QTableWidgetItem(PLUGIN_kdm_VERSION));
        ui->tableWidgetPlugins->setItem(row++, 0, new QTableWidgetItem(PLUGIN_kdm_NAME));
    }

    if (PLUGIN_klystron_LIB != "") {
        ui->tableWidgetPlugins->setItem(row, 1, new QTableWidgetItem(PLUGIN_klystron_VERSION));
        ui->tableWidgetPlugins->setItem(row++, 0, new QTableWidgetItem(PLUGIN_klystron_NAME));
    }

    if (PLUGIN_lazyusf2_LIB != "") {
        ui->tableWidgetPlugins->setItem(row, 1, new QTableWidgetItem(PLUGIN_lazyusf2_VERSION));
        ui->tableWidgetPlugins->setItem(row++, 0, new QTableWidgetItem(PLUGIN_lazyusf2_NAME));
    }

    if (PLUGIN_libkss_LIB != "") {
        ui->tableWidgetPlugins->setItem(row, 1, new QTableWidgetItem(PLUGIN_libkss_VERSION));
        ui->tableWidgetPlugins->setItem(row++, 0, new QTableWidgetItem(PLUGIN_libkss_NAME));
    }

    if (PLUGIN_libopenmpt_LIB != "") {
        ui->tableWidgetPlugins->setItem(row, 1, new QTableWidgetItem(PLUGIN_libopenmpt_VERSION));
        ui->tableWidgetPlugins->setItem(row++, 0, new QTableWidgetItem(PLUGIN_libopenmpt_NAME));
    }

    if (PLUGIN_libpac_LIB != "") {
        ui->tableWidgetPlugins->setItem(row, 1, new QTableWidgetItem(PLUGIN_libpac_VERSION));
        ui->tableWidgetPlugins->setItem(row++, 0, new QTableWidgetItem(PLUGIN_libpac_NAME));
    }

    if (PLUGIN_libsidplayfp_LIB != "") {
        ui->tableWidgetPlugins->setItem(row, 1, new QTableWidgetItem(PLUGIN_libsidplayfp_VERSION));
        ui->tableWidgetPlugins->setItem(row++, 0, new QTableWidgetItem(PLUGIN_libsidplayfp_NAME));
    }

    if (PLUGIN_libxmp_LIB != "") {
        ui->tableWidgetPlugins->setItem(row, 1, new QTableWidgetItem(PLUGIN_libxmp_VERSION));
        ui->tableWidgetPlugins->setItem(row++, 0, new QTableWidgetItem(PLUGIN_libxmp_NAME));
    }

    if (PLUGIN_mdxmini_LIB != "") {
        ui->tableWidgetPlugins->setItem(row, 1, new QTableWidgetItem(PLUGIN_mdxmini_VERSION));
        ui->tableWidgetPlugins->setItem(row++, 0, new QTableWidgetItem(PLUGIN_mdxmini_NAME));
    }

    if (PLUGIN_organya_decoder_LIB != "") {
        ui->tableWidgetPlugins->setItem(row, 1, new QTableWidgetItem(PLUGIN_organya_decoder_VERSION));
        ui->tableWidgetPlugins->setItem(row++, 0, new QTableWidgetItem(PLUGIN_organya_decoder_NAME));
    }

    if (PLUGIN_protrekkr_LIB != "") {
        ui->tableWidgetPlugins->setItem(row, 1, new QTableWidgetItem(PLUGIN_protrekkr_VERSION));
        ui->tableWidgetPlugins->setItem(row++, 0, new QTableWidgetItem(PLUGIN_protrekkr_NAME));
    }

    if (PLUGIN_sc68_LIB != "") {
        ui->tableWidgetPlugins->setItem(row, 1, new QTableWidgetItem(PLUGIN_sc68_VERSION));
        ui->tableWidgetPlugins->setItem(row++, 0, new QTableWidgetItem(PLUGIN_sc68_NAME));
    }

    if (PLUGIN_sunvox_lib_LIB != "") {
        ui->tableWidgetPlugins->setItem(row, 1, new QTableWidgetItem(PLUGIN_sunvox_lib_VERSION));
        ui->tableWidgetPlugins->setItem(row++, 0, new QTableWidgetItem(PLUGIN_sunvox_lib_NAME));
    }

    if (PLUGIN_v2m_player_LIB != "") {
        ui->tableWidgetPlugins->setItem(row, 1, new QTableWidgetItem(PLUGIN_v2m_player_VERSION));
        ui->tableWidgetPlugins->setItem(row++, 0, new QTableWidgetItem(PLUGIN_v2m_player_NAME));
    }

    if (PLUGIN_libvgm_LIB != "") {
        ui->tableWidgetPlugins->setItem(row, 1, new QTableWidgetItem(PLUGIN_libvgm_VERSION));
        ui->tableWidgetPlugins->setItem(row++, 0, new QTableWidgetItem(PLUGIN_libvgm_NAME));
    }

    if (PLUGIN_vgmstream_LIB != "") {
        ui->tableWidgetPlugins->setItem(row, 1, new QTableWidgetItem(PLUGIN_vgmstream_VERSION));
        ui->tableWidgetPlugins->setItem(row++, 0, new QTableWidgetItem(PLUGIN_vgmstream_NAME));
    }

    if (PLUGIN_vio2sf_LIB != "") {
        ui->tableWidgetPlugins->setItem(row, 1, new QTableWidgetItem(PLUGIN_vio2sf_VERSION));
        ui->tableWidgetPlugins->setItem(row++, 0, new QTableWidgetItem(PLUGIN_vio2sf_NAME));
    }

    if (PLUGIN_uade_LIB != "") {
        ui->tableWidgetPlugins->setItem(row, 1, new QTableWidgetItem(PLUGIN_uade_VERSION));
        ui->tableWidgetPlugins->setItem(row++, 0, new QTableWidgetItem(PLUGIN_uade_NAME));
    }

    if (PLUGIN_zxtune_LIB != "") {
        ui->tableWidgetPlugins->setItem(row, 1, new QTableWidgetItem(PLUGIN_zxtune_VERSION));
        ui->tableWidgetPlugins->setItem(row++, 0, new QTableWidgetItem(PLUGIN_zxtune_NAME));
    }

    if (PLUGIN_libsidplayfp_LIB != "") {
        const QDateTime qdt = QDateTime::fromSecsSinceEpoch(mainWindow->getBundledHvscFilesDownloadEpoch());
        if (mainWindow->getBundledHvscFilesDownloadEpoch() > 0) {
            ui->labelLibsidplayfpHvscFilesDownloadDetails->setText(
                "HVSC documents downloaded to " + mainWindow->getBundledHvscFilesPath() + "\nLast update at " + qdt.
                toString("yyyy-MM-dd hh:mm:ss"));
        } else {
            ui->labelLibsidplayfpHvscFilesDownloadDetails->setText("Never downloaded");
        }
    }

    ui->tableWidgetPlugins->sortItems(0);
    ui->tableWidgetPlugins->setRowCount(row);
    ui->albumGridScrollerFont->setVisible(false);
    ui->albumGridPrinterFont->setVisible(false);

    const QDir directory(MainWindow::resourcesVisualizerFontsPath);
    QStringList images = directory.entryList(QStringList() << "*.thumb.png", QDir::Files);

    foreach(QString filename, images) {
        QString filePath = MainWindow::resourcesVisualizerFontsPath + "/" + filename;
        const auto albumScroller = new Album(filename);
        albumScroller->artwork = filePath;
        albumScroller->title = filename.replace(".thumb.png", "");
        albumScroller->path = filePath.replace(".thumb.png", ".png");
        albumScroller->putPixmap(albumScroller->artwork);
        ui->albumGridScrollerFont->AddAlbum(albumScroller);

        const auto albumPrinter = new Album(filename);
        albumPrinter->artwork = filePath;
        albumPrinter->title = filename.replace(".thumb.png", "");
        albumPrinter->path = filePath.replace(".thumb.png", ".png");
        albumPrinter->putPixmap(albumScroller->artwork);
        ui->albumGridPrinterFont->AddAlbum(albumPrinter);

        connect(albumScroller, &Album::clickedAddAlbum, this, &settingsWindow::loadBitmapFontScroller);
        connect(albumPrinter, &Album::clickedAddAlbum, this, &settingsWindow::loadBitmapFontPrinter);
    }

    updateCheckBoxes();
    on_buttonGeneral_clicked();
}

settingsWindow::~settingsWindow() {
    delete ui;
}

void settingsWindow::on_sliderDefaultAudioLevel_sliderMoved(int position) {
}

void settingsWindow::on_checkBoxDefaultAudioLevel_toggled(const bool isChecked) const {
    ui->labelDefaultAudioLevelValue->setEnabled(isChecked);
    ui->sliderDefaultAudioLevel->setEnabled(isChecked);
    ui->checkBoxDefaultAudioLevel->setIcon(mainWindow->icons[isChecked ? "checkbox-on" : "checkbox-off"]);
}

void settingsWindow::on_sliderDefaultAudioLevel_valueChanged(const int value) const {
    ui->labelDefaultAudioLevelValue->setText(QString::number(value) + "%");
}

void settingsWindow::on_sliderNormalizerFadeTime_valueChanged(const int value) const {
    ui->labelNormalizerFadeTimeValue->setText(QString::number(value));
    mainWindow->setNormalizeFadeTime(ui->sliderNormalizerFadeTime->value());
}

void settingsWindow::on_sliderNormalizerThreshold_valueChanged(const int value) const {
    ui->labelNormalizerThresholdValue->setText(QString::number(value) + "%");
    mainWindow->setNormalizeThreshold(ui->sliderNormalizerThreshold->value());
}

void settingsWindow::on_sliderNormalizerMaxAmp_valueChanged(const int value) const {
    ui->labelNormalizerMaxAmpValue->setText(QString::number(value));
    mainWindow->setNormalizeMaxAmp(ui->sliderNormalizerMaxAmp->value());
}

void settingsWindow::on_checkBoxNormalizer_toggled(const bool isChecked) const {
    logDebug("on_checkBoxNormalizer_toggled", getClassName());
    ui->sliderNormalizerFadeTime->setEnabled(isChecked);
    ui->sliderNormalizerThreshold->setEnabled(isChecked);
    ui->sliderNormalizerMaxAmp->setEnabled(isChecked);
    ui->labelNormalizerFadeTimeValue->setEnabled(isChecked);
    ui->labelNormalizerThresholdValue->setEnabled(isChecked);
    ui->labelNormalizerMaxAmpValue->setEnabled(isChecked);

    mainWindow->setNormalizeEnabled(isChecked);
    ui->checkBoxNormalizer->setIcon(mainWindow->icons[isChecked ? "checkbox-on" : "checkbox-off"]);
}

void settingsWindow::on_checkBoxReverb_toggled(const bool isChecked) const {
    logDebug("on_checkBoxReverb_toggled", getClassName());
    ui->comboBoxReverb->setEnabled(isChecked);

    mainWindow->setReverbEnabled(isChecked);
    ui->checkBoxReverb->setIcon(mainWindow->icons[isChecked ? "checkbox-on" : "checkbox-off"]);
}

bool settingsWindow::eventFilter(QObject *obj, QEvent *event) {
    if (event->type() == QEvent::Wheel &&
        (obj == ui->sliderVuMeterWidth ||
         obj == ui->sliderVuMeterOpacity ||
         obj == ui->sliderScrollerAmplitude ||
         obj == ui->sliderScrollerFrequency ||
         obj == ui->sliderScrollerSinusSpeed ||
         obj == ui->sliderScrollerScrollSpeed ||
         obj == ui->sliderScrollerVerticalPosition ||
         obj == ui->sliderScrollerFontXScale ||
         obj == ui->sliderScrollerFontYScale ||
         obj == ui->sliderPrinterFontXScale ||
         obj == ui->sliderPrinterFontYScale ||
         obj == ui->sliderVuMeterPeakHeight ||
         obj == ui->sliderReflectionOpacity ||
         obj == ui->sliderStarfieldAmount ||
         obj == ui->sliderStarfieldSpeed ||
         obj == ui->sliderAppearancePlaylistRowHeight ||
         obj == ui->sliderAppearancePlaylistItemRowHeight ||
         obj == ui->sliderAppearanceInfoRowHeight ||
         obj == ui->sliderAppearanceSamplesRowHeight ||
         obj == ui->sliderAppearanceInstrumentsRowHeight ||
         obj == ui->sliderAppearanceNowPlayingFontSize ||
         obj == ui->sliderDefaultAudioLevel ||
         obj == ui->sliderNormalizerFadeTime ||
         obj == ui->sliderNormalizerMaxAmp ||
         obj == ui->sliderNormalizerThreshold ||
         obj == ui->comboBoxReverb ||
         obj == ui->comboBoxUadeFreq ||
         obj == ui->comboBoxUadeResampler ||
         obj == ui->sliderUadePanning ||
         obj == ui->comboBoxUadeFilterEmuMode ||
         obj == ui->comboBoxUadeLedFilter ||
         obj == ui->comboBoxOutputDevice ||
         obj == ui->comboBoxStarfieldDirection ||
         obj == ui->sliderVisualizerResolutionHeight ||
         obj == ui->sliderVisualizerResolutionWidth ||
         obj == ui->sliderRasterBarsHeight ||
         obj == ui->sliderRasterBarsSpeed ||
         obj == ui->sliderRasterBarsOpacity ||
         obj == ui->sliderRasterBarsVerticalSpacing ||
         obj == ui->sliderRasterBarsAmount ||
         obj == ui->sliderRotatingObjectFocalLength ||
         obj == ui->sliderRotatingObjectModelSize ||
         obj == ui->comboBoxLibopenmptFilter ||
         obj == ui->comboBoxLibopenmptResampling ||
         obj == ui->comboBoxLibopenmptDither ||
         obj == ui->sliderLibopenmptStereoSeparation ||
         obj == ui->comboBoxLibsidplayfpHvscFilesUpdate ||
         obj == ui->sliderUadeSilenceTimeOut ||
         obj == ui->comboBoxAdPlugEmulator ||
         obj == ui->comboBoxAdPlugFreq ||
         obj == ui->comboBoxAdPlugPlayback ||
         obj == ui->comboBoxAtariAudioDefaultAudioChipClock ||
         obj == ui->comboBoxHivelyTrackerStereoSeparation ||
         obj == ui->sliderKlystronOversampling ||
         obj == ui->comboBoxDefaultPlayMode ||
         obj == ui->comboBoxRotatingObjectMaterial ||
         obj == ui->comboBoxRotatingObjectModel ||
         obj == ui->sliderRotatingObjectOrbitSize ||
         obj == ui->sliderRotatingObjectOrbitSpeed ||
         obj == ui->sliderDefaultTrackLength)) {
        return true;
    }

    return QWidget::eventFilter(obj, event);
}

void settingsWindow::on_buttonOk_clicked() {
    if (ui->comboBoxOutputDevice->itemData(ui->comboBoxOutputDevice->currentIndex()).toInt() !=
        mainWindow->getOutputDevice()) {
        mainWindow->setOutputDeviceSetting(
            ui->comboBoxOutputDevice->itemData(ui->comboBoxOutputDevice->currentIndex()).toInt());
    }

    mainWindow->setResetVolume(ui->checkBoxDefaultAudioLevel->checkState() == Qt::Checked);
    mainWindow->setResetVolumeValue(ui->sliderDefaultAudioLevel->value());
    mainWindow->setDefaultPlayMode(ui->comboBoxDefaultPlayMode->currentData().toInt());
    mainWindow->setSystrayChecked(ui->checkBoxSystray->checkState() == Qt::Checked);
    mainWindow->setSystrayOnMinimizeChecked(ui->checkBoxMinimizeToSystray->checkState() == Qt::Checked);
    mainWindow->setMenuBarHiddenChecked(ui->checkBoxMenuBarHidden->checkState() == Qt::Checked);
    mainWindow->setIgnoreSuffix(ui->lineEditIgnoreSuffixes->text());
    mainWindow->setIgnorePrefix(ui->lineEditIgnorePrefixes->text());
    mainWindow->setDefaultTrackLengthEnable(ui->checkBoxDefaultTrackLength->checkState() == Qt::Checked);
    mainWindow->setDefaultTrackLengthValue(ui->sliderDefaultTrackLength->value());
    mainWindow->setStartWithCleanDefaultPlaylistEnabled(
        ui->checkBoxStartWithCleanDefaultPlaylist->checkState() == Qt::Checked);

    updateScrollText();

    if (PLUGIN_adplug_LIB != "") {
        saveSettingsAdplug();
    }

    if (PLUGIN_asap_LIB != "") {
        saveSettingsAsap();
    }

    if (PLUGIN_atari_audio_LIB != "") {
        saveSettingsAtariAudio();
    }

    if (PLUGIN_fluidsynth_LIB != "") {
        saveSettingsFluidsynth();
    }

    if (PLUGIN_furnace_LIB != "") {
        saveSettingsFurnace();
    }

    if (PLUGIN_game_music_emu_LIB != "") {
        saveSettingsGameMusicEmu();
    }

    if (PLUGIN_highly_experimental_LIB != "") {
        saveSettingsHighlyExperimental();
    }

    if (PLUGIN_highly_quixotic_LIB != "") {
        saveSettingsHighlyQuixotic();
    }

    if (PLUGIN_highly_theoretical_LIB != "") {
        saveSettingsHighlyTheoretical();
    }

    if (PLUGIN_hivelytracker_LIB != "") {
        saveSettingsHivelytracker();
    }

    if (PLUGIN_jaytrax_LIB != "") {
        saveSettingsJaytrax();
    }

    if (PLUGIN_klystron_LIB != "") {
        saveSettingsKlystron();
    }

    if (PLUGIN_lazyusf2_LIB != "") {
        saveSettingsLazyusf2();
    }

    if (PLUGIN_libkss_LIB != "") {
        saveSettingsLibkss();
    }

    if (PLUGIN_libopenmpt_LIB != "") {
        saveSettingsLibopenmpt();
    }

    if (PLUGIN_libsidplayfp_LIB != "") {
        saveSettingsLibsidplayfp();
    }

    if (PLUGIN_libvgm_LIB != "") {
        saveSettingsLibvgm();
    }

    if (PLUGIN_libxmp_LIB != "") {
        saveSettingsLibxmp();
    }

    if (PLUGIN_mdxmini_LIB != "") {
        saveSettingsMdxmini();
    }

    if (PLUGIN_uade_LIB != "") {
        saveSettingsUade();
    }

    if (PLUGIN_vgmstream_LIB != "") {
        saveSettingsVgmstream();
    }

    if (PLUGIN_vio2sf_LIB != "") {
        saveSettingsVio2sf();
    }

    if (PLUGIN_zxtune_LIB != "") {
        saveSettingsZxtune();
    }

    mainWindow->saveSettings();

    close();
}

void settingsWindow::on_comboBoxReverb_textActivated(const QString &arg1) const {
    mainWindow->setReverbPreset(arg1);
    const bool checkedReverb = ui->checkBoxReverb->checkState() == Qt::Checked;
    mainWindow->setReverbEnabled(checkedReverb);
}

void settingsWindow::loadSettingsAdplug() const {
    // read config from disk
    string filename = userPath.toStdString() + PLUGIN_CONFIGS_DIR "/" PLUGIN_adplug_CONFIG_FILENAME;
    ifstream ifs(filename.c_str());
    bool useDefaults = false;

    if (ifs.fail()) {
        // the file could not be opened
        useDefaults = true;
    }

    // defaults
    ui->comboBoxAdPlugEmulator->setCurrentIndex(ui->comboBoxAdPlugEmulator->findData("2"));
    ui->comboBoxAdPlugFreq->setCurrentIndex(ui->comboBoxAdPlugFreq->findData("44100"));
    ui->comboBoxAdPlugPlayback->setCurrentIndex(ui->comboBoxAdPlugPlayback->findData("2"));
    ui->checkBoxAdPlugContinuousPlayback->setChecked(false);

    if (!useDefaults) {
        string line;

        while (getline(ifs, line)) {
            auto i = line.find_first_of('=');
            if (i == string::npos) continue;

            string word = line.substr(0, i);
            string value = line.substr(i + 1);

            if (word == "emulator") {
                int index = ui->comboBoxAdPlugEmulator->findData(value.c_str());
                ui->comboBoxAdPlugEmulator->setCurrentIndex(index);
            } else if (word == "frequency") {
                int index = ui->comboBoxAdPlugFreq->findData(value.c_str());
                ui->comboBoxAdPlugFreq->setCurrentIndex(index);
            } else if (word == "playback") {
                int index = ui->comboBoxAdPlugPlayback->findData(value.c_str());
                ui->comboBoxAdPlugPlayback->setCurrentIndex(index);
            } else if (word == "continuousPlayback") {
                ui->checkBoxAdPlugContinuousPlayback->setChecked(value == "true");
            }
        }

        ifs.close();
    }
}

void settingsWindow::loadSettingsAsap() const {
    // read config from disk
    string filename = userPath.toStdString() + PLUGIN_CONFIGS_DIR "/" PLUGIN_asap_CONFIG_FILENAME;
    ifstream ifs(filename.c_str());
    bool useDefaults = false;

    if (ifs.fail()) {
        // the file could not be opened
        useDefaults = true;
    }

    // defaults
    ui->checkBoxAsapContinuousPlayback->setChecked(false);

    if (!useDefaults) {
        string line;

        while (getline(ifs, line)) {
            auto i = line.find_first_of('=');
            if (i == string::npos) continue;

            string word = line.substr(0, i);
            string value = line.substr(i + 1);

            if (word == "continuousPlayback") {
                ui->checkBoxAsapContinuousPlayback->setChecked(value == "true");
            }
        }

        ifs.close();
    }
}

void settingsWindow::loadSettingsAtariAudio() const {
    // read config from disk
    string filename = userPath.toStdString() + PLUGIN_CONFIGS_DIR "/" PLUGIN_atari_audio_CONFIG_FILENAME;
    ifstream ifs(filename.c_str());
    bool useDefaults = false;

    if (ifs.fail()) {
        // the file could not be opened
        useDefaults = true;
    }

    // defaults
    ui->comboBoxAtariAudioDefaultAudioChipClock->setCurrentIndex(
        ui->comboBoxAtariAudioDefaultAudioChipClock->findData("2000000"));
    ui->checkBoxAtariAudioContinuousPlayback->setChecked(false);

    if (!useDefaults) {
        string line;

        while (getline(ifs, line)) {
            auto i = line.find_first_of('=');
            if (i == string::npos) continue;

            string word = line.substr(0, i);
            string value = line.substr(i + 1);

            if (word == "defaultAudioChipClock") {
                int index = ui->comboBoxAtariAudioDefaultAudioChipClock->findData(value.c_str());
                ui->comboBoxAtariAudioDefaultAudioChipClock->setCurrentIndex(index);
            } else if (word == "continuousPlayback") {
                ui->checkBoxAtariAudioContinuousPlayback->setChecked(value == "true");
            }
        }

        ifs.close();
    }
}

void settingsWindow::loadSettingsFluidsynth() const {
    // read config from disk
    string filename = userPath.toStdString() + PLUGIN_CONFIGS_DIR "/" PLUGIN_fluidsynth_CONFIG_FILENAME;
    ifstream ifs(filename.c_str());
    bool useDefaults = false;

    if (ifs.fail()) {
        // the file could not be opened
        useDefaults = true;
    }

    // defaults
    ui->checkBoxFluidsynthContinuousPlayback->setChecked(false);

    if (!useDefaults) {
        string line;

        while (getline(ifs, line)) {
            auto i = line.find_first_of('=');
            if (i == string::npos) continue;

            string word = line.substr(0, i);
            string value = line.substr(i + 1);

            if (word == "continuousPlayback") {
                ui->checkBoxFluidsynthContinuousPlayback->setChecked(value == "true");
            }
        }

        ifs.close();
    }
}

void settingsWindow::loadSettingsFurnace() const {
    // read config from disk
    string filename = userPath.toStdString() + PLUGIN_CONFIGS_DIR "/" PLUGIN_furnace_CONFIG_FILENAME;
    ifstream ifs(filename.c_str());
    bool useDefaults = false;

    if (ifs.fail()) {
        // the file could not be opened
        useDefaults = true;
    }

    // defaults
    ui->checkBoxFurnaceContinuousPlayback->setChecked(false);

    if (!useDefaults) {
        string line;

        while (getline(ifs, line)) {
            auto i = line.find_first_of('=');
            if (i == string::npos) continue;

            string word = line.substr(0, i);
            string value = line.substr(i + 1);

            if (word == "continuousPlayback") {
                ui->checkBoxFurnaceContinuousPlayback->setChecked(value == "true");
            }
        }

        ifs.close();
    }
}

void settingsWindow::loadSettingsGameMusicEmu() const {
    // read config from disk
    string filename = userPath.toStdString() + PLUGIN_CONFIGS_DIR "/" PLUGIN_game_music_emu_CONFIG_FILENAME;
    ifstream ifs(filename.c_str());
    bool useDefaults = false;

    if (ifs.fail()) {
        // the file could not be opened
        useDefaults = true;
    }

    // defaults
    ui->checkBoxGameMusicEmuContinuousPlayback->setChecked(false);

    if (!useDefaults) {
        string line;

        while (getline(ifs, line)) {
            auto i = line.find_first_of('=');
            if (i == string::npos) continue;

            string word = line.substr(0, i);
            string value = line.substr(i + 1);

            if (word == "continuousPlayback") {
                ui->checkBoxGameMusicEmuContinuousPlayback->setChecked(value == "true");
            }
        }

        ifs.close();
    }
}

void settingsWindow::loadSettingsHighlyExperimental() const {
    // read config from disk
    string filename = userPath.toStdString() + PLUGIN_CONFIGS_DIR "/" PLUGIN_highly_experimental_CONFIG_FILENAME;
    ifstream ifs(filename.c_str());
    bool useDefaults = false;

    if (ifs.fail()) {
        // the file could not be opened
        useDefaults = true;
    }

    // defaults
    ui->checkBoxHighlyExperimentalContinuousPlayback->setChecked(false);

    if (!useDefaults) {
        string line;

        while (getline(ifs, line)) {
            auto i = line.find_first_of('=');
            if (i == string::npos) continue;

            string word = line.substr(0, i);
            string value = line.substr(i + 1);

            if (word == "continuousPlayback") {
                ui->checkBoxHighlyExperimentalContinuousPlayback->setChecked(value == "true");
            }
        }

        ifs.close();
    }
}

void settingsWindow::loadSettingsHighlyQuixotic() const {
    // read config from disk
    string filename = userPath.toStdString() + PLUGIN_CONFIGS_DIR "/" PLUGIN_highly_quixotic_CONFIG_FILENAME;
    ifstream ifs(filename.c_str());
    bool useDefaults = false;

    if (ifs.fail()) {
        // the file could not be opened
        useDefaults = true;
    }

    // defaults
    ui->checkBoxHighlyQuixoticContinuousPlayback->setChecked(false);

    if (!useDefaults) {
        string line;

        while (getline(ifs, line)) {
            auto i = line.find_first_of('=');
            if (i == string::npos) continue;

            string word = line.substr(0, i);
            string value = line.substr(i + 1);

            if (word == "continuousPlayback") {
                ui->checkBoxHighlyQuixoticContinuousPlayback->setChecked(value == "true");
            }
        }

        ifs.close();
    }
}

void settingsWindow::loadSettingsHighlyTheoretical() const {
    // read config from disk
    string filename = userPath.toStdString() + PLUGIN_CONFIGS_DIR "/" PLUGIN_highly_theoretical_CONFIG_FILENAME;
    ifstream ifs(filename.c_str());
    bool useDefaults = false;

    if (ifs.fail()) {
        // the file could not be opened
        useDefaults = true;
    }

    // defaults
    ui->checkBoxHighlyTheoreticalContinuousPlayback->setChecked(false);

    if (!useDefaults) {
        string line;

        while (getline(ifs, line)) {
            auto i = line.find_first_of('=');
            if (i == string::npos) continue;

            string word = line.substr(0, i);
            string value = line.substr(i + 1);

            if (word == "continuousPlayback") {
                ui->checkBoxHighlyTheoreticalContinuousPlayback->setChecked(value == "true");
            }
        }

        ifs.close();
    }
}

void settingsWindow::loadSettingsHivelytracker() const {
    // read config from disk
    string filename = userPath.toStdString() + PLUGIN_CONFIGS_DIR "/" PLUGIN_hivelytracker_CONFIG_FILENAME;
    ifstream ifs(filename.c_str());
    bool useDefaults = false;

    if (ifs.fail()) {
        // the file could not be opened
        useDefaults = true;
    }

    // defaults
    int index = ui->comboBoxHivelyTrackerStereoSeparation->findData("2");
    ui->comboBoxHivelyTrackerStereoSeparation->setCurrentIndex(index);
    ui->checkBoxHivelyTrackerContinuousPlayback->setChecked(false);

    if (!useDefaults) {
        string line;

        while (getline(ifs, line)) {
            auto i = line.find_first_of('=');
            if (i == string::npos) continue;

            string word = line.substr(0, i);
            string value = line.substr(i + 1);

            if (word == "stereoSeparation") {
                int index = ui->comboBoxHivelyTrackerStereoSeparation->findData(value.c_str());
                ui->comboBoxHivelyTrackerStereoSeparation->setCurrentIndex(index);
            } else if (word == "continuousPlayback") {
                ui->checkBoxHivelyTrackerContinuousPlayback->setChecked(value == "true");
            }
        }

        ifs.close();
    }
}

void settingsWindow::loadSettingsJaytrax() const {
    // read config from disk
    string filename = userPath.toStdString() + PLUGIN_CONFIGS_DIR "/" PLUGIN_jaytrax_CONFIG_FILENAME;
    ifstream ifs(filename.c_str());
    bool useDefaults = false;

    if (ifs.fail()) {
        // the file could not be opened
        useDefaults = true;
    }

    // defaults
    ui->checkBoxJaytraxContinuousPlayback->setChecked(false);

    if (!useDefaults) {
        string line;

        while (getline(ifs, line)) {
            auto i = line.find_first_of('=');
            if (i == string::npos) continue;

            string word = line.substr(0, i);
            string value = line.substr(i + 1);

            if (word == "continuousPlayback") {
                ui->checkBoxJaytraxContinuousPlayback->setChecked(value == "true");
            }
        }

        ifs.close();
    }
}

void settingsWindow::loadSettingsKlystron() const {
    // read config from disk
    string filename = userPath.toStdString() + PLUGIN_CONFIGS_DIR "/" PLUGIN_klystron_CONFIG_FILENAME;
    ifstream ifs(filename.c_str());
    bool useDefaults = false;

    if (ifs.fail()) {
        // the file could not be opened
        useDefaults = true;
    }

    // defaults
    ui->sliderKlystronOversampling->setValue(4);
    ui->labelKlystronOversamplingValue->setText("4");
    ui->checkBoxKlystronContinuousPlayback->setChecked(false);

    if (!useDefaults) {
        string line;

        while (getline(ifs, line)) {
            auto i = line.find_first_of('=');
            if (i == string::npos) continue;

            string word = line.substr(0, i);
            string value = line.substr(i + 1);

            if (word == "oversampling") {
                ui->sliderKlystronOversampling->setValue(stoi(value));
            } else if (word == "continuousPlayback") {
                ui->checkBoxKlystronContinuousPlayback->setChecked(value == "true");
            }
        }

        ifs.close();
    }
}

void settingsWindow::loadSettingsLazyusf2() const {
    // read config from disk
    string filename = userPath.toStdString() + PLUGIN_CONFIGS_DIR "/" PLUGIN_lazyusf2_CONFIG_FILENAME;
    ifstream ifs(filename.c_str());
    bool useDefaults = false;

    if (ifs.fail()) {
        // the file could not be opened
        useDefaults = true;
    }

    // defaults
    ui->checkBoxLazyusf2ContinuousPlayback->setChecked(false);

    if (!useDefaults) {
        string line;

        while (getline(ifs, line)) {
            auto i = line.find_first_of('=');
            if (i == string::npos) continue;

            string word = line.substr(0, i);
            string value = line.substr(i + 1);

            if (word == "continuousPlayback") {
                ui->checkBoxLazyusf2ContinuousPlayback->setChecked(value == "true");
            }
        }

        ifs.close();
    }
}

void settingsWindow::loadSettingsLibkss() const {
    // read config from disk
    string filename = userPath.toStdString() + PLUGIN_CONFIGS_DIR "/" PLUGIN_libkss_CONFIG_FILENAME;
    ifstream ifs(filename.c_str());
    bool useDefaults = false;

    if (ifs.fail()) {
        // the file could not be opened
        useDefaults = true;
    }

    // defaults
    ui->checkBoxLibkssContinuousPlayback->setChecked(false);

    if (!useDefaults) {
        string line;

        while (getline(ifs, line)) {
            auto i = line.find_first_of('=');
            if (i == string::npos) continue;

            string word = line.substr(0, i);
            string value = line.substr(i + 1);

            if (word == "continuousPlayback") {
                ui->checkBoxLibkssContinuousPlayback->setChecked(value == "true");
            }
        }

        ifs.close();
    }
}

void settingsWindow::loadSettingsLibopenmpt() const {
    // read config from disk
    string filename = userPath.toStdString() + PLUGIN_CONFIGS_DIR "/" PLUGIN_libopenmpt_CONFIG_FILENAME;
    ifstream ifs(filename.c_str());
    bool useDefaults = false;

    if (ifs.fail()) {
        // the file could not be opened
        useDefaults = true;
    }

    // defaults
    ui->sliderLibopenmptStereoSeparation->setValue(100);
    ui->labelLibopenmptStereoSeparationValue->setText("50%");
    ui->checkBoxLibopenmptContinuousPlayback->setChecked(false);
    ui->checkBoxLibopenmptAmigaResampler->setChecked(true);
    int index = ui->comboBoxLibopenmptFilter->findData("auto");
    ui->comboBoxLibopenmptFilter->setCurrentIndex(index);
    int index2 = ui->comboBoxLibopenmptResampling->findData("0");
    ui->comboBoxLibopenmptResampling->setCurrentIndex(index2);
    int index3 = ui->comboBoxLibopenmptDither->findData("1");
    ui->comboBoxLibopenmptDither->setCurrentIndex(index3);

    if (!useDefaults) {
        string line;

        while (getline(ifs, line)) {
            auto i = line.find_first_of('=');
            if (i == string::npos) continue;

            string word = line.substr(0, i);
            string value = line.substr(i + 1);

            if (word == "stereoSeparation") {
                ui->sliderLibopenmptStereoSeparation->setValue(stoi(value));
            } else if (word == "continuousPlayback") {
                ui->checkBoxLibopenmptContinuousPlayback->setChecked(value == "true");
            } else if (word == "emulateAmigaFilter") {
                if (value == "true") {
                    ui->checkBoxLibopenmptAmigaResampler->setChecked(true);
                } else {
                    ui->checkBoxLibopenmptAmigaResampler->setChecked(false);
                }
            } else if (word == "interpolationFilter") {
                int index = ui->comboBoxLibopenmptResampling->findData(value.c_str());
                ui->comboBoxLibopenmptResampling->setCurrentIndex(index);
            } else if (word == "amigaFilter") {
                int index = ui->comboBoxLibopenmptFilter->findData(value.c_str());
                ui->comboBoxLibopenmptFilter->setCurrentIndex(index);
            } else if (word == "dither") {
                int index = ui->comboBoxLibopenmptDither->findData(value.c_str());
                ui->comboBoxLibopenmptDither->setCurrentIndex(index);
            }
        }

        ifs.close();
    }
}

void settingsWindow::loadSettingsLibsidplayfp() const {
    // read config from disk
    string filename = userPath.toStdString() + PLUGIN_CONFIGS_DIR "/" PLUGIN_libsidplayfp_CONFIG_FILENAME;
    ifstream ifs(filename.c_str());
    bool useDefaults = false;

    if (ifs.fail()) {
        // the file could not be opened
        useDefaults = true;
    }

    // hack, because "toggled" means changing value,
    // so just to be sure, set it to both values so
    // that on_checkBoxLibsidplayfpHvscFilesEnabled_toggled is called
    ui->checkBoxLibsidplayfpHvscFilesEnabled->setChecked(false);
    ui->checkBoxLibsidplayfpHvscFilesEnabled->setChecked(true);

    ui->checkBoxLibsidplayfpContinuousPlayback->setChecked(false);

    if (!useDefaults) {
        string line;

        while (getline(ifs, line)) {
            auto i = line.find_first_of('=');
            if (i == string::npos) continue;

            string word = line.substr(0, i);
            string value = line.substr(i + 1);

            if (word == "hvscFilesPath") {
                QString hvscFilesPathToLoad = value.c_str();

                if (hvscFilesPathToLoad.isEmpty()) {
                    hvscFilesPathToLoad = mainWindow->getBundledHvscFilesPath();
                }

                mainWindow->setHvscFilesPath(hvscFilesPathToLoad);
                setUiLineEditLibsidplayfpHvscFilesPath(hvscFilesPathToLoad);
            } else if (word == "hvscFilesEnabled") {
                if (value == "true") {
                    ui->checkBoxLibsidplayfpHvscFilesEnabled->setChecked(true);
                } else {
                    ui->checkBoxLibsidplayfpHvscFilesEnabled->setChecked(false);
                }
            } else if (word == "continuousPlayback") {
                ui->checkBoxLibsidplayfpContinuousPlayback->setChecked(value == "true");
            }
        }

        ifs.close();
    } else {
        mainWindow->setHvscFilesPath(mainWindow->getBundledHvscFilesPath());
        setUiLineEditLibsidplayfpHvscFilesPath(mainWindow->getBundledHvscFilesPath());
    }
}

void settingsWindow::loadSettingsLibvgm() const {
    // read config from disk
    string filename = userPath.toStdString() + PLUGIN_CONFIGS_DIR "/" PLUGIN_libvgm_CONFIG_FILENAME;
    ifstream ifs(filename.c_str());
    bool useDefaults = false;

    if (ifs.fail()) {
        // the file could not be opened
        useDefaults = true;
    }

    // defaults
    ui->checkBoxLibvgmContinuousPlayback->setChecked(false);

    if (!useDefaults) {
        string line;

        while (getline(ifs, line)) {
            auto i = line.find_first_of('=');
            if (i == string::npos) continue;

            string word = line.substr(0, i);
            string value = line.substr(i + 1);

            if (word == "continuousPlayback") {
                ui->checkBoxLibvgmContinuousPlayback->setChecked(value == "true");
            }
        }

        ifs.close();
    }
}

void settingsWindow::loadSettingsLibxmp() const {
    // read config from disk
    string filename = userPath.toStdString() + PLUGIN_CONFIGS_DIR "/" PLUGIN_libxmp_CONFIG_FILENAME;
    ifstream ifs(filename.c_str());
    bool useDefaults = false;

    if (ifs.fail()) {
        // the file could not be opened
        useDefaults = true;
    }

    // defaults
    ui->checkBoxLibxmpContinuousPlayback->setChecked(false);

    if (!useDefaults) {
        string line;

        while (getline(ifs, line)) {
            auto i = line.find_first_of('=');
            if (i == string::npos) continue;

            string word = line.substr(0, i);
            string value = line.substr(i + 1);

            if (word == "continuousPlayback") {
                ui->checkBoxLibxmpContinuousPlayback->setChecked(value == "true");
            }
        }

        ifs.close();
    }
}

void settingsWindow::loadSettingsMdxmini() const {
    // read config from disk
    string filename = userPath.toStdString() + PLUGIN_CONFIGS_DIR "/" PLUGIN_mdxmini_CONFIG_FILENAME;
    ifstream ifs(filename.c_str());
    bool useDefaults = false;

    if (ifs.fail()) {
        // the file could not be opened
        useDefaults = true;
    }

    // defaults
    ui->checkBoxMdxminiCustomPdxDir->setChecked(false);
    ui->lineEditMdxminiCustomPdxDirPath->setEnabled(false);
    ui->buttonMdxminiCustomPdxDirBrowse->setEnabled(false);
    ui->checkBoxMdxminiContinuousPlayback->setChecked(false);

    if (!useDefaults) {
        string line;

        while (getline(ifs, line)) {
            auto i = line.find_first_of('=');
            if (i == string::npos) continue;

            string word = line.substr(0, i);
            string value = line.substr(i + 1);

            if (word == "mdxminiCustomPdxDirEnabled") {
                if (value == "true") {
                    ui->checkBoxMdxminiCustomPdxDir->setChecked(true);
                } else {
                    ui->checkBoxMdxminiCustomPdxDir->setChecked(false);
                }
            } else if (word == "mdxminiCustomPdxDirPath") {
                ui->lineEditMdxminiCustomPdxDirPath->setText(value.c_str());
            } else if (word == "continuousPlayback") {
                ui->checkBoxMdxminiContinuousPlayback->setChecked(value == "true");
            }
        }

        ifs.close();
    }
}

void settingsWindow::loadSettingsUade() const {
    // read config from disk
    string filename = userPath.toStdString() + PLUGIN_CONFIGS_DIR "/" PLUGIN_uade_CONFIG_FILENAME;
    ifstream ifs(filename.c_str());
    bool useDefaults = false;

    if (ifs.fail()) {
        // the file could not be opened
        useDefaults = true;
    }

    // defaults
    ui->comboBoxUadeFreq->setCurrentIndex(ui->comboBoxUadeFreq->findData("48000"));
    ui->comboBoxUadeResampler->setCurrentIndex(ui->comboBoxUadeResampler->findData("sinc"));
    ui->checkBoxUadeFilterEmu->setChecked(true);
    ui->comboBoxUadeFilterEmuMode->setCurrentIndex(1);
    ui->comboBoxUadeLedFilter->setCurrentIndex(0);
    ui->sliderUadePanning->setValue(5);
    ui->labelUadePanningValue->setText("0.5");
    ui->sliderUadeSilenceTimeOut->setValue(5);
    ui->lineEditUadeSonglengthsPath->setText("/" PLUGIN_uade_SONGLENGTHS_FILENAME);
    ui->checkBoxUadeSongLengths->setChecked(true);
    ui->checkBoxUadeContinuousPlayback->setChecked(false);

    if (!useDefaults) {
        string line;

        while (getline(ifs, line)) {
            auto i = line.find_first_of('=');
            if (i == string::npos) continue;

            string word = line.substr(0, i);
            string value = line.substr(i + 1);

            if (word == "frequency") {
                int index = ui->comboBoxUadeFreq->findData(value.c_str());
                ui->comboBoxUadeFreq->setCurrentIndex(index);
            } else if (word == "resampler") {
                int index = ui->comboBoxUadeResampler->findData(value.c_str());
                ui->comboBoxUadeResampler->setCurrentIndex(index);
            } else if (word == "filterEmu") {
                if (value == "true") {
                    ui->checkBoxUadeFilterEmu->setChecked(true);
                } else {
                    ui->checkBoxUadeFilterEmu->setChecked(false);
                }
            } else if (word == "filterMode") {
                if (value == "a500") {
                    ui->comboBoxUadeFilterEmuMode->setCurrentIndex(0);
                } else {
                    ui->comboBoxUadeFilterEmuMode->setCurrentIndex(1);
                }
            } else if (word == "ledForced") {
                if (value == "auto") {
                    ui->comboBoxUadeLedFilter->setCurrentIndex(0);
                } else if (value == "on") {
                    ui->comboBoxUadeLedFilter->setCurrentIndex(1);
                } else {
                    ui->comboBoxUadeLedFilter->setCurrentIndex(2);
                }
            } else if (word == "panning") {
                ui->sliderUadePanning->setValue(stoi(value));
            } else if (word == "silenceTimeoutEnabled") {
                if (value == "true") {
                    ui->checkBoxUadeSilenceTimeout->setChecked(true);
                } else {
                    ui->checkBoxUadeSilenceTimeout->setChecked(false);
                }
            } else if (word == "silenceTimeout") {
                ui->sliderUadeSilenceTimeOut->setValue(stoi(value));
            } else if (word == "continuousPlayback") {
                ui->checkBoxUadeContinuousPlayback->setChecked(value == "true");
            } else if (word == "uadeSonglengthsEnabled") {
                if (value == "true") {
                    ui->checkBoxUadeSongLengths->setChecked(true);
                } else {
                    ui->checkBoxUadeSongLengths->setChecked(false);
                }
            } else if (word == "uadeSonglengthsPath") {
                if (value.empty()) {
                    ui->lineEditUadeSonglengthsPath->setText("/" PLUGIN_uade_SONGLENGTHS_FILENAME);
                } else {
                    ui->lineEditUadeSonglengthsPath->setText(value.c_str());
                }
            }
        }

        ifs.close();
    }
}

void settingsWindow::loadSettingsVgmstream() const {
    // read config from disk
    string filename = userPath.toStdString() + PLUGIN_CONFIGS_DIR "/" PLUGIN_vgmstream_CONFIG_FILENAME;
    ifstream ifs(filename.c_str());
    bool useDefaults = false;

    if (ifs.fail()) {
        // the file could not be opened
        useDefaults = true;
    }

    // defaults
    ui->checkBoxVgmstreamContinuousPlayback->setChecked(false);

    if (!useDefaults) {
        string line;

        while (getline(ifs, line)) {
            auto i = line.find_first_of('=');
            if (i == string::npos) continue;

            string word = line.substr(0, i);
            string value = line.substr(i + 1);

            if (word == "continuousPlayback") {
                ui->checkBoxVgmstreamContinuousPlayback->setChecked(value == "true");
            }
        }

        ifs.close();
    }
}

void settingsWindow::loadSettingsVio2sf() const {
    // read config from disk
    string filename = userPath.toStdString() + PLUGIN_CONFIGS_DIR "/" PLUGIN_vio2sf_CONFIG_FILENAME;
    ifstream ifs(filename.c_str());
    bool useDefaults = false;

    if (ifs.fail()) {
        // the file could not be opened
        useDefaults = true;
    }

    // defaults
    ui->checkBoxVio2sfContinuousPlayback->setChecked(false);

    if (!useDefaults) {
        string line;

        while (getline(ifs, line)) {
            auto i = line.find_first_of('=');
            if (i == string::npos) continue;

            string word = line.substr(0, i);
            string value = line.substr(i + 1);

            if (word == "continuousPlayback") {
                ui->checkBoxVio2sfContinuousPlayback->setChecked(value == "true");
            }
        }

        ifs.close();
    }
}

void settingsWindow::loadSettingsZxtune() const {
    // read config from disk
    string filename = userPath.toStdString() + PLUGIN_CONFIGS_DIR "/" PLUGIN_zxtune_CONFIG_FILENAME;
    ifstream ifs(filename.c_str());
    bool useDefaults = false;

    if (ifs.fail()) {
        // the file could not be opened
        useDefaults = true;
    }

    // defaults
    ui->checkBoxZxtuneContinuousPlayback->setChecked(false);

    if (!useDefaults) {
        string line;

        while (getline(ifs, line)) {
            auto i = line.find_first_of('=');
            if (i == string::npos) continue;

            string word = line.substr(0, i);
            string value = line.substr(i + 1);

            if (word == "continuousPlayback") {
                ui->checkBoxZxtuneContinuousPlayback->setChecked(value == "true");
            }
        }

        ifs.close();
    }
}

void settingsWindow::saveSettingsAdplug() const {
    // save config to disk
    const string filename = userPath.toStdString() + PLUGIN_CONFIGS_DIR "/" PLUGIN_adplug_CONFIG_FILENAME;
    ofstream ofs(filename.c_str());

    if (ofs.fail()) {
        // the file could not be opened
        return;
    }

    ofs << "emulator=" << ui->comboBoxAdPlugEmulator->currentData().toString().toStdString().c_str() << "\n";
    ofs << "frequency=" << ui->comboBoxAdPlugFreq->currentData().toString().toStdString().c_str() << "\n";
    ofs << "playback=" << ui->comboBoxAdPlugPlayback->currentData().toString().toStdString().c_str() << "\n";
    ofs << "continuousPlayback=" << (ui->checkBoxAdPlugContinuousPlayback->isChecked() ? "true" : "false") << "\n";
    ofs.close();
}

void settingsWindow::saveSettingsAsap() const {
    // save config to disk
    const string filename = userPath.toStdString() + PLUGIN_CONFIGS_DIR "/" PLUGIN_asap_CONFIG_FILENAME;
    ofstream ofs(filename.c_str());

    if (ofs.fail()) {
        // the file could not be opened
        return;
    }

    ofs << "continuousPlayback=" << (ui->checkBoxAsapContinuousPlayback->isChecked() ? "true" : "false")
            << "\n";
    ofs.close();
}

void settingsWindow::saveSettingsAtariAudio() const {
    // save config to disk
    const string filename = userPath.toStdString() + PLUGIN_CONFIGS_DIR "/" PLUGIN_atari_audio_CONFIG_FILENAME;
    ofstream ofs(filename.c_str());

    if (ofs.fail()) {
        // the file could not be opened
        return;
    }

    ofs << "defaultAudioChipClock=" << ui->comboBoxAtariAudioDefaultAudioChipClock->currentData().toString().
            toStdString().c_str() << "\n";
    ofs << "continuousPlayback=" << (ui->checkBoxAtariAudioContinuousPlayback->isChecked() ? "true" : "false") <<
            "\n";
    ofs.close();
}

void settingsWindow::saveSettingsFluidsynth() const {
    // save config to disk
    const string filename = userPath.toStdString() + PLUGIN_CONFIGS_DIR "/" PLUGIN_fluidsynth_CONFIG_FILENAME;
    ofstream ofs(filename.c_str());

    if (ofs.fail()) {
        // the file could not be opened
        return;
    }

    ofs << "continuousPlayback=" << (ui->checkBoxFluidsynthContinuousPlayback->isChecked() ? "true" : "false") << "\n";
    ofs.close();
}

void settingsWindow::saveSettingsFurnace() const {
    // save config to disk
    const string filename = userPath.toStdString() + PLUGIN_CONFIGS_DIR "/" PLUGIN_furnace_CONFIG_FILENAME;
    ofstream ofs(filename.c_str());

    if (ofs.fail()) {
        // the file could not be opened
        return;
    }

    ofs << "continuousPlayback=" << (ui->checkBoxFurnaceContinuousPlayback->isChecked() ? "true" : "false") << "\n";
    ofs.close();
}

void settingsWindow::saveSettingsGameMusicEmu() const {
    // save config to disk
    const string filename = userPath.toStdString() + PLUGIN_CONFIGS_DIR "/" PLUGIN_game_music_emu_CONFIG_FILENAME;
    ofstream ofs(filename.c_str());

    if (ofs.fail()) {
        // the file could not be opened
        return;
    }

    ofs << "continuousPlayback=" << (ui->checkBoxGameMusicEmuContinuousPlayback->isChecked() ? "true" : "false") <<
            "\n";
    ofs.close();
}

void settingsWindow::saveSettingsHighlyExperimental() const {
    // save config to disk
    const string filename = userPath.toStdString() + PLUGIN_CONFIGS_DIR "/" PLUGIN_highly_experimental_CONFIG_FILENAME;
    ofstream ofs(filename.c_str());

    if (ofs.fail()) {
        // the file could not be opened
        return;
    }

    ofs << "continuousPlayback=" << (ui->checkBoxHighlyExperimentalContinuousPlayback->isChecked() ? "true" : "false")
            << "\n";
    ofs.close();
}

void settingsWindow::saveSettingsHighlyQuixotic() const {
    // save config to disk
    const string filename = userPath.toStdString() + PLUGIN_CONFIGS_DIR "/" PLUGIN_highly_quixotic_CONFIG_FILENAME;
    ofstream ofs(filename.c_str());

    if (ofs.fail()) {
        // the file could not be opened
        return;
    }

    ofs << "continuousPlayback=" << (ui->checkBoxHighlyQuixoticContinuousPlayback->isChecked() ? "true" : "false")
            << "\n";
    ofs.close();
}

void settingsWindow::saveSettingsHighlyTheoretical() const {
    // save config to disk
    const string filename = userPath.toStdString() + PLUGIN_CONFIGS_DIR "/" PLUGIN_highly_theoretical_CONFIG_FILENAME;
    ofstream ofs(filename.c_str());

    if (ofs.fail()) {
        // the file could not be opened
        return;
    }

    ofs << "continuousPlayback=" << (ui->checkBoxHighlyTheoreticalContinuousPlayback->isChecked() ? "true" : "false")
            << "\n";
    ofs.close();
}

void settingsWindow::saveSettingsHivelytracker() const {
    // save config to disk
    const string filename = userPath.toStdString() + PLUGIN_CONFIGS_DIR "/" PLUGIN_hivelytracker_CONFIG_FILENAME;
    ofstream ofs(filename.c_str());

    if (ofs.fail()) {
        // the file could not be opened
        return;
    }

    ofs << "stereoSeparation=" << ui->comboBoxHivelyTrackerStereoSeparation->currentData().toString().toStdString().
            c_str() << "\n";
    ofs << "continuousPlayback=" << (ui->checkBoxHivelyTrackerContinuousPlayback->isChecked() ? "true" : "false") <<
            "\n";
    ofs.close();
}

void settingsWindow::saveSettingsJaytrax() const {
    // save config to disk
    const string filename = userPath.toStdString() + PLUGIN_CONFIGS_DIR "/" PLUGIN_jaytrax_CONFIG_FILENAME;
    ofstream ofs(filename.c_str());

    if (ofs.fail()) {
        // the file could not be opened
        return;
    }

    ofs << "continuousPlayback=" << (ui->checkBoxJaytraxContinuousPlayback->isChecked() ? "true" : "false") << "\n";
    ofs.close();
}

void settingsWindow::saveSettingsKlystron() const {
    // save config to disk
    const string filename = userPath.toStdString() + PLUGIN_CONFIGS_DIR "/" PLUGIN_klystron_CONFIG_FILENAME;
    ofstream ofs(filename.c_str());

    if (ofs.fail()) {
        // the file could not be opened
        return;
    }

    ofs << "oversampling=" << ui->sliderKlystronOversampling->value() << "\n";
    ofs << "continuousPlayback=" << (ui->checkBoxKlystronContinuousPlayback->isChecked() ? "true" : "false")
            << "\n";
    ofs.close();
}

void settingsWindow::saveSettingsLazyusf2() const {
    // save config to disk
    const string filename = userPath.toStdString() + PLUGIN_CONFIGS_DIR "/" PLUGIN_lazyusf2_CONFIG_FILENAME;
    ofstream ofs(filename.c_str());

    if (ofs.fail()) {
        // the file could not be opened
        return;
    }

    ofs << "continuousPlayback=" << (ui->checkBoxLazyusf2ContinuousPlayback->isChecked() ? "true" : "false")
            << "\n";
    ofs.close();
}

void settingsWindow::saveSettingsLibkss() const {
    // save config to disk
    const string filename = userPath.toStdString() + PLUGIN_CONFIGS_DIR "/" PLUGIN_libkss_CONFIG_FILENAME;
    ofstream ofs(filename.c_str());

    if (ofs.fail()) {
        // the file could not be opened
        return;
    }

    ofs << "continuousPlayback=" << (ui->checkBoxLibkssContinuousPlayback->isChecked() ? "true" : "false")
            << "\n";
    ofs.close();
}

void settingsWindow::saveSettingsLibopenmpt() const {
    // save config to disk
    const string filename = userPath.toStdString() + PLUGIN_CONFIGS_DIR "/" PLUGIN_libopenmpt_CONFIG_FILENAME;
    ofstream ofs(filename.c_str());

    if (ofs.fail()) {
        // the file could not be opened
        return;
    }

    ofs << "stereoSeparation=" << ui->sliderLibopenmptStereoSeparation->value() << "\n";
    ofs << "continuousPlayback=" << (ui->checkBoxLibopenmptContinuousPlayback->isChecked() ? "true" : "false") << "\n";
    ofs << "interpolationFilter=" << ui->comboBoxLibopenmptResampling->currentData().toString().toStdString().c_str() <<
            "\n";
    ofs << "amigaFilter=" << ui->comboBoxLibopenmptFilter->currentData().toString().toStdString().c_str() << "\n";
    ofs << "dither=" << ui->comboBoxLibopenmptDither->currentData().toString().toStdString().c_str() << "\n";
    ofs << "emulateAmigaFilter=" << (ui->checkBoxLibopenmptAmigaResampler->isChecked() ? "true" : "false") << "\n";
    ofs.close();
}

void settingsWindow::saveSettingsLibsidplayfp() const {
    // save config to disk
    const string filename = userPath.toStdString() + PLUGIN_CONFIGS_DIR "/" PLUGIN_libsidplayfp_CONFIG_FILENAME;
    ofstream ofs(filename.c_str());

    if (ofs.fail()) {
        // the file could not be opened
        return;
    }

    ofs << "continuousPlayback=" << (ui->checkBoxLibsidplayfpContinuousPlayback->isChecked() ? "true" : "false") <<
            "\n";
    ofs << "hvscFilesEnabled=" << (ui->checkBoxLibsidplayfpHvscFilesEnabled->isChecked() ? "true" : "false") << "\n";

    QString hvscFilesPathToSave = ui->lineEditLibsidplayfpHvscFilesPath->text();

    if (hvscFilesPathToSave.isEmpty()) {
        hvscFilesPathToSave = mainWindow->getBundledHvscFilesPath();
    }

    ofs << "hvscFilesPath=" << hvscFilesPathToSave.toStdString().c_str() << "\n";

    mainWindow->setHvscFilesPath(hvscFilesPathToSave);

    ofs.close();
}

void settingsWindow::saveSettingsLibvgm() const {
    // save config to disk
    const string filename = userPath.toStdString() + PLUGIN_CONFIGS_DIR "/" PLUGIN_libvgm_CONFIG_FILENAME;
    ofstream ofs(filename.c_str());

    if (ofs.fail()) {
        // the file could not be opened
        return;
    }

    ofs << "continuousPlayback=" << (ui->checkBoxLibvgmContinuousPlayback->isChecked() ? "true" : "false") << "\n";
    ofs.close();
}

void settingsWindow::saveSettingsLibxmp() const {
    // save config to disk
    const string filename = userPath.toStdString() + PLUGIN_CONFIGS_DIR "/" PLUGIN_libxmp_CONFIG_FILENAME;
    ofstream ofs(filename.c_str());

    if (ofs.fail()) {
        // the file could not be opened
        return;
    }

    ofs << "continuousPlayback=" << (ui->checkBoxLibxmpContinuousPlayback->isChecked() ? "true" : "false") << "\n";
    ofs.close();
}

void settingsWindow::saveSettingsMdxmini() const {
    // save config to disk
    const string filename = userPath.toStdString() + PLUGIN_CONFIGS_DIR "/" PLUGIN_mdxmini_CONFIG_FILENAME;
    ofstream ofs(filename.c_str());

    if (ofs.fail()) {
        // the file could not be opened
        return;
    }

    ofs << "mdxminiCustomPdxDirEnabled=" << (ui->checkBoxMdxminiCustomPdxDir->isChecked() ? "true" : "false") << "\n";
    ofs << "mdxminiCustomPdxDirPath=" << ui->lineEditMdxminiCustomPdxDirPath->text().toStdString().c_str() << "\n";
    ofs << "continuousPlayback=" << (ui->checkBoxMdxminiContinuousPlayback->isChecked() ? "true" : "false") << "\n";
    ofs.close();
}

void settingsWindow::saveSettingsUade() const {
    // save config to disk
    const string filename = userPath.toStdString() + PLUGIN_CONFIGS_DIR "/" PLUGIN_uade_CONFIG_FILENAME;
    ofstream ofs(filename.c_str());

    if (ofs.fail()) {
        // the file could not be opened
        return;
    }

    QString filterMode;

    if (ui->comboBoxUadeFilterEmuMode->currentIndex() == 0) {
        filterMode = "a500";
    } else {
        filterMode = "a1200";
    }

    QString ledFilter;

    if (ui->comboBoxUadeLedFilter->currentIndex() == 0) {
        ledFilter = "auto";
    } else if (ui->comboBoxUadeLedFilter->currentIndex() == 1) {
        ledFilter = "on";
    } else {
        ledFilter = "off";
    }

    ofs << "frequency=" << ui->comboBoxUadeFreq->currentData().toString().toStdString().c_str() << "\n";
    ofs << "resampler=" << ui->comboBoxUadeResampler->currentData().toString().toStdString().c_str() << "\n";
    ofs << "filterEmu=" << (ui->checkBoxUadeFilterEmu->isChecked() ? "true" : "false") << "\n";
    ofs << "filterMode=" << filterMode.toStdString().c_str() << "\n";
    ofs << "ledForced=" << ledFilter.toStdString().c_str() << "\n";
    ofs << "panning=" << ui->sliderUadePanning->value() << "\n";
    ofs << "silenceTimeout=" << ui->sliderUadeSilenceTimeOut->value() << "\n";
    ofs << "silenceTimeoutEnabled=" << (ui->checkBoxUadeSilenceTimeout->isChecked() ? "true" : "false") << "\n";
    ofs << "continuousPlayback=" << (ui->checkBoxUadeContinuousPlayback->isChecked() ? "true" : "false") << "\n";
    ofs << "uadeSonglengthsEnabled=" << (ui->checkBoxUadeSongLengths->isChecked() ? "true" : "false") << "\n";
    ofs << "uadeSonglengthsPath=" << ui->lineEditUadeSonglengthsPath->text().toStdString().c_str() << "\n";
    ofs.close();
}

void settingsWindow::saveSettingsVgmstream() const {
    // save config to disk
    const string filename = userPath.toStdString() + PLUGIN_CONFIGS_DIR "/" PLUGIN_vgmstream_CONFIG_FILENAME;
    ofstream ofs(filename.c_str());

    if (ofs.fail()) {
        // the file could not be opened
        return;
    }

    ofs << "continuousPlayback=" << (ui->checkBoxVgmstreamContinuousPlayback->isChecked() ? "true" : "false") << "\n";
    ofs.close();
}

void settingsWindow::saveSettingsVio2sf() const {
    // save config to disk
    const string filename = userPath.toStdString() + PLUGIN_CONFIGS_DIR "/" PLUGIN_vio2sf_CONFIG_FILENAME;
    ofstream ofs(filename.c_str());

    if (ofs.fail()) {
        // the file could not be opened
        return;
    }

    ofs << "continuousPlayback=" << (ui->checkBoxVio2sfContinuousPlayback->isChecked() ? "true" : "false")
            << "\n";
    ofs.close();
}

void settingsWindow::saveSettingsZxtune() const {
    // save config to disk
    const string filename = userPath.toStdString() + PLUGIN_CONFIGS_DIR "/" PLUGIN_zxtune_CONFIG_FILENAME;
    ofstream ofs(filename.c_str());

    if (ofs.fail()) {
        // the file could not be opened
        return;
    }

    ofs << "continuousPlayback=" << (ui->checkBoxZxtuneContinuousPlayback->isChecked() ? "true" : "false")
            << "\n";
    ofs.close();
}

void settingsWindow::on_tableWidgetPlugins_itemClicked(QTableWidgetItem *item) const {
    if (const auto selectedPlugin = ui->tableWidgetPlugins->item(item->row(), 0)->text();
        selectedPlugin == PLUGIN_adplug_NAME) {
        ui->groupBoxAdplug->setHidden(false);
        ui->groupBoxAsap->setHidden(true);
        ui->groupBoxAtariAudio->setHidden(true);
        ui->groupBoxFluidsynth->setHidden(true);
        ui->groupBoxFurnace->setHidden(true);
        ui->groupBoxGameMusicEmu->setHidden(true);
        ui->groupBoxHighlyExperimental->setHidden(true);
        ui->groupBoxHighlyQuixotic->setHidden(true);
        ui->groupBoxHighlyTheoretical->setHidden(true);
        ui->groupBoxHivelytracker->setHidden(true);
        ui->groupBoxJaytrax->setHidden(true);
        ui->groupBoxKlystron->setHidden(true);
        ui->groupBoxLazyusf2->setHidden(true);
        ui->groupBoxLibkss->setHidden(true);
        ui->groupBoxLibopenmpt->setHidden(true);
        ui->groupBoxLibsidplayfp->setHidden(true);
        ui->groupBoxLibvgm->setHidden(true);
        ui->groupBoxLibxmp->setHidden(true);
        ui->groupBoxMdxmini->setHidden(true);
        ui->groupBoxUade->setHidden(true);
        ui->groupBoxVgmstream->setHidden(true);
        ui->groupBoxVio2sf->setHidden(true);
        ui->groupBoxZxtune->setHidden(true);
    } else if (selectedPlugin == PLUGIN_asap_NAME) {
        ui->groupBoxAdplug->setHidden(true);
        ui->groupBoxAsap->setHidden(false);
        ui->groupBoxAtariAudio->setHidden(true);
        ui->groupBoxFluidsynth->setHidden(true);
        ui->groupBoxFurnace->setHidden(true);
        ui->groupBoxGameMusicEmu->setHidden(true);
        ui->groupBoxHighlyExperimental->setHidden(true);
        ui->groupBoxHighlyQuixotic->setHidden(true);
        ui->groupBoxHighlyTheoretical->setHidden(true);
        ui->groupBoxHivelytracker->setHidden(true);
        ui->groupBoxJaytrax->setHidden(true);
        ui->groupBoxKlystron->setHidden(true);
        ui->groupBoxLazyusf2->setHidden(true);
        ui->groupBoxLibkss->setHidden(true);
        ui->groupBoxLibopenmpt->setHidden(true);
        ui->groupBoxLibsidplayfp->setHidden(true);
        ui->groupBoxLibvgm->setHidden(true);
        ui->groupBoxLibxmp->setHidden(true);
        ui->groupBoxMdxmini->setHidden(true);
        ui->groupBoxUade->setHidden(true);
        ui->groupBoxVgmstream->setHidden(true);
        ui->groupBoxVio2sf->setHidden(true);
        ui->groupBoxZxtune->setHidden(true);
    } else if (selectedPlugin == PLUGIN_atari_audio_NAME) {
        ui->groupBoxAdplug->setHidden(true);
        ui->groupBoxAsap->setHidden(true);
        ui->groupBoxAtariAudio->setHidden(false);
        ui->groupBoxFluidsynth->setHidden(true);
        ui->groupBoxFurnace->setHidden(true);
        ui->groupBoxGameMusicEmu->setHidden(true);
        ui->groupBoxHighlyExperimental->setHidden(true);
        ui->groupBoxHighlyQuixotic->setHidden(true);
        ui->groupBoxHighlyTheoretical->setHidden(true);
        ui->groupBoxHivelytracker->setHidden(true);
        ui->groupBoxJaytrax->setHidden(true);
        ui->groupBoxKlystron->setHidden(true);
        ui->groupBoxLazyusf2->setHidden(true);
        ui->groupBoxLibkss->setHidden(true);
        ui->groupBoxLibopenmpt->setHidden(true);
        ui->groupBoxLibsidplayfp->setHidden(true);
        ui->groupBoxLibvgm->setHidden(true);
        ui->groupBoxLibxmp->setHidden(true);
        ui->groupBoxMdxmini->setHidden(true);
        ui->groupBoxUade->setHidden(true);
        ui->groupBoxVgmstream->setHidden(true);
        ui->groupBoxVio2sf->setHidden(true);
        ui->groupBoxZxtune->setHidden(true);
    } else if (selectedPlugin == PLUGIN_fluidsynth_NAME) {
        ui->groupBoxAdplug->setHidden(true);
        ui->groupBoxAsap->setHidden(true);
        ui->groupBoxAtariAudio->setHidden(true);
        ui->groupBoxFluidsynth->setHidden(false);
        ui->groupBoxFurnace->setHidden(true);
        ui->groupBoxGameMusicEmu->setHidden(true);
        ui->groupBoxHighlyExperimental->setHidden(true);
        ui->groupBoxHighlyQuixotic->setHidden(true);
        ui->groupBoxHighlyTheoretical->setHidden(true);
        ui->groupBoxHivelytracker->setHidden(true);
        ui->groupBoxJaytrax->setHidden(true);
        ui->groupBoxKlystron->setHidden(true);
        ui->groupBoxLazyusf2->setHidden(true);
        ui->groupBoxLibkss->setHidden(true);
        ui->groupBoxLibopenmpt->setHidden(true);
        ui->groupBoxLibsidplayfp->setHidden(true);
        ui->groupBoxLibvgm->setHidden(true);
        ui->groupBoxLibxmp->setHidden(true);
        ui->groupBoxMdxmini->setHidden(true);
        ui->groupBoxUade->setHidden(true);
        ui->groupBoxVgmstream->setHidden(true);
        ui->groupBoxVio2sf->setHidden(true);
        ui->groupBoxZxtune->setHidden(true);
    } else if (selectedPlugin == PLUGIN_furnace_NAME) {
        ui->groupBoxAdplug->setHidden(true);
        ui->groupBoxAsap->setHidden(true);
        ui->groupBoxAtariAudio->setHidden(true);
        ui->groupBoxFluidsynth->setHidden(true);
        ui->groupBoxFurnace->setHidden(false);
        ui->groupBoxGameMusicEmu->setHidden(true);
        ui->groupBoxHighlyExperimental->setHidden(true);
        ui->groupBoxHighlyQuixotic->setHidden(true);
        ui->groupBoxHighlyTheoretical->setHidden(true);
        ui->groupBoxHivelytracker->setHidden(true);
        ui->groupBoxJaytrax->setHidden(true);
        ui->groupBoxKlystron->setHidden(true);
        ui->groupBoxLazyusf2->setHidden(true);
        ui->groupBoxLibkss->setHidden(true);
        ui->groupBoxLibopenmpt->setHidden(true);
        ui->groupBoxLibsidplayfp->setHidden(true);
        ui->groupBoxLibvgm->setHidden(true);
        ui->groupBoxLibxmp->setHidden(true);
        ui->groupBoxMdxmini->setHidden(true);
        ui->groupBoxUade->setHidden(true);
        ui->groupBoxVgmstream->setHidden(true);
        ui->groupBoxVio2sf->setHidden(true);
        ui->groupBoxZxtune->setHidden(true);
    } else if (selectedPlugin == PLUGIN_game_music_emu_NAME) {
        ui->groupBoxAdplug->setHidden(true);
        ui->groupBoxAsap->setHidden(true);
        ui->groupBoxAtariAudio->setHidden(true);
        ui->groupBoxFluidsynth->setHidden(true);
        ui->groupBoxFurnace->setHidden(true);
        ui->groupBoxGameMusicEmu->setHidden(false);
        ui->groupBoxHighlyExperimental->setHidden(true);
        ui->groupBoxHighlyQuixotic->setHidden(true);
        ui->groupBoxHighlyTheoretical->setHidden(true);
        ui->groupBoxHivelytracker->setHidden(true);
        ui->groupBoxJaytrax->setHidden(true);
        ui->groupBoxKlystron->setHidden(true);
        ui->groupBoxLazyusf2->setHidden(true);
        ui->groupBoxLibkss->setHidden(true);
        ui->groupBoxLibopenmpt->setHidden(true);
        ui->groupBoxLibsidplayfp->setHidden(true);
        ui->groupBoxLibvgm->setHidden(true);
        ui->groupBoxLibxmp->setHidden(true);
        ui->groupBoxMdxmini->setHidden(true);
        ui->groupBoxUade->setHidden(true);
        ui->groupBoxVgmstream->setHidden(true);
        ui->groupBoxVio2sf->setHidden(true);
        ui->groupBoxZxtune->setHidden(true);
    } else if (selectedPlugin == PLUGIN_highly_experimental_NAME) {
        ui->groupBoxAdplug->setHidden(true);
        ui->groupBoxAsap->setHidden(true);
        ui->groupBoxAtariAudio->setHidden(true);
        ui->groupBoxFluidsynth->setHidden(true);
        ui->groupBoxFurnace->setHidden(true);
        ui->groupBoxGameMusicEmu->setHidden(true);
        ui->groupBoxHighlyExperimental->setHidden(false);
        ui->groupBoxHighlyQuixotic->setHidden(true);
        ui->groupBoxHighlyTheoretical->setHidden(true);
        ui->groupBoxHivelytracker->setHidden(true);
        ui->groupBoxJaytrax->setHidden(true);
        ui->groupBoxKlystron->setHidden(true);
        ui->groupBoxLazyusf2->setHidden(true);
        ui->groupBoxLibkss->setHidden(true);
        ui->groupBoxLibopenmpt->setHidden(true);
        ui->groupBoxLibsidplayfp->setHidden(true);
        ui->groupBoxLibvgm->setHidden(true);
        ui->groupBoxLibxmp->setHidden(true);
        ui->groupBoxMdxmini->setHidden(true);
        ui->groupBoxUade->setHidden(true);
        ui->groupBoxVgmstream->setHidden(true);
        ui->groupBoxVio2sf->setHidden(true);
        ui->groupBoxZxtune->setHidden(true);
    } else if (selectedPlugin == PLUGIN_highly_quixotic_NAME) {
        ui->groupBoxAdplug->setHidden(true);
        ui->groupBoxAsap->setHidden(true);
        ui->groupBoxAtariAudio->setHidden(true);
        ui->groupBoxFluidsynth->setHidden(true);
        ui->groupBoxFurnace->setHidden(true);
        ui->groupBoxGameMusicEmu->setHidden(true);
        ui->groupBoxHighlyExperimental->setHidden(true);
        ui->groupBoxHighlyQuixotic->setHidden(false);
        ui->groupBoxHighlyTheoretical->setHidden(true);
        ui->groupBoxHivelytracker->setHidden(true);
        ui->groupBoxJaytrax->setHidden(true);
        ui->groupBoxKlystron->setHidden(true);
        ui->groupBoxLazyusf2->setHidden(true);
        ui->groupBoxLibkss->setHidden(true);
        ui->groupBoxLibopenmpt->setHidden(true);
        ui->groupBoxLibsidplayfp->setHidden(true);
        ui->groupBoxLibvgm->setHidden(true);
        ui->groupBoxLibxmp->setHidden(true);
        ui->groupBoxMdxmini->setHidden(true);
        ui->groupBoxUade->setHidden(true);
        ui->groupBoxVgmstream->setHidden(true);
        ui->groupBoxVio2sf->setHidden(true);
        ui->groupBoxZxtune->setHidden(true);
    } else if (selectedPlugin == PLUGIN_highly_theoretical_NAME) {
        ui->groupBoxAdplug->setHidden(true);
        ui->groupBoxAsap->setHidden(true);
        ui->groupBoxAtariAudio->setHidden(true);
        ui->groupBoxFluidsynth->setHidden(true);
        ui->groupBoxFurnace->setHidden(true);
        ui->groupBoxGameMusicEmu->setHidden(true);
        ui->groupBoxHighlyExperimental->setHidden(true);
        ui->groupBoxHighlyQuixotic->setHidden(true);
        ui->groupBoxHighlyTheoretical->setHidden(false);
        ui->groupBoxHivelytracker->setHidden(true);
        ui->groupBoxJaytrax->setHidden(true);
        ui->groupBoxKlystron->setHidden(true);
        ui->groupBoxLazyusf2->setHidden(true);
        ui->groupBoxLibkss->setHidden(true);
        ui->groupBoxLibopenmpt->setHidden(true);
        ui->groupBoxLibsidplayfp->setHidden(true);
        ui->groupBoxLibvgm->setHidden(true);
        ui->groupBoxLibxmp->setHidden(true);
        ui->groupBoxMdxmini->setHidden(true);
        ui->groupBoxUade->setHidden(true);
        ui->groupBoxVgmstream->setHidden(true);
        ui->groupBoxVio2sf->setHidden(true);
        ui->groupBoxZxtune->setHidden(true);
    } else if (selectedPlugin == PLUGIN_hivelytracker_NAME) {
        ui->groupBoxAdplug->setHidden(true);
        ui->groupBoxAsap->setHidden(true);
        ui->groupBoxAtariAudio->setHidden(true);
        ui->groupBoxFluidsynth->setHidden(true);
        ui->groupBoxFurnace->setHidden(true);
        ui->groupBoxGameMusicEmu->setHidden(true);
        ui->groupBoxHighlyExperimental->setHidden(true);
        ui->groupBoxHighlyQuixotic->setHidden(true);
        ui->groupBoxHighlyTheoretical->setHidden(true);
        ui->groupBoxHivelytracker->setHidden(false);
        ui->groupBoxJaytrax->setHidden(true);
        ui->groupBoxKlystron->setHidden(true);
        ui->groupBoxLazyusf2->setHidden(true);
        ui->groupBoxLibkss->setHidden(true);
        ui->groupBoxLibopenmpt->setHidden(true);
        ui->groupBoxLibsidplayfp->setHidden(true);
        ui->groupBoxLibvgm->setHidden(true);
        ui->groupBoxLibxmp->setHidden(true);
        ui->groupBoxMdxmini->setHidden(true);
        ui->groupBoxUade->setHidden(true);
        ui->groupBoxVgmstream->setHidden(true);
        ui->groupBoxVio2sf->setHidden(true);
        ui->groupBoxZxtune->setHidden(true);
    } else if (selectedPlugin == PLUGIN_jaytrax_NAME) {
        ui->groupBoxAdplug->setHidden(true);
        ui->groupBoxAsap->setHidden(true);
        ui->groupBoxAtariAudio->setHidden(true);
        ui->groupBoxFluidsynth->setHidden(true);
        ui->groupBoxFurnace->setHidden(true);
        ui->groupBoxGameMusicEmu->setHidden(true);
        ui->groupBoxHighlyExperimental->setHidden(true);
        ui->groupBoxHighlyQuixotic->setHidden(true);
        ui->groupBoxHighlyTheoretical->setHidden(true);
        ui->groupBoxHivelytracker->setHidden(true);
        ui->groupBoxJaytrax->setHidden(false);
        ui->groupBoxKlystron->setHidden(true);
        ui->groupBoxLazyusf2->setHidden(true);
        ui->groupBoxLibkss->setHidden(true);
        ui->groupBoxLibopenmpt->setHidden(true);
        ui->groupBoxLibsidplayfp->setHidden(true);
        ui->groupBoxLibvgm->setHidden(true);
        ui->groupBoxLibxmp->setHidden(true);
        ui->groupBoxMdxmini->setHidden(true);
        ui->groupBoxUade->setHidden(true);
        ui->groupBoxVgmstream->setHidden(true);
        ui->groupBoxVio2sf->setHidden(true);
        ui->groupBoxZxtune->setHidden(true);
    } else if (selectedPlugin == PLUGIN_klystron_NAME) {
        ui->groupBoxAdplug->setHidden(true);
        ui->groupBoxAsap->setHidden(true);
        ui->groupBoxAtariAudio->setHidden(true);
        ui->groupBoxFluidsynth->setHidden(true);
        ui->groupBoxFurnace->setHidden(true);
        ui->groupBoxGameMusicEmu->setHidden(true);
        ui->groupBoxHighlyExperimental->setHidden(true);
        ui->groupBoxHighlyQuixotic->setHidden(true);
        ui->groupBoxHighlyTheoretical->setHidden(true);
        ui->groupBoxHivelytracker->setHidden(true);
        ui->groupBoxJaytrax->setHidden(true);
        ui->groupBoxKlystron->setHidden(false);
        ui->groupBoxLazyusf2->setHidden(true);
        ui->groupBoxLibkss->setHidden(true);
        ui->groupBoxLibopenmpt->setHidden(true);
        ui->groupBoxLibsidplayfp->setHidden(true);
        ui->groupBoxLibvgm->setHidden(true);
        ui->groupBoxLibxmp->setHidden(true);
        ui->groupBoxMdxmini->setHidden(true);
        ui->groupBoxUade->setHidden(true);
        ui->groupBoxVgmstream->setHidden(true);
        ui->groupBoxVio2sf->setHidden(true);
        ui->groupBoxZxtune->setHidden(true);
    } else if (selectedPlugin == PLUGIN_lazyusf2_NAME) {
        ui->groupBoxAdplug->setHidden(true);
        ui->groupBoxAsap->setHidden(true);
        ui->groupBoxAtariAudio->setHidden(true);
        ui->groupBoxFluidsynth->setHidden(true);
        ui->groupBoxFurnace->setHidden(true);
        ui->groupBoxGameMusicEmu->setHidden(true);
        ui->groupBoxHighlyExperimental->setHidden(true);
        ui->groupBoxHighlyQuixotic->setHidden(true);
        ui->groupBoxHighlyTheoretical->setHidden(true);
        ui->groupBoxHivelytracker->setHidden(true);
        ui->groupBoxJaytrax->setHidden(true);
        ui->groupBoxKlystron->setHidden(true);
        ui->groupBoxLazyusf2->setHidden(false);
        ui->groupBoxLibkss->setHidden(true);
        ui->groupBoxLibopenmpt->setHidden(true);
        ui->groupBoxLibsidplayfp->setHidden(true);
        ui->groupBoxLibvgm->setHidden(true);
        ui->groupBoxLibxmp->setHidden(true);
        ui->groupBoxMdxmini->setHidden(true);
        ui->groupBoxUade->setHidden(true);
        ui->groupBoxVgmstream->setHidden(true);
        ui->groupBoxVio2sf->setHidden(true);
        ui->groupBoxZxtune->setHidden(true);
    } else if (selectedPlugin == PLUGIN_libkss_NAME) {
        ui->groupBoxAdplug->setHidden(true);
        ui->groupBoxAsap->setHidden(true);
        ui->groupBoxAtariAudio->setHidden(true);
        ui->groupBoxFluidsynth->setHidden(true);
        ui->groupBoxFurnace->setHidden(true);
        ui->groupBoxGameMusicEmu->setHidden(true);
        ui->groupBoxHighlyExperimental->setHidden(true);
        ui->groupBoxHighlyQuixotic->setHidden(true);
        ui->groupBoxHighlyTheoretical->setHidden(true);
        ui->groupBoxHivelytracker->setHidden(true);
        ui->groupBoxJaytrax->setHidden(true);
        ui->groupBoxKlystron->setHidden(true);
        ui->groupBoxLazyusf2->setHidden(true);
        ui->groupBoxLibkss->setHidden(false);
        ui->groupBoxLibopenmpt->setHidden(true);
        ui->groupBoxLibsidplayfp->setHidden(true);
        ui->groupBoxLibvgm->setHidden(true);
        ui->groupBoxLibxmp->setHidden(true);
        ui->groupBoxMdxmini->setHidden(true);
        ui->groupBoxUade->setHidden(true);
        ui->groupBoxVgmstream->setHidden(true);
        ui->groupBoxVio2sf->setHidden(true);
        ui->groupBoxZxtune->setHidden(true);
    } else if (selectedPlugin == PLUGIN_libopenmpt_NAME) {
        ui->groupBoxAdplug->setHidden(true);
        ui->groupBoxAsap->setHidden(true);
        ui->groupBoxAtariAudio->setHidden(true);
        ui->groupBoxFluidsynth->setHidden(true);
        ui->groupBoxFurnace->setHidden(true);
        ui->groupBoxGameMusicEmu->setHidden(true);
        ui->groupBoxHighlyExperimental->setHidden(true);
        ui->groupBoxHighlyQuixotic->setHidden(true);
        ui->groupBoxHighlyTheoretical->setHidden(true);
        ui->groupBoxHivelytracker->setHidden(true);
        ui->groupBoxJaytrax->setHidden(true);
        ui->groupBoxKlystron->setHidden(true);
        ui->groupBoxLazyusf2->setHidden(true);
        ui->groupBoxLibkss->setHidden(true);
        ui->groupBoxLibopenmpt->setHidden(false);
        ui->groupBoxLibsidplayfp->setHidden(true);
        ui->groupBoxLibvgm->setHidden(true);
        ui->groupBoxLibxmp->setHidden(true);
        ui->groupBoxMdxmini->setHidden(true);
        ui->groupBoxUade->setHidden(true);
        ui->groupBoxVgmstream->setHidden(true);
        ui->groupBoxVio2sf->setHidden(true);
        ui->groupBoxZxtune->setHidden(true);
    } else if (selectedPlugin == PLUGIN_libsidplayfp_NAME) {
        ui->groupBoxAdplug->setHidden(true);
        ui->groupBoxAsap->setHidden(true);
        ui->groupBoxAtariAudio->setHidden(true);
        ui->groupBoxFluidsynth->setHidden(true);
        ui->groupBoxFurnace->setHidden(true);
        ui->groupBoxGameMusicEmu->setHidden(true);
        ui->groupBoxHighlyExperimental->setHidden(true);
        ui->groupBoxHighlyQuixotic->setHidden(true);
        ui->groupBoxHighlyTheoretical->setHidden(true);
        ui->groupBoxHivelytracker->setHidden(true);
        ui->groupBoxJaytrax->setHidden(true);
        ui->groupBoxKlystron->setHidden(true);
        ui->groupBoxLazyusf2->setHidden(true);
        ui->groupBoxLibkss->setHidden(true);
        ui->groupBoxLibopenmpt->setHidden(true);
        ui->groupBoxLibsidplayfp->setHidden(false);
        ui->groupBoxLibvgm->setHidden(true);
        ui->groupBoxLibxmp->setHidden(true);
        ui->groupBoxMdxmini->setHidden(true);
        ui->groupBoxUade->setHidden(true);
        ui->groupBoxVgmstream->setHidden(true);
        ui->groupBoxVio2sf->setHidden(true);
        ui->groupBoxZxtune->setHidden(true);
    } else if (selectedPlugin == PLUGIN_libvgm_NAME) {
        ui->groupBoxAdplug->setHidden(true);
        ui->groupBoxAsap->setHidden(true);
        ui->groupBoxAtariAudio->setHidden(true);
        ui->groupBoxFluidsynth->setHidden(true);
        ui->groupBoxFurnace->setHidden(true);
        ui->groupBoxGameMusicEmu->setHidden(true);
        ui->groupBoxHighlyExperimental->setHidden(true);
        ui->groupBoxHighlyQuixotic->setHidden(true);
        ui->groupBoxHighlyTheoretical->setHidden(true);
        ui->groupBoxHivelytracker->setHidden(true);
        ui->groupBoxJaytrax->setHidden(true);
        ui->groupBoxKlystron->setHidden(true);
        ui->groupBoxLazyusf2->setHidden(true);
        ui->groupBoxLibkss->setHidden(true);
        ui->groupBoxLibopenmpt->setHidden(true);
        ui->groupBoxLibsidplayfp->setHidden(true);
        ui->groupBoxLibvgm->setHidden(false);
        ui->groupBoxLibxmp->setHidden(true);
        ui->groupBoxMdxmini->setHidden(true);
        ui->groupBoxUade->setHidden(true);
        ui->groupBoxVgmstream->setHidden(true);
        ui->groupBoxVio2sf->setHidden(true);
        ui->groupBoxZxtune->setHidden(true);
    } else if (selectedPlugin == PLUGIN_libxmp_NAME) {
        ui->groupBoxAdplug->setHidden(true);
        ui->groupBoxAsap->setHidden(true);
        ui->groupBoxAtariAudio->setHidden(true);
        ui->groupBoxFluidsynth->setHidden(true);
        ui->groupBoxFurnace->setHidden(true);
        ui->groupBoxGameMusicEmu->setHidden(true);
        ui->groupBoxHighlyExperimental->setHidden(true);
        ui->groupBoxHighlyQuixotic->setHidden(true);
        ui->groupBoxHighlyTheoretical->setHidden(true);
        ui->groupBoxHivelytracker->setHidden(true);
        ui->groupBoxJaytrax->setHidden(true);
        ui->groupBoxKlystron->setHidden(true);
        ui->groupBoxLazyusf2->setHidden(true);
        ui->groupBoxLibkss->setHidden(true);
        ui->groupBoxLibopenmpt->setHidden(true);
        ui->groupBoxLibsidplayfp->setHidden(true);
        ui->groupBoxLibvgm->setHidden(true);
        ui->groupBoxLibxmp->setHidden(false);
        ui->groupBoxMdxmini->setHidden(true);
        ui->groupBoxUade->setHidden(true);
        ui->groupBoxVgmstream->setHidden(true);
        ui->groupBoxVio2sf->setHidden(true);
        ui->groupBoxZxtune->setHidden(true);
    } else if (selectedPlugin == PLUGIN_mdxmini_NAME) {
        ui->groupBoxAdplug->setHidden(true);
        ui->groupBoxAsap->setHidden(true);
        ui->groupBoxAtariAudio->setHidden(true);
        ui->groupBoxFluidsynth->setHidden(true);
        ui->groupBoxFurnace->setHidden(true);
        ui->groupBoxGameMusicEmu->setHidden(true);
        ui->groupBoxHighlyExperimental->setHidden(true);
        ui->groupBoxHighlyQuixotic->setHidden(true);
        ui->groupBoxHighlyTheoretical->setHidden(true);
        ui->groupBoxHivelytracker->setHidden(true);
        ui->groupBoxJaytrax->setHidden(true);
        ui->groupBoxKlystron->setHidden(true);
        ui->groupBoxLazyusf2->setHidden(true);
        ui->groupBoxLibkss->setHidden(true);
        ui->groupBoxLibopenmpt->setHidden(true);
        ui->groupBoxLibsidplayfp->setHidden(true);
        ui->groupBoxLibvgm->setHidden(true);
        ui->groupBoxLibxmp->setHidden(true);
        ui->groupBoxMdxmini->setHidden(false);
        ui->groupBoxUade->setHidden(true);
        ui->groupBoxVgmstream->setHidden(true);
        ui->groupBoxVio2sf->setHidden(true);
        ui->groupBoxZxtune->setHidden(true);
    } else if (selectedPlugin == PLUGIN_uade_NAME) {
        ui->groupBoxAdplug->setHidden(true);
        ui->groupBoxAsap->setHidden(true);
        ui->groupBoxAtariAudio->setHidden(true);
        ui->groupBoxFluidsynth->setHidden(true);
        ui->groupBoxFurnace->setHidden(true);
        ui->groupBoxGameMusicEmu->setHidden(true);
        ui->groupBoxHighlyExperimental->setHidden(true);
        ui->groupBoxHighlyQuixotic->setHidden(true);
        ui->groupBoxHighlyTheoretical->setHidden(true);
        ui->groupBoxHivelytracker->setHidden(true);
        ui->groupBoxJaytrax->setHidden(true);
        ui->groupBoxKlystron->setHidden(true);
        ui->groupBoxLazyusf2->setHidden(true);
        ui->groupBoxLibkss->setHidden(true);
        ui->groupBoxLibopenmpt->setHidden(true);
        ui->groupBoxLibsidplayfp->setHidden(true);
        ui->groupBoxLibvgm->setHidden(true);
        ui->groupBoxLibxmp->setHidden(true);
        ui->groupBoxMdxmini->setHidden(true);
        ui->groupBoxUade->setHidden(false);
        ui->groupBoxVgmstream->setHidden(true);
        ui->groupBoxVio2sf->setHidden(true);
        ui->groupBoxZxtune->setHidden(true);
    } else if (selectedPlugin == PLUGIN_vgmstream_NAME) {
        ui->groupBoxAdplug->setHidden(true);
        ui->groupBoxAsap->setHidden(true);
        ui->groupBoxAtariAudio->setHidden(true);
        ui->groupBoxFluidsynth->setHidden(true);
        ui->groupBoxFurnace->setHidden(true);
        ui->groupBoxGameMusicEmu->setHidden(true);
        ui->groupBoxHighlyExperimental->setHidden(true);
        ui->groupBoxHighlyQuixotic->setHidden(true);
        ui->groupBoxHighlyTheoretical->setHidden(true);
        ui->groupBoxHivelytracker->setHidden(true);
        ui->groupBoxJaytrax->setHidden(true);
        ui->groupBoxKlystron->setHidden(true);
        ui->groupBoxLazyusf2->setHidden(true);
        ui->groupBoxLibkss->setHidden(true);
        ui->groupBoxLibopenmpt->setHidden(true);
        ui->groupBoxLibsidplayfp->setHidden(true);
        ui->groupBoxLibvgm->setHidden(true);
        ui->groupBoxLibxmp->setHidden(true);
        ui->groupBoxMdxmini->setHidden(true);
        ui->groupBoxUade->setHidden(true);
        ui->groupBoxVgmstream->setHidden(false);
        ui->groupBoxVio2sf->setHidden(true);
        ui->groupBoxZxtune->setHidden(true);
    } else if (selectedPlugin == PLUGIN_vio2sf_NAME) {
        ui->groupBoxAdplug->setHidden(true);
        ui->groupBoxAsap->setHidden(true);
        ui->groupBoxAtariAudio->setHidden(true);
        ui->groupBoxFluidsynth->setHidden(true);
        ui->groupBoxFurnace->setHidden(true);
        ui->groupBoxGameMusicEmu->setHidden(true);
        ui->groupBoxHighlyExperimental->setHidden(true);
        ui->groupBoxHighlyQuixotic->setHidden(true);
        ui->groupBoxHighlyTheoretical->setHidden(true);
        ui->groupBoxHivelytracker->setHidden(true);
        ui->groupBoxJaytrax->setHidden(true);
        ui->groupBoxKlystron->setHidden(true);
        ui->groupBoxLazyusf2->setHidden(true);
        ui->groupBoxLibkss->setHidden(true);
        ui->groupBoxLibopenmpt->setHidden(true);
        ui->groupBoxLibsidplayfp->setHidden(true);
        ui->groupBoxLibvgm->setHidden(true);
        ui->groupBoxLibxmp->setHidden(true);
        ui->groupBoxMdxmini->setHidden(true);
        ui->groupBoxUade->setHidden(true);
        ui->groupBoxVgmstream->setHidden(true);
        ui->groupBoxVio2sf->setHidden(false);
        ui->groupBoxZxtune->setHidden(true);
    } else if (selectedPlugin == PLUGIN_zxtune_NAME) {
        ui->groupBoxAdplug->setHidden(true);
        ui->groupBoxAsap->setHidden(true);
        ui->groupBoxAtariAudio->setHidden(true);
        ui->groupBoxFluidsynth->setHidden(true);
        ui->groupBoxFurnace->setHidden(true);
        ui->groupBoxGameMusicEmu->setHidden(true);
        ui->groupBoxHighlyExperimental->setHidden(true);
        ui->groupBoxHighlyQuixotic->setHidden(true);
        ui->groupBoxHighlyTheoretical->setHidden(true);
        ui->groupBoxHivelytracker->setHidden(true);
        ui->groupBoxJaytrax->setHidden(true);
        ui->groupBoxKlystron->setHidden(true);
        ui->groupBoxLazyusf2->setHidden(true);
        ui->groupBoxLibkss->setHidden(true);
        ui->groupBoxLibopenmpt->setHidden(true);
        ui->groupBoxLibsidplayfp->setHidden(true);
        ui->groupBoxLibvgm->setHidden(true);
        ui->groupBoxLibxmp->setHidden(true);
        ui->groupBoxMdxmini->setHidden(true);
        ui->groupBoxUade->setHidden(true);
        ui->groupBoxVgmstream->setHidden(true);
        ui->groupBoxVio2sf->setHidden(true);
        ui->groupBoxZxtune->setHidden(false);
    } else {
        ui->groupBoxAdplug->setHidden(true);
        ui->groupBoxAsap->setHidden(true);
        ui->groupBoxAtariAudio->setHidden(true);
        ui->groupBoxFluidsynth->setHidden(true);
        ui->groupBoxFurnace->setHidden(true);
        ui->groupBoxGameMusicEmu->setHidden(true);
        ui->groupBoxHighlyExperimental->setHidden(true);
        ui->groupBoxHighlyQuixotic->setHidden(true);
        ui->groupBoxHighlyTheoretical->setHidden(true);
        ui->groupBoxHivelytracker->setHidden(true);
        ui->groupBoxJaytrax->setHidden(true);
        ui->groupBoxKlystron->setHidden(true);
        ui->groupBoxLazyusf2->setHidden(true);
        ui->groupBoxLibkss->setHidden(true);
        ui->groupBoxLibopenmpt->setHidden(true);
        ui->groupBoxLibsidplayfp->setHidden(true);
        ui->groupBoxLibvgm->setHidden(true);
        ui->groupBoxLibxmp->setHidden(true);
        ui->groupBoxMdxmini->setHidden(true);
        ui->groupBoxUade->setHidden(true);
        ui->groupBoxVgmstream->setHidden(true);
        ui->groupBoxVio2sf->setHidden(true);
        ui->groupBoxZxtune->setHidden(true);
    }
}

void settingsWindow::changeStyleSheetColor() {
    QString stylesheet = this->styleSheet();

    stylesheet.replace(mainWindow->colorSelectionOld, mainWindow->getColorSelection());
    stylesheet.replace(mainWindow->colorBackgroundOld, mainWindow->getColorBackground());
    stylesheet.replace(mainWindow->colorButtonOld, mainWindow->getColorButton());
    stylesheet.replace(mainWindow->colorButtonHoverOld, mainWindow->getColorButtonHover());
    stylesheet.replace(mainWindow->colorMainOld, mainWindow->getColorMain());
    stylesheet.replace(mainWindow->colorMainHoverOld, mainWindow->getColorMainHover());
    stylesheet.replace(mainWindow->colorMediumOld, mainWindow->getColorMedium());
    stylesheet.replace(mainWindow->colorMainTextOld, mainWindow->getColorMainText());
    stylesheet.replace(mainWindow->colorDimmedTextOld, mainWindow->getColorDimmedText());
    this->setStyleSheet(stylesheet);

    stylesheet = ui->buttonGeneral->styleSheet();
    stylesheet.replace(mainWindow->colorButtonOld, mainWindow->getColorButton());
    stylesheet.replace(mainWindow->colorButtonHoverOld, mainWindow->getColorButtonHover());
    stylesheet.replace(mainWindow->colorBackgroundOld, mainWindow->getColorBackground());
    ui->buttonGeneral->setStyleSheet(stylesheet);

    stylesheet = ui->buttonAppearance->styleSheet();
    stylesheet.replace(mainWindow->colorButtonOld, mainWindow->getColorButton());
    stylesheet.replace(mainWindow->colorButtonHoverOld, mainWindow->getColorButtonHover());
    stylesheet.replace(mainWindow->colorBackgroundOld, mainWindow->getColorBackground());
    ui->buttonAppearance->setStyleSheet(stylesheet);

    stylesheet = ui->buttonVisualizer->styleSheet();
    stylesheet.replace(mainWindow->colorButtonOld, mainWindow->getColorButton());
    stylesheet.replace(mainWindow->colorButtonHoverOld, mainWindow->getColorButtonHover());
    stylesheet.replace(mainWindow->colorBackgroundOld, mainWindow->getColorBackground());
    ui->buttonVisualizer->setStyleSheet(stylesheet);

    stylesheet = ui->buttonPlugins->styleSheet();
    stylesheet.replace(mainWindow->colorButtonOld, mainWindow->getColorButton());
    stylesheet.replace(mainWindow->colorButtonHoverOld, mainWindow->getColorButtonHover());
    stylesheet.replace(mainWindow->colorBackgroundOld, mainWindow->getColorBackground());
    ui->buttonPlugins->setStyleSheet(stylesheet);

    stylesheet = ui->buttonOk->styleSheet();
    stylesheet.replace(mainWindow->colorButtonOld, mainWindow->getColorButton());
    stylesheet.replace(mainWindow->colorButtonHoverOld, mainWindow->getColorButtonHover());
    stylesheet.replace(mainWindow->colorBackgroundOld, mainWindow->getColorBackground());
    ui->buttonOk->setStyleSheet(stylesheet);

    stylesheet = ui->buttonAppearanceResetColors->styleSheet();
    stylesheet.replace(mainWindow->colorButtonOld, mainWindow->getColorButton());
    stylesheet.replace(mainWindow->colorButtonHoverOld, mainWindow->getColorButtonHover());
    stylesheet.replace(mainWindow->colorBackgroundOld, mainWindow->getColorBackground());
    ui->buttonAppearanceResetColors->setStyleSheet(stylesheet);

    stylesheet = ui->scrollAreaWidgetContentsGeneral->styleSheet();
    stylesheet.replace(mainWindow->colorSelectionOld, mainWindow->getColorSelection());
    stylesheet.replace(mainWindow->colorBackgroundOld, mainWindow->getColorBackground());
    stylesheet.replace(mainWindow->colorButtonOld, mainWindow->getColorButton());
    stylesheet.replace(mainWindow->colorButtonHoverOld, mainWindow->getColorButtonHover());
    stylesheet.replace(mainWindow->colorMainOld, mainWindow->getColorMain());
    stylesheet.replace(mainWindow->colorMainHoverOld, mainWindow->getColorMainHover());
    stylesheet.replace(mainWindow->colorMediumOld, mainWindow->getColorMedium());
    stylesheet.replace(mainWindow->colorMainTextOld, mainWindow->getColorMainText());
    ui->scrollAreaWidgetContentsGeneral->setStyleSheet(stylesheet);

    stylesheet = ui->scrollAreaWidgetContentsAppearance->styleSheet();
    stylesheet.replace(mainWindow->colorSelectionOld, mainWindow->getColorSelection());
    stylesheet.replace(mainWindow->colorBackgroundOld, mainWindow->getColorBackground());
    stylesheet.replace(mainWindow->colorMainOld, mainWindow->getColorMain());
    stylesheet.replace(mainWindow->colorMainHoverOld, mainWindow->getColorMainHover());
    stylesheet.replace(mainWindow->colorMediumOld, mainWindow->getColorMedium());
    stylesheet.replace(mainWindow->colorMainTextOld, mainWindow->getColorMainText());
    ui->scrollAreaWidgetContentsAppearance->setStyleSheet(stylesheet);

    stylesheet = ui->scrollAreaWidgetContentsVisualizer->styleSheet();
    stylesheet.replace(mainWindow->colorSelectionOld, mainWindow->getColorSelection());
    stylesheet.replace(mainWindow->colorBackgroundOld, mainWindow->getColorBackground());
    stylesheet.replace(mainWindow->colorMainOld, mainWindow->getColorMain());
    stylesheet.replace(mainWindow->colorMainHoverOld, mainWindow->getColorMainHover());
    stylesheet.replace(mainWindow->colorMediumOld, mainWindow->getColorMedium());
    stylesheet.replace(mainWindow->colorMainTextOld, mainWindow->getColorMainText());
    ui->scrollAreaWidgetContentsVisualizer->setStyleSheet(stylesheet);

    stylesheet = ui->tableWidgetPlugins->styleSheet();
    stylesheet.replace(mainWindow->colorSelectionOld, mainWindow->getColorSelection());
    stylesheet.replace(mainWindow->colorBackgroundOld, mainWindow->getColorBackground());
    stylesheet.replace(mainWindow->colorMediumOld, mainWindow->getColorMedium());
    stylesheet.replace(mainWindow->colorMainTextOld, mainWindow->getColorMainText());
    ui->tableWidgetPlugins->setStyleSheet(stylesheet);

    stylesheet = ui->groupBoxAdplug->styleSheet();
    stylesheet.replace(mainWindow->colorSelectionOld, mainWindow->getColorSelection());
    stylesheet.replace(mainWindow->colorBackgroundOld, mainWindow->getColorBackground());
    stylesheet.replace(mainWindow->colorMainOld, mainWindow->getColorMain());
    stylesheet.replace(mainWindow->colorMainHoverOld, mainWindow->getColorMainHover());
    stylesheet.replace(mainWindow->colorMediumOld, mainWindow->getColorMedium());
    stylesheet.replace(mainWindow->colorMainTextOld, mainWindow->getColorMainText());
    stylesheet.replace(mainWindow->colorButtonOld, mainWindow->getColorButton());
    stylesheet.replace(mainWindow->colorButtonHoverOld, mainWindow->getColorButtonHover());
    ui->groupBoxAdplug->setStyleSheet(stylesheet);

    stylesheet = ui->groupBoxAsap->styleSheet();
    stylesheet.replace(mainWindow->colorSelectionOld, mainWindow->getColorSelection());
    stylesheet.replace(mainWindow->colorBackgroundOld, mainWindow->getColorBackground());
    stylesheet.replace(mainWindow->colorMainOld, mainWindow->getColorMain());
    stylesheet.replace(mainWindow->colorMainHoverOld, mainWindow->getColorMainHover());
    stylesheet.replace(mainWindow->colorMediumOld, mainWindow->getColorMedium());
    stylesheet.replace(mainWindow->colorMainTextOld, mainWindow->getColorMainText());
    stylesheet.replace(mainWindow->colorButtonOld, mainWindow->getColorButton());
    stylesheet.replace(mainWindow->colorButtonHoverOld, mainWindow->getColorButtonHover());
    ui->groupBoxAsap->setStyleSheet(stylesheet);

    stylesheet = ui->groupBoxAtariAudio->styleSheet();
    stylesheet.replace(mainWindow->colorSelectionOld, mainWindow->getColorSelection());
    stylesheet.replace(mainWindow->colorBackgroundOld, mainWindow->getColorBackground());
    stylesheet.replace(mainWindow->colorMainOld, mainWindow->getColorMain());
    stylesheet.replace(mainWindow->colorMainHoverOld, mainWindow->getColorMainHover());
    stylesheet.replace(mainWindow->colorMediumOld, mainWindow->getColorMedium());
    stylesheet.replace(mainWindow->colorMainTextOld, mainWindow->getColorMainText());
    stylesheet.replace(mainWindow->colorButtonOld, mainWindow->getColorButton());
    stylesheet.replace(mainWindow->colorButtonHoverOld, mainWindow->getColorButtonHover());
    ui->groupBoxAtariAudio->setStyleSheet(stylesheet);

    stylesheet = ui->groupBoxFluidsynth->styleSheet();
    stylesheet.replace(mainWindow->colorSelectionOld, mainWindow->getColorSelection());
    stylesheet.replace(mainWindow->colorBackgroundOld, mainWindow->getColorBackground());
    stylesheet.replace(mainWindow->colorMainOld, mainWindow->getColorMain());
    stylesheet.replace(mainWindow->colorMainHoverOld, mainWindow->getColorMainHover());
    stylesheet.replace(mainWindow->colorMediumOld, mainWindow->getColorMedium());
    stylesheet.replace(mainWindow->colorMainTextOld, mainWindow->getColorMainText());
    stylesheet.replace(mainWindow->colorButtonOld, mainWindow->getColorButton());
    stylesheet.replace(mainWindow->colorButtonHoverOld, mainWindow->getColorButtonHover());
    ui->groupBoxFluidsynth->setStyleSheet(stylesheet);

    stylesheet = ui->groupBoxFurnace->styleSheet();
    stylesheet.replace(mainWindow->colorSelectionOld, mainWindow->getColorSelection());
    stylesheet.replace(mainWindow->colorBackgroundOld, mainWindow->getColorBackground());
    stylesheet.replace(mainWindow->colorMainOld, mainWindow->getColorMain());
    stylesheet.replace(mainWindow->colorMainHoverOld, mainWindow->getColorMainHover());
    stylesheet.replace(mainWindow->colorMediumOld, mainWindow->getColorMedium());
    stylesheet.replace(mainWindow->colorMainTextOld, mainWindow->getColorMainText());
    stylesheet.replace(mainWindow->colorButtonOld, mainWindow->getColorButton());
    stylesheet.replace(mainWindow->colorButtonHoverOld, mainWindow->getColorButtonHover());
    ui->groupBoxFurnace->setStyleSheet(stylesheet);

    stylesheet = ui->groupBoxGameMusicEmu->styleSheet();
    stylesheet.replace(mainWindow->colorSelectionOld, mainWindow->getColorSelection());
    stylesheet.replace(mainWindow->colorBackgroundOld, mainWindow->getColorBackground());
    stylesheet.replace(mainWindow->colorMainOld, mainWindow->getColorMain());
    stylesheet.replace(mainWindow->colorMainHoverOld, mainWindow->getColorMainHover());
    stylesheet.replace(mainWindow->colorMediumOld, mainWindow->getColorMedium());
    stylesheet.replace(mainWindow->colorMainTextOld, mainWindow->getColorMainText());
    stylesheet.replace(mainWindow->colorButtonOld, mainWindow->getColorButton());
    stylesheet.replace(mainWindow->colorButtonHoverOld, mainWindow->getColorButtonHover());
    ui->groupBoxGameMusicEmu->setStyleSheet(stylesheet);

    stylesheet = ui->groupBoxHighlyExperimental->styleSheet();
    stylesheet.replace(mainWindow->colorSelectionOld, mainWindow->getColorSelection());
    stylesheet.replace(mainWindow->colorBackgroundOld, mainWindow->getColorBackground());
    stylesheet.replace(mainWindow->colorMainOld, mainWindow->getColorMain());
    stylesheet.replace(mainWindow->colorMainHoverOld, mainWindow->getColorMainHover());
    stylesheet.replace(mainWindow->colorMediumOld, mainWindow->getColorMedium());
    stylesheet.replace(mainWindow->colorMainTextOld, mainWindow->getColorMainText());
    stylesheet.replace(mainWindow->colorButtonOld, mainWindow->getColorButton());
    stylesheet.replace(mainWindow->colorButtonHoverOld, mainWindow->getColorButtonHover());
    ui->groupBoxHighlyExperimental->setStyleSheet(stylesheet);

    stylesheet = ui->groupBoxHighlyQuixotic->styleSheet();
    stylesheet.replace(mainWindow->colorSelectionOld, mainWindow->getColorSelection());
    stylesheet.replace(mainWindow->colorBackgroundOld, mainWindow->getColorBackground());
    stylesheet.replace(mainWindow->colorMainOld, mainWindow->getColorMain());
    stylesheet.replace(mainWindow->colorMainHoverOld, mainWindow->getColorMainHover());
    stylesheet.replace(mainWindow->colorMediumOld, mainWindow->getColorMedium());
    stylesheet.replace(mainWindow->colorMainTextOld, mainWindow->getColorMainText());
    stylesheet.replace(mainWindow->colorButtonOld, mainWindow->getColorButton());
    stylesheet.replace(mainWindow->colorButtonHoverOld, mainWindow->getColorButtonHover());
    ui->groupBoxHighlyQuixotic->setStyleSheet(stylesheet);

    stylesheet = ui->groupBoxHighlyTheoretical->styleSheet();
    stylesheet.replace(mainWindow->colorSelectionOld, mainWindow->getColorSelection());
    stylesheet.replace(mainWindow->colorBackgroundOld, mainWindow->getColorBackground());
    stylesheet.replace(mainWindow->colorMainOld, mainWindow->getColorMain());
    stylesheet.replace(mainWindow->colorMainHoverOld, mainWindow->getColorMainHover());
    stylesheet.replace(mainWindow->colorMediumOld, mainWindow->getColorMedium());
    stylesheet.replace(mainWindow->colorMainTextOld, mainWindow->getColorMainText());
    stylesheet.replace(mainWindow->colorButtonOld, mainWindow->getColorButton());
    stylesheet.replace(mainWindow->colorButtonHoverOld, mainWindow->getColorButtonHover());
    ui->groupBoxHighlyTheoretical->setStyleSheet(stylesheet);

    stylesheet = ui->groupBoxHivelytracker->styleSheet();
    stylesheet.replace(mainWindow->colorSelectionOld, mainWindow->getColorSelection());
    stylesheet.replace(mainWindow->colorBackgroundOld, mainWindow->getColorBackground());
    stylesheet.replace(mainWindow->colorMainOld, mainWindow->getColorMain());
    stylesheet.replace(mainWindow->colorMainHoverOld, mainWindow->getColorMainHover());
    stylesheet.replace(mainWindow->colorMediumOld, mainWindow->getColorMedium());
    stylesheet.replace(mainWindow->colorMainTextOld, mainWindow->getColorMainText());
    stylesheet.replace(mainWindow->colorButtonOld, mainWindow->getColorButton());
    stylesheet.replace(mainWindow->colorButtonHoverOld, mainWindow->getColorButtonHover());
    ui->groupBoxHivelytracker->setStyleSheet(stylesheet);

    stylesheet = ui->groupBoxJaytrax->styleSheet();
    stylesheet.replace(mainWindow->colorSelectionOld, mainWindow->getColorSelection());
    stylesheet.replace(mainWindow->colorBackgroundOld, mainWindow->getColorBackground());
    stylesheet.replace(mainWindow->colorMainOld, mainWindow->getColorMain());
    stylesheet.replace(mainWindow->colorMainHoverOld, mainWindow->getColorMainHover());
    stylesheet.replace(mainWindow->colorMediumOld, mainWindow->getColorMedium());
    stylesheet.replace(mainWindow->colorMainTextOld, mainWindow->getColorMainText());
    stylesheet.replace(mainWindow->colorButtonOld, mainWindow->getColorButton());
    stylesheet.replace(mainWindow->colorButtonHoverOld, mainWindow->getColorButtonHover());
    ui->groupBoxJaytrax->setStyleSheet(stylesheet);

    stylesheet = ui->groupBoxKlystron->styleSheet();
    stylesheet.replace(mainWindow->colorSelectionOld, mainWindow->getColorSelection());
    stylesheet.replace(mainWindow->colorBackgroundOld, mainWindow->getColorBackground());
    stylesheet.replace(mainWindow->colorMainOld, mainWindow->getColorMain());
    stylesheet.replace(mainWindow->colorMainHoverOld, mainWindow->getColorMainHover());
    stylesheet.replace(mainWindow->colorMediumOld, mainWindow->getColorMedium());
    stylesheet.replace(mainWindow->colorMainTextOld, mainWindow->getColorMainText());
    stylesheet.replace(mainWindow->colorButtonOld, mainWindow->getColorButton());
    stylesheet.replace(mainWindow->colorButtonHoverOld, mainWindow->getColorButtonHover());
    ui->groupBoxKlystron->setStyleSheet(stylesheet);

    stylesheet = ui->groupBoxLazyusf2->styleSheet();
    stylesheet.replace(mainWindow->colorSelectionOld, mainWindow->getColorSelection());
    stylesheet.replace(mainWindow->colorBackgroundOld, mainWindow->getColorBackground());
    stylesheet.replace(mainWindow->colorMainOld, mainWindow->getColorMain());
    stylesheet.replace(mainWindow->colorMainHoverOld, mainWindow->getColorMainHover());
    stylesheet.replace(mainWindow->colorMediumOld, mainWindow->getColorMedium());
    stylesheet.replace(mainWindow->colorMainTextOld, mainWindow->getColorMainText());
    stylesheet.replace(mainWindow->colorButtonOld, mainWindow->getColorButton());
    stylesheet.replace(mainWindow->colorButtonHoverOld, mainWindow->getColorButtonHover());
    ui->groupBoxLazyusf2->setStyleSheet(stylesheet);

    stylesheet = ui->groupBoxLibkss->styleSheet();
    stylesheet.replace(mainWindow->colorSelectionOld, mainWindow->getColorSelection());
    stylesheet.replace(mainWindow->colorBackgroundOld, mainWindow->getColorBackground());
    stylesheet.replace(mainWindow->colorMainOld, mainWindow->getColorMain());
    stylesheet.replace(mainWindow->colorMainHoverOld, mainWindow->getColorMainHover());
    stylesheet.replace(mainWindow->colorMediumOld, mainWindow->getColorMedium());
    stylesheet.replace(mainWindow->colorMainTextOld, mainWindow->getColorMainText());
    stylesheet.replace(mainWindow->colorButtonOld, mainWindow->getColorButton());
    stylesheet.replace(mainWindow->colorButtonHoverOld, mainWindow->getColorButtonHover());
    ui->groupBoxLibkss->setStyleSheet(stylesheet);

    stylesheet = ui->groupBoxLibopenmpt->styleSheet();
    stylesheet.replace(mainWindow->colorSelectionOld, mainWindow->getColorSelection());
    stylesheet.replace(mainWindow->colorBackgroundOld, mainWindow->getColorBackground());
    stylesheet.replace(mainWindow->colorMainOld, mainWindow->getColorMain());
    stylesheet.replace(mainWindow->colorMainHoverOld, mainWindow->getColorMainHover());
    stylesheet.replace(mainWindow->colorMediumOld, mainWindow->getColorMedium());
    stylesheet.replace(mainWindow->colorMainTextOld, mainWindow->getColorMainText());
    stylesheet.replace(mainWindow->colorButtonOld, mainWindow->getColorButton());
    stylesheet.replace(mainWindow->colorButtonHoverOld, mainWindow->getColorButtonHover());
    ui->groupBoxLibopenmpt->setStyleSheet(stylesheet);

    stylesheet = ui->groupBoxLibsidplayfp->styleSheet();
    stylesheet.replace(mainWindow->colorSelectionOld, mainWindow->getColorSelection());
    stylesheet.replace(mainWindow->colorBackgroundOld, mainWindow->getColorBackground());
    stylesheet.replace(mainWindow->colorMainOld, mainWindow->getColorMain());
    stylesheet.replace(mainWindow->colorMainHoverOld, mainWindow->getColorMainHover());
    stylesheet.replace(mainWindow->colorMediumOld, mainWindow->getColorMedium());
    stylesheet.replace(mainWindow->colorMainTextOld, mainWindow->getColorMainText());
    stylesheet.replace(mainWindow->colorButtonOld, mainWindow->getColorButton());
    stylesheet.replace(mainWindow->colorButtonHoverOld, mainWindow->getColorButtonHover());
    ui->groupBoxLibsidplayfp->setStyleSheet(stylesheet);

    stylesheet = ui->groupBoxLibvgm->styleSheet();
    stylesheet.replace(mainWindow->colorSelectionOld, mainWindow->getColorSelection());
    stylesheet.replace(mainWindow->colorBackgroundOld, mainWindow->getColorBackground());
    stylesheet.replace(mainWindow->colorMainOld, mainWindow->getColorMain());
    stylesheet.replace(mainWindow->colorMainHoverOld, mainWindow->getColorMainHover());
    stylesheet.replace(mainWindow->colorMediumOld, mainWindow->getColorMedium());
    stylesheet.replace(mainWindow->colorMainTextOld, mainWindow->getColorMainText());
    stylesheet.replace(mainWindow->colorButtonOld, mainWindow->getColorButton());
    stylesheet.replace(mainWindow->colorButtonHoverOld, mainWindow->getColorButtonHover());
    ui->groupBoxLibvgm->setStyleSheet(stylesheet);

    stylesheet = ui->groupBoxLibxmp->styleSheet();
    stylesheet.replace(mainWindow->colorSelectionOld, mainWindow->getColorSelection());
    stylesheet.replace(mainWindow->colorBackgroundOld, mainWindow->getColorBackground());
    stylesheet.replace(mainWindow->colorMainOld, mainWindow->getColorMain());
    stylesheet.replace(mainWindow->colorMainHoverOld, mainWindow->getColorMainHover());
    stylesheet.replace(mainWindow->colorMediumOld, mainWindow->getColorMedium());
    stylesheet.replace(mainWindow->colorMainTextOld, mainWindow->getColorMainText());
    stylesheet.replace(mainWindow->colorButtonOld, mainWindow->getColorButton());
    stylesheet.replace(mainWindow->colorButtonHoverOld, mainWindow->getColorButtonHover());
    ui->groupBoxLibxmp->setStyleSheet(stylesheet);

    stylesheet = ui->groupBoxMdxmini->styleSheet();
    stylesheet.replace(mainWindow->colorSelectionOld, mainWindow->getColorSelection());
    stylesheet.replace(mainWindow->colorBackgroundOld, mainWindow->getColorBackground());
    stylesheet.replace(mainWindow->colorMainOld, mainWindow->getColorMain());
    stylesheet.replace(mainWindow->colorMainHoverOld, mainWindow->getColorMainHover());
    stylesheet.replace(mainWindow->colorMediumOld, mainWindow->getColorMedium());
    stylesheet.replace(mainWindow->colorMainTextOld, mainWindow->getColorMainText());
    stylesheet.replace(mainWindow->colorButtonOld, mainWindow->getColorButton());
    stylesheet.replace(mainWindow->colorButtonHoverOld, mainWindow->getColorButtonHover());
    ui->groupBoxMdxmini->setStyleSheet(stylesheet);

    stylesheet = ui->groupBoxUade->styleSheet();
    stylesheet.replace(mainWindow->colorSelectionOld, mainWindow->getColorSelection());
    stylesheet.replace(mainWindow->colorBackgroundOld, mainWindow->getColorBackground());
    stylesheet.replace(mainWindow->colorMainOld, mainWindow->getColorMain());
    stylesheet.replace(mainWindow->colorMainHoverOld, mainWindow->getColorMainHover());
    stylesheet.replace(mainWindow->colorMediumOld, mainWindow->getColorMedium());
    stylesheet.replace(mainWindow->colorMainTextOld, mainWindow->getColorMainText());
    stylesheet.replace(mainWindow->colorButtonOld, mainWindow->getColorButton());
    stylesheet.replace(mainWindow->colorButtonHoverOld, mainWindow->getColorButtonHover());
    ui->groupBoxUade->setStyleSheet(stylesheet);

    stylesheet = ui->groupBoxVgmstream->styleSheet();
    stylesheet.replace(mainWindow->colorSelectionOld, mainWindow->getColorSelection());
    stylesheet.replace(mainWindow->colorBackgroundOld, mainWindow->getColorBackground());
    stylesheet.replace(mainWindow->colorMainOld, mainWindow->getColorMain());
    stylesheet.replace(mainWindow->colorMainHoverOld, mainWindow->getColorMainHover());
    stylesheet.replace(mainWindow->colorMediumOld, mainWindow->getColorMedium());
    stylesheet.replace(mainWindow->colorMainTextOld, mainWindow->getColorMainText());
    stylesheet.replace(mainWindow->colorButtonOld, mainWindow->getColorButton());
    stylesheet.replace(mainWindow->colorButtonHoverOld, mainWindow->getColorButtonHover());
    ui->groupBoxVgmstream->setStyleSheet(stylesheet);

    stylesheet = ui->groupBoxVio2sf->styleSheet();
    stylesheet.replace(mainWindow->colorSelectionOld, mainWindow->getColorSelection());
    stylesheet.replace(mainWindow->colorBackgroundOld, mainWindow->getColorBackground());
    stylesheet.replace(mainWindow->colorMainOld, mainWindow->getColorMain());
    stylesheet.replace(mainWindow->colorMainHoverOld, mainWindow->getColorMainHover());
    stylesheet.replace(mainWindow->colorMediumOld, mainWindow->getColorMedium());
    stylesheet.replace(mainWindow->colorMainTextOld, mainWindow->getColorMainText());
    stylesheet.replace(mainWindow->colorButtonOld, mainWindow->getColorButton());
    stylesheet.replace(mainWindow->colorButtonHoverOld, mainWindow->getColorButtonHover());
    ui->groupBoxVio2sf->setStyleSheet(stylesheet);

    stylesheet = ui->groupBoxZxtune->styleSheet();
    stylesheet.replace(mainWindow->colorSelectionOld, mainWindow->getColorSelection());
    stylesheet.replace(mainWindow->colorBackgroundOld, mainWindow->getColorBackground());
    stylesheet.replace(mainWindow->colorMainOld, mainWindow->getColorMain());
    stylesheet.replace(mainWindow->colorMainHoverOld, mainWindow->getColorMainHover());
    stylesheet.replace(mainWindow->colorMediumOld, mainWindow->getColorMedium());
    stylesheet.replace(mainWindow->colorMainTextOld, mainWindow->getColorMainText());
    stylesheet.replace(mainWindow->colorButtonOld, mainWindow->getColorButton());
    stylesheet.replace(mainWindow->colorButtonHoverOld, mainWindow->getColorButtonHover());
    ui->groupBoxZxtune->setStyleSheet(stylesheet);
}

void settingsWindow::setUiLineEditLibsidplayfpHvscFilesPath(const QString &text) const {
    ui->lineEditLibsidplayfpHvscFilesPath->setText(text);
}

void settingsWindow::on_buttonAppearanceMainColor_clicked() {
    const QColor oldColor(mainWindow->getColorMain().left(7));

    if (const QColor newColor = QColorDialog::getColor(oldColor, this, "Select color");
        newColor.isValid()) {
        mainWindow->setColorMain(newColor.name());
        mainWindow->channels->updateChannelColors();

        const QString qss = QString("background-color: %1").arg(newColor.name());
        ui->buttonAppearanceMainColor->setStyleSheet(qss);
    }
}

void settingsWindow::on_buttonAppearanceMediumColor_clicked() {
    const QColor oldColor(mainWindow->getColorMedium().left(7));

    if (const QColor newColor = QColorDialog::getColor(oldColor, this, "Select color");
        newColor.isValid()) {
        mainWindow->setColorMedium(newColor.name());
        mainWindow->channels->updateChannelColors();

        const auto qss = QString("background-color: %1").arg(newColor.name());
        ui->buttonAppearanceMediumColor->setStyleSheet(qss);
    }
}

void settingsWindow::on_buttonAppearanceBackgroundColor_clicked() {
    const QColor oldColor(mainWindow->getColorBackground().left(7));

    if (const QColor newColor = QColorDialog::getColor(oldColor, this, "Select color"); newColor.isValid()) {
        mainWindow->setColorBackground(newColor.name());

        const QString qss = QString("background-color: %1").arg(newColor.name());
        ui->buttonAppearanceBackgroundColor->setStyleSheet(qss);
    }
}

void settingsWindow::on_buttonAppearanceBehindBackgroundColor_clicked() {
    const QColor oldColor(mainWindow->getColorBehindBackground().left(7));

    if (const QColor newColor = QColorDialog::getColor(oldColor, this, "Select color");
        newColor.isValid()) {
        mainWindow->setColorBehindBackground(newColor.name());
        mainWindow->channels->updateChannelColors();

        const auto qss = QString("background-color: %1").arg(newColor.name());
        ui->buttonAppearanceBehindBackgroundColor->setStyleSheet(qss);
    }
}

void settingsWindow::on_buttonAppearanceMainTextColor_clicked() {
    const QColor oldColor(mainWindow->getColorMainText().left(7));

    if (const QColor newColor = QColorDialog::getColor(oldColor, this, "Select color");
        newColor.isValid()) {
        mainWindow->setColorMainText(newColor.name());
        mainWindow->channels->updateChannelColors();

        const auto qss = QString("background-color: %1").arg(newColor.name());
        ui->buttonAppearanceMainTextColor->setStyleSheet(qss);
    }
}

void settingsWindow::on_buttonAppearanceButtonColor_clicked() {
    const QColor oldColor(mainWindow->getColorButton().left(7));

    if (const QColor newColor = QColorDialog::getColor(oldColor, this, "Select color");
        newColor.isValid()) {
        mainWindow->setColorButton(newColor.name());

        const auto qss = QString("background-color: %1").arg(newColor.name());
        ui->buttonAppearanceButtonColor->setStyleSheet(qss);
    }
}

void settingsWindow::on_buttonAppearanceDimmedTextColor_clicked() {
    const QColor oldColor(mainWindow->getColorDimmedText().left(7));

    if (const QColor newColor = QColorDialog::getColor(oldColor, this, "Select color");
        newColor.isValid()) {
        mainWindow->setColorDimmedText(newColor.name());

        const auto qss = QString("background-color: %1").arg(newColor.name());
        ui->buttonAppearanceDimmedTextColor->setStyleSheet(qss);
    }
}

void settingsWindow::on_buttonAppearanceMainHoverColor_clicked() {
    const QColor oldColor(mainWindow->getColorMainHover().left(7));

    if (const QColor newColor = QColorDialog::getColor(oldColor, this, "Select color");
        newColor.isValid()) {
        mainWindow->setColorMainHover(newColor.name());

        const auto qss = QString("background-color: %1").arg(newColor.name());
        ui->buttonAppearanceMainHoverColor->setStyleSheet(qss);
    }
}

void settingsWindow::on_buttonAppearanceButtonHoverColor_clicked() {
    const QColor oldColor(mainWindow->getColorButtonHover().left(7));

    if (const QColor newColor = QColorDialog::getColor(oldColor, this, "Select color");
        newColor.isValid()) {
        mainWindow->setColorButtonHover(newColor.name());

        const QString qss = QString("background-color: %1").arg(newColor.name());
        ui->buttonAppearanceButtonHoverColor->setStyleSheet(qss);
    }
}

void settingsWindow::on_buttonAppearanceResetColors_clicked() const {
    mainWindow->resetToDefaultColors();
    updateColorButtons();
}

void settingsWindow::on_buttonVisualizer_clicked() const {
    ui->scrollAreaGeneral->setHidden(true);
    ui->scrollAreaAppearance->setHidden(true);
    ui->scrollAreaVisualizer->setHidden(false);
    ui->tableWidgetPlugins->setHidden(true);
    ui->groupBoxAdplug->setHidden(true);
    ui->groupBoxAsap->setHidden(true);
    ui->groupBoxAtariAudio->setHidden(true);
    ui->groupBoxFluidsynth->setHidden(true);
    ui->groupBoxFurnace->setHidden(true);
    ui->groupBoxGameMusicEmu->setHidden(true);
    ui->groupBoxHighlyExperimental->setHidden(true);
    ui->groupBoxHighlyQuixotic->setHidden(true);
    ui->groupBoxHighlyTheoretical->setHidden(true);
    ui->groupBoxHivelytracker->setHidden(true);
    ui->groupBoxJaytrax->setHidden(true);
    ui->groupBoxKlystron->setHidden(true);
    ui->groupBoxLazyusf2->setHidden(true);
    ui->groupBoxLibkss->setHidden(true);
    ui->groupBoxLibopenmpt->setHidden(true);
    ui->groupBoxLibsidplayfp->setHidden(true);
    ui->groupBoxLibvgm->setHidden(true);
    ui->groupBoxLibxmp->setHidden(true);
    ui->groupBoxMdxmini->setHidden(true);
    ui->groupBoxUade->setHidden(true);
    ui->groupBoxVgmstream->setHidden(true);
    ui->groupBoxVio2sf->setHidden(true);
    ui->groupBoxZxtune->setHidden(true);
}

void settingsWindow::on_buttonGeneral_clicked() const {
    ui->scrollAreaGeneral->setHidden(false);
    ui->scrollAreaAppearance->setHidden(true);
    ui->scrollAreaVisualizer->setHidden(true);
    ui->tableWidgetPlugins->setHidden(true);
    ui->groupBoxAdplug->setHidden(true);
    ui->groupBoxAsap->setHidden(true);
    ui->groupBoxAtariAudio->setHidden(true);
    ui->groupBoxFluidsynth->setHidden(true);
    ui->groupBoxFurnace->setHidden(true);
    ui->groupBoxGameMusicEmu->setHidden(true);
    ui->groupBoxHighlyExperimental->setHidden(true);
    ui->groupBoxHighlyQuixotic->setHidden(true);
    ui->groupBoxHighlyTheoretical->setHidden(true);
    ui->groupBoxHivelytracker->setHidden(true);
    ui->groupBoxJaytrax->setHidden(true);
    ui->groupBoxKlystron->setHidden(true);
    ui->groupBoxLazyusf2->setHidden(true);
    ui->groupBoxLibkss->setHidden(true);
    ui->groupBoxLibopenmpt->setHidden(true);
    ui->groupBoxLibsidplayfp->setHidden(true);
    ui->groupBoxLibvgm->setHidden(true);
    ui->groupBoxLibxmp->setHidden(true);
    ui->groupBoxMdxmini->setHidden(true);
    ui->groupBoxUade->setHidden(true);
    ui->groupBoxVgmstream->setHidden(true);
    ui->groupBoxVio2sf->setHidden(true);
    ui->groupBoxZxtune->setHidden(true);
}

void settingsWindow::on_buttonPlugins_clicked() const {
    ui->scrollAreaGeneral->setHidden(true);
    ui->scrollAreaAppearance->setHidden(true);
    ui->scrollAreaVisualizer->setHidden(true);
    ui->tableWidgetPlugins->setHidden(false);
}

void settingsWindow::on_buttonAppearance_clicked() const {
    ui->scrollAreaGeneral->setHidden(true);
    ui->scrollAreaAppearance->setHidden(false);
    ui->scrollAreaVisualizer->setHidden(true);
    ui->tableWidgetPlugins->setHidden(true);
    ui->groupBoxAdplug->setHidden(true);
    ui->groupBoxAsap->setHidden(true);
    ui->groupBoxAtariAudio->setHidden(true);
    ui->groupBoxFluidsynth->setHidden(true);
    ui->groupBoxFurnace->setHidden(true);
    ui->groupBoxGameMusicEmu->setHidden(true);
    ui->groupBoxHighlyExperimental->setHidden(true);
    ui->groupBoxHighlyQuixotic->setHidden(true);
    ui->groupBoxHighlyTheoretical->setHidden(true);
    ui->groupBoxHivelytracker->setHidden(true);
    ui->groupBoxJaytrax->setHidden(true);
    ui->groupBoxKlystron->setHidden(true);
    ui->groupBoxLazyusf2->setHidden(true);
    ui->groupBoxLibkss->setHidden(true);
    ui->groupBoxLibopenmpt->setHidden(true);
    ui->groupBoxLibsidplayfp->setHidden(true);
    ui->groupBoxLibvgm->setHidden(true);
    ui->groupBoxLibxmp->setHidden(true);
    ui->groupBoxMdxmini->setHidden(true);
    ui->groupBoxUade->setHidden(true);
    ui->groupBoxVgmstream->setHidden(true);
    ui->groupBoxVio2sf->setHidden(true);
    ui->groupBoxZxtune->setHidden(true);
}

void settingsWindow::on_buttonVuMeterTopColor_clicked() {
    const QColor oldColor(mainWindow->getColorVisualizerTop());

    if (const QColor newColor = QColorDialog::getColor(oldColor, this, "Select color");
        newColor.isValid()) {
        mainWindow->setColorVisualizerTop(newColor.name());

        const QString qss = QString("background-color: %1").arg(newColor.name());
        ui->buttonVuMeterTopColor->setStyleSheet(qss);
    }
}

void settingsWindow::on_buttonVuMeterBottomColor_clicked() {
    const QColor oldColor(mainWindow->getColorVisualizerBottom());

    if (const QColor newColor = QColorDialog::getColor(oldColor, this, "Select color");
        newColor.isValid()) {
        mainWindow->setColorVisualizerBottom(newColor.name());

        const QString qss = QString("background-color: %1").arg(newColor.name());
        ui->buttonVuMeterBottomColor->setStyleSheet(qss);
    }
}

void settingsWindow::on_buttonVuMeterMiddleColor_clicked() {
    const QColor oldColor(mainWindow->getColorVisualizerMiddle());

    if (const QColor newColor = QColorDialog::getColor(oldColor, this, "Select color");
        newColor.isValid()) {
        mainWindow->setColorVisualizerMiddle(newColor.name());

        const QString qss = QString("background-color: %1").arg(newColor.name());
        ui->buttonVuMeterMiddleColor->setStyleSheet(qss);
    }
}

void settingsWindow::on_buttonVisualizerBackgroundColor_clicked() {
    const QColor oldColor(mainWindow->getColorVisualizerBackground());

    if (const QColor newColor = QColorDialog::getColor(oldColor, this, "Select color");
        newColor.isValid()) {
        mainWindow->setColorVisualizerBackground(newColor.name());

        const QString qss = QString("background-color: %1").arg(newColor.name());
        ui->buttonVisualizerBackgroundColor->setStyleSheet(qss);
    }
}

void settingsWindow::on_sliderAppearancePlaylistItemRowHeight_valueChanged(const int value) const {
    ui->labelAppearancePlaylistItemRowHeightValue->setText(QString::number(value) + "px");
    mainWindow->setPlaylistRowHeight(value);
}

void settingsWindow::on_sliderAppearancePlaylistRowHeight_valueChanged(const int value) const {
    ui->labelAppearancePlaylistRowHeightValue->setText(QString::number(value) + "px");
    mainWindow->setPlaylistsRowHeight(value);
}

void settingsWindow::on_sliderAppearanceInfoRowHeight_valueChanged(const int value) const {
    ui->labelAppearanceInfoRowHeightValue->setText(QString::number(value) + "px");
    mainWindow->setInfoRowHeight(value);
}

void settingsWindow::on_sliderAppearanceSamplesRowHeight_valueChanged(const int value) const {
    ui->labelAppearanceSamplesRowHeightValue->setText(QString::number(value) + "px");
    mainWindow->setSamplesRowHeight(value);
}

void settingsWindow::on_sliderAppearanceInstrumentsRowHeight_valueChanged(const int value) const {
    ui->labelAppearanceInstrumentsRowHeightValue->setText(QString::number(value) + "px");
    mainWindow->setInstrumentsRowHeight(value);
}

void settingsWindow::updateColorButtons() const {
    QString qss = QString("background-color: %1").arg(mainWindow->getColorMain());
    ui->buttonAppearanceMainColor->setStyleSheet(qss);

    qss = QString("background-color: %1").arg(mainWindow->getColorBackground());
    ui->buttonAppearanceBackgroundColor->setStyleSheet(qss);

    qss = QString("background-color: %1").arg(mainWindow->getColorBehindBackground());
    ui->buttonAppearanceBehindBackgroundColor->setStyleSheet(qss);

    qss = QString("background-color: %1").arg(mainWindow->getColorMainText());
    ui->buttonAppearanceMainTextColor->setStyleSheet(qss);

    qss = QString("background-color: %1").arg(mainWindow->getColorSelection());
    ui->buttonAppearanceSelectionColor->setStyleSheet(qss);

    qss = QString("background-color: %1").arg(mainWindow->getColorDimmedText());
    ui->buttonAppearanceDimmedTextColor->setStyleSheet(qss);

    qss = QString("background-color: %1").arg(mainWindow->getColorMedium());
    ui->buttonAppearanceMediumColor->setStyleSheet(qss);

    qss = QString("background-color: %1").arg(mainWindow->getColorButton());
    ui->buttonAppearanceButtonColor->setStyleSheet(qss);

    qss = QString("background-color: %1").arg(mainWindow->getColorMainHover());
    ui->buttonAppearanceMainHoverColor->setStyleSheet(qss);

    qss = QString("background-color: %1").arg(mainWindow->getColorButtonHover());
    ui->buttonAppearanceButtonHoverColor->setStyleSheet(qss);

    qss = QString("background-color: %1").arg(mainWindow->getColorVisualizerTop());
    ui->buttonVuMeterTopColor->setStyleSheet(qss);

    qss = QString("background-color: %1").arg(mainWindow->getColorVisualizerBottom());
    ui->buttonVuMeterBottomColor->setStyleSheet(qss);

    qss = QString("background-color: %1").arg(mainWindow->getColorVisualizerMiddle());
    ui->buttonVuMeterMiddleColor->setStyleSheet(qss);

    qss = QString("background-color: %1").arg(mainWindow->getColorVisualizerPeakColor());
    ui->buttonVuMeterPeakColor->setStyleSheet(qss);

    qss = QString("background-color: %1").arg(mainWindow->getEffect()->getReflectionColor());
    ui->buttonReflectionColor->setStyleSheet(qss);

    qss = QString("background-color: %1").arg(mainWindow->getEffect()->getRotatingObjectColor());
    ui->buttonRotatingObjectMaterialColor->setStyleSheet(qss);

    qss = QString("background-color: %1").arg(mainWindow->getEffect()->getRotatingObjectColorWireframe());
    ui->buttonRotatingObjectWireframeColor->setStyleSheet(qss);

    qss = QString("background-color: %1").arg(mainWindow->getColorVisualizerBackground());
    ui->buttonVisualizerBackgroundColor->setStyleSheet(qss);
}

void settingsWindow::on_sliderScrollerAmplitude_valueChanged(const int value) const {
    mainWindow->getEffect()->setAmplitude(value);
    ui->labelScrollerAmplitudeValue->setText(QString::number(value));
}

void settingsWindow::on_sliderScrollerFrequency_valueChanged(const int value) const {
    mainWindow->getEffect()->setSinusFrequency(value / 10000.0f);
    ui->labelScrollerFrequencyValue->setText(QString::number(value / 10000.0f));
}

void settingsWindow::on_sliderScrollerSinusSpeed_valueChanged(const int value) const {
    mainWindow->getEffect()->setSinusSpeed(value / 100.0f);
    ui->labelScrollerSinusSpeedValue->setText(QString::number(value / 100.0f));
}

void settingsWindow::on_sliderScrollerScrollSpeed_valueChanged(const int value) const {
    mainWindow->getEffect()->setScrollSpeed(value);
    ui->labelScrollerScrollSpeedValue->setText(QString::number(value));
}

void settingsWindow::on_sliderRotatingObjectFocalLength_valueChanged(const int value) const {
    mainWindow->getEffect()->setRotatingObjectFocalLength(value);
    ui->labelRotatingObjectFocalLengthValue->setText(QString::number(static_cast<int>(value / 500.0 * 100)));
}

void settingsWindow::on_sliderRotatingObjectOrbitSize_valueChanged(const int value) const {
    mainWindow->getEffect()->setRotatingObjectOrbitSize(value);
    ui->labelRotatingObjectOrbitSizeValue->setText(QString::number(value));
}

void settingsWindow::on_sliderRotatingObjectOrbitSpeed_valueChanged(const int value) const {
    mainWindow->getEffect()->setRotatingObjectOrbitSpeed(value);
    ui->labelRotatingObjectOrbitSpeedValue->setText(QString::number(value));
}

void settingsWindow::on_sliderRotatingObjectModelSize_valueChanged(const int value) const {
    mainWindow->getEffect()->setRotatingObjectSize(value);
    ui->labelRotatingObjectModelSizeValue->setText(QString::number(value));
}

void settingsWindow::on_sliderScrollerFontXScale_valueChanged(const int value) const {
    mainWindow->getEffect()->setFontScaleX(value);
    ui->labelScrollerFontXScaleValue->setText(QString::number(value));
}

void settingsWindow::on_sliderScrollerFontYScale_valueChanged(const int value) const {
    mainWindow->getEffect()->setFontScaleY(value);
    ui->labelScrollerFontYScaleValue->setText(QString::number(value));
}

void settingsWindow::on_buttonVuMeterPeakColor_clicked() {
    const QColor oldColor(mainWindow->getColorVisualizerPeakColor());

    if (const QColor newColor = QColorDialog::getColor(oldColor, this, "Select color");
        newColor.isValid()) {
        mainWindow->setColorVisualizerPeakColor(newColor.name());

        const QString qss = QString("background-color: %1").arg(newColor.name());
        ui->buttonVuMeterPeakColor->setStyleSheet(qss);
    }
}

void settingsWindow::on_checkBoxVuMeterPeaks_toggled(const bool isChecked) const {
    mainWindow->getEffect()->setVuMeterPeaksEnabled(isChecked);
    ui->checkBoxVuMeterPeaks->setIcon(mainWindow->icons[isChecked ? "checkbox-on" : "checkbox-off"]);

    mainWindow->setVuMeterPeaksEnabled(isChecked);
    ui->labelVuMeterPeakColor->setEnabled(isChecked);
    ui->buttonVuMeterPeakColor->setEnabled(isChecked);
    ui->labelVuMeterPeakHeight->setEnabled(isChecked);
    ui->sliderVuMeterPeakHeight->setEnabled(isChecked);
    ui->labelVuMeterPeakHeightValue->setEnabled(isChecked);
}

void settingsWindow::on_sliderVuMeterPeakHeight_valueChanged(const int value) const {
    mainWindow->setVuMeterPeaksHeight(value);
    ui->labelVuMeterPeakHeightValue->setText(QString::number(value));
}

void settingsWindow::on_sliderVuMeterWidth_valueChanged(const int value) const {
    mainWindow->getEffect()->setVuMeterWidth(value);
    ui->labelVuMeterWidthValue->setText(QString::number(value) + "%");
}

void settingsWindow::on_sliderScrollerVerticalPosition_valueChanged(const int value) const {
    mainWindow->getEffect()->setVerticalScrollPosition(value);
    ui->labelScrollerVerticalPositionValue->setText(QString::number(value));
}

void settingsWindow::on_checkBoxReflectionEnabled_toggled(const bool isChecked) const {
    mainWindow->getEffect()->setReflectionEnabled(isChecked);

    if (isChecked) {
        ui->checkBoxReflectionEnabled->setIcon(mainWindow->icons["checkbox-on"]);
        ui->labelReflectionColor->setEnabled(true);
        ui->buttonReflectionColor->setEnabled(true);
        ui->labelReflectionOpacity->setEnabled(true);
        ui->sliderReflectionOpacity->setEnabled(true);
        ui->labelReflectionOpacityValue->setEnabled(true);
    } else {
        ui->checkBoxReflectionEnabled->setIcon(mainWindow->icons["checkbox-off"]);
        ui->labelReflectionColor->setEnabled(false);
        ui->buttonReflectionColor->setEnabled(false);
        ui->labelReflectionOpacity->setEnabled(false);
        ui->sliderReflectionOpacity->setEnabled(false);
        ui->labelReflectionOpacityValue->setEnabled(false);
    }
}

void settingsWindow::on_checkBoxStarsEnabled_toggled(const bool isChecked) const {
    mainWindow->getEffect()->setStarsEnabled(isChecked);

    if (isChecked) {
        ui->checkBoxStarsEnabled->setIcon(mainWindow->icons["checkbox-on"]);
        ui->labelStarfieldAmount->setEnabled(true);
        ui->sliderStarfieldAmount->setEnabled(true);
        ui->labelStarfieldAmountValue->setEnabled(true);
        ui->sliderStarfieldSpeed->setEnabled(true);
        ui->labelStarfieldSpeed->setEnabled(true);
        ui->labelStarfieldSpeedValue->setEnabled(true);
        ui->comboBoxStarfieldDirection->setEnabled(true);
        ui->labelStarfieldDirection->setEnabled(true);
    } else {
        ui->checkBoxStarsEnabled->setIcon(mainWindow->icons["checkbox-off"]);
        ui->labelStarfieldAmount->setEnabled(false);
        ui->sliderStarfieldAmount->setEnabled(false);
        ui->labelStarfieldAmountValue->setEnabled(false);
        ui->sliderStarfieldSpeed->setEnabled(false);
        ui->labelStarfieldSpeed->setEnabled(false);
        ui->labelStarfieldSpeedValue->setEnabled(false);
        ui->comboBoxStarfieldDirection->setEnabled(false);
        ui->labelStarfieldDirection->setEnabled(false);
    }
}

void settingsWindow::on_buttonReflectionColor_clicked() {
    const QColor oldColor(mainWindow->getEffect()->getReflectionColor());

    if (const QColor newColor = QColorDialog::getColor(oldColor, this, "Select color");
        newColor.isValid()) {
        mainWindow->getEffect()->setScrollerReflectionColor(newColor.name());

        const QString qss = QString("background-color: %1").arg(mainWindow->getEffect()->getReflectionColor());
        ui->buttonReflectionColor->setStyleSheet(qss);
    }
}

void settingsWindow::on_buttonRotatingObjectMaterialColor_clicked() {
    const QColor oldColor(mainWindow->getEffect()->getRotatingObjectColor());

    if (const QColor newColor = QColorDialog::getColor(oldColor, this, "Select color");
        newColor.isValid()) {
        mainWindow->getEffect()->setRotatingObjectColor(newColor.name());

        const QString qss = QString("background-color: %1").arg(mainWindow->getEffect()->getRotatingObjectColor());
        ui->buttonRotatingObjectMaterialColor->setStyleSheet(qss);
    }
}

void settingsWindow::on_buttonRotatingObjectWireframeColor_clicked() {
    const QColor oldColor(mainWindow->getEffect()->getRotatingObjectColorWireframe());

    if (const QColor newColor = QColorDialog::getColor(oldColor, this, "Select color");
        newColor.isValid()) {
        mainWindow->getEffect()->setRotatingObjectColorWireframe(newColor.name());

        const QString qss = QString("background-color: %1").arg(
            mainWindow->getEffect()->getRotatingObjectColorWireframe());
        ui->buttonRotatingObjectWireframeColor->setStyleSheet(qss);
    }
}

void settingsWindow::loadBitmapFontScroller(const QString &file) const {
    ui->albumGridScrollerFont->setVisible(false);
    mainWindow->getEffect()->setScrollerFont(file);

    const int extensionPos = file.lastIndexOf('.');
    const QString thumb(file.left(extensionPos) + ".thumb.png");
    ui->buttonScrollerFontImage->setIcon(QIcon(thumb));
}

void settingsWindow::loadBitmapFontPrinter(const QString &file) const {
    ui->albumGridPrinterFont->setVisible(false);
    mainWindow->getEffect()->setPrinterFont(file);

    const int extensionPos = file.lastIndexOf('.');
    const QString thumb(file.left(extensionPos) + ".thumb.png");
    ui->buttonPrinterFontImage->setIcon(QIcon(thumb));
}

void settingsWindow::on_sliderReflectionOpacity_valueChanged(const int value) const {
    mainWindow->getEffect()->setReflectionOpacity(value);
    ui->labelReflectionOpacityValue->setText(QString::number(value) + "%");
}

void settingsWindow::on_sliderVuMeterOpacity_valueChanged(const int value) const {
    mainWindow->getEffect()->setVuMeterOpacity(value);
    ui->labelVuMeterOpacityValue->setText(QString::number(value) + "%");
}

void settingsWindow::on_sliderPrinterFontXScale_valueChanged(const int value) const {
    mainWindow->getEffect()->setPrinterFontScaleX(value);
    ui->labelPrinterFontXScaleValue->setText(QString::number(value));
}

void settingsWindow::on_sliderPrinterFontYScale_valueChanged(const int value) const {
    mainWindow->getEffect()->setPrinterFontScaleY(value);
    ui->labelPrinterFontYScaleValue->setText(QString::number(value));
}

void settingsWindow::on_checkBoxOnlyOneInstance_toggled(const bool isChecked) const {
    mainWindow->setAllowOnlyOneInstanceEnabled(isChecked);
    ui->checkBoxEnqueueItems->setEnabled(isChecked);

    if (ui->checkBoxOnlyOneInstance->isChecked()) {
        ui->checkBoxOnlyOneInstance->setIcon(mainWindow->icons["checkbox-on"]);
        ui->checkBoxEnqueueItems->setIcon(
            mainWindow->icons[ui->checkBoxEnqueueItems->isChecked() ? "checkbox-on" : "checkbox-off"]);
    } else {
        ui->checkBoxOnlyOneInstance->setIcon(mainWindow->icons["checkbox-off"]);
        ui->checkBoxEnqueueItems->setIcon(
            mainWindow->icons[ui->checkBoxEnqueueItems->isChecked()
                                  ? "checkbox-on-disabled"
                                  : "checkbox-off-disabled"]);
    }
}

void settingsWindow::on_buttonAppearanceSelectionColor_clicked() {
    const QColor oldColor(mainWindow->getColorSelection().left(7));

    if (const QColor newColor = QColorDialog::getColor(oldColor, this, "Select color");
        newColor.isValid()) {
        mainWindow->setColorSelection(newColor.name());

        const QString qss = QString("background-color: %1").arg(newColor.name());
        ui->buttonAppearanceSelectionColor->setStyleSheet(qss);
    }
}

void settingsWindow::on_checkBoxMilliseconds_toggled(const bool isChecked) const {
    mainWindow->setDisplayMilliseconds(isChecked);
    ui->checkBoxMilliseconds->setIcon(mainWindow->icons[isChecked ? "checkbox-on" : "checkbox-off"]);
}

void settingsWindow::on_checkBoxEnqueueItems_toggled(const bool isChecked) const {
    mainWindow->setEnqueueItems(isChecked);
    ui->checkBoxEnqueueItems->setIcon(mainWindow->icons[isChecked ? "checkbox-on" : "checkbox-off"]);
}

void settingsWindow::on_checkBoxShowLoopPoints_toggled(const bool isChecked) const {
    ui->checkBoxShowLoopPoints->setIcon(mainWindow->icons[isChecked ? "checkbox-on" : "checkbox-off"]);
    mainWindow->showCheckBoxLoopPoints(isChecked);
}

void settingsWindow::on_checkBoxVuMeterEnabled_toggled(const bool isChecked) const {
    mainWindow->getEffect()->setVuMeterEnabled(isChecked);

    if (isChecked) {
        ui->checkBoxVuMeterEnabled->setIcon(mainWindow->icons["checkbox-on"]);
        ui->labelVuMeterBottomColor->setEnabled(true);
        ui->labelVuMeterTopColor->setEnabled(true);
        ui->labelVuMeterMiddleColor->setEnabled(true);
        ui->buttonVuMeterTopColor->setEnabled(true);
        ui->buttonVuMeterMiddleColor->setEnabled(true);
        ui->buttonVuMeterBottomColor->setEnabled(true);
        ui->labelVuMeterWidth->setEnabled(true);
        ui->labelVuMeterOpacity->setEnabled(true);
        ui->sliderVuMeterWidth->setEnabled(true);
        ui->sliderVuMeterOpacity->setEnabled(true);
        ui->labelVuMeterWidthValue->setEnabled(true);
        ui->labelVuMeterOpacityValue->setEnabled(true);
        ui->checkBoxVuMeterPeaks->setEnabled(true);
        ui->labelVuMeterPeakColor->setEnabled(true);
        ui->labelVuMeterPeakHeight->setEnabled(true);
        ui->checkBoxVuMeterPeaks->setEnabled(true);
        ui->buttonVuMeterPeakColor->setEnabled(true);
        ui->sliderVuMeterPeakHeight->setEnabled(true);
        ui->labelVuMeterPeakHeightValue->setEnabled(true);
    } else {
        ui->checkBoxVuMeterEnabled->setIcon(mainWindow->icons["checkbox-off"]);
        ui->labelVuMeterBottomColor->setEnabled(false);
        ui->labelVuMeterTopColor->setEnabled(false);
        ui->labelVuMeterMiddleColor->setEnabled(false);
        ui->buttonVuMeterTopColor->setEnabled(false);
        ui->buttonVuMeterMiddleColor->setEnabled(false);
        ui->buttonVuMeterBottomColor->setEnabled(false);
        ui->labelVuMeterWidth->setEnabled(false);
        ui->labelVuMeterOpacity->setEnabled(false);
        ui->sliderVuMeterWidth->setEnabled(false);
        ui->sliderVuMeterOpacity->setEnabled(false);
        ui->labelVuMeterWidthValue->setEnabled(false);
        ui->labelVuMeterOpacityValue->setEnabled(false);
        ui->checkBoxVuMeterPeaks->setEnabled(false);
        ui->labelVuMeterPeakColor->setEnabled(false);
        ui->labelVuMeterPeakHeight->setEnabled(false);
        ui->checkBoxVuMeterPeaks->setEnabled(false);
        ui->buttonVuMeterPeakColor->setEnabled(false);
        ui->sliderVuMeterPeakHeight->setEnabled(false);
        ui->labelVuMeterPeakHeightValue->setEnabled(false);
    }
}

void settingsWindow::on_checkBoxScrollerEnabled_toggled(const bool isChecked) const {
    mainWindow->getEffect()->setScrollerEnabled(isChecked);

    if (isChecked) {
        ui->checkBoxScrollerEnabled->setIcon(mainWindow->icons["checkbox-on"]);
        ui->labelScrollerAmplitude->setEnabled(true);
        ui->sliderScrollerAmplitude->setEnabled(true);
        ui->labelScrollerAmplitudeValue->setEnabled(true);
        ui->labelScrollerFrequency->setEnabled(true);
        ui->sliderScrollerFrequency->setEnabled(true);
        ui->labelScrollerFrequencyValue->setEnabled(true);
        ui->labelScrollerSinusSpeed->setEnabled(true);
        ui->sliderScrollerSinusSpeed->setEnabled(true);
        ui->labelScrollerSinusSpeedValue->setEnabled(true);
        ui->labelScrollerScrollSpeed->setEnabled(true);
        ui->sliderScrollerScrollSpeed->setEnabled(true);
        ui->labelScrollerScrollSpeedValue->setEnabled(true);
        ui->labelScrollerVerticalPosition->setEnabled(true);
        ui->sliderScrollerVerticalPosition->setEnabled(true);
        ui->labelScrollerVerticalPositionValue->setEnabled(true);
        ui->labelScrollerFontXScale->setEnabled(true);
        ui->sliderScrollerFontXScale->setEnabled(true);
        ui->labelScrollerFontXScaleValue->setEnabled(true);
        ui->labelScrollerFontYScale->setEnabled(true);
        ui->sliderScrollerFontYScale->setEnabled(true);
        ui->labelScrollerFontYScaleValue->setEnabled(true);
        ui->checkBoxScrollerSinusFontScaling->setEnabled(true);
        ui->checkBoxScrollerCustomTextEnabled->setEnabled(true);

        if (ui->checkBoxScrollerCustomTextEnabled->isChecked())
            ui->textEditScrollerCustomText->setEnabled(true);
        else {
            ui->textEditScrollerCustomText->setEnabled(false);
        }
    } else {
        ui->checkBoxScrollerEnabled->setIcon(mainWindow->icons["checkbox-off"]);
        ui->labelScrollerAmplitude->setEnabled(false);
        ui->sliderScrollerAmplitude->setEnabled(false);
        ui->labelScrollerAmplitudeValue->setEnabled(false);
        ui->labelScrollerFrequency->setEnabled(false);
        ui->sliderScrollerFrequency->setEnabled(false);
        ui->labelScrollerFrequencyValue->setEnabled(false);
        ui->labelScrollerSinusSpeed->setEnabled(false);
        ui->sliderScrollerSinusSpeed->setEnabled(false);
        ui->labelScrollerSinusSpeedValue->setEnabled(false);
        ui->labelScrollerScrollSpeed->setEnabled(false);
        ui->sliderScrollerScrollSpeed->setEnabled(false);
        ui->labelScrollerScrollSpeedValue->setEnabled(false);
        ui->labelScrollerVerticalPosition->setEnabled(false);
        ui->sliderScrollerVerticalPosition->setEnabled(false);
        ui->labelScrollerVerticalPositionValue->setEnabled(false);
        ui->labelScrollerFontXScale->setEnabled(false);
        ui->sliderScrollerFontXScale->setEnabled(false);
        ui->labelScrollerFontXScaleValue->setEnabled(false);
        ui->labelScrollerFontYScale->setEnabled(false);
        ui->sliderScrollerFontYScale->setEnabled(false);
        ui->labelScrollerFontYScaleValue->setEnabled(false);
        ui->checkBoxScrollerSinusFontScaling->setEnabled(false);
        ui->checkBoxScrollerCustomTextEnabled->setEnabled(false);
        ui->textEditScrollerCustomText->setEnabled(false);
    }
}

void settingsWindow::on_checkBoxPrinterEnabled_toggled(const bool isChecked) const {
    mainWindow->getEffect()->setPrinterEnabled(isChecked);

    if (isChecked) {
        ui->checkBoxPrinterEnabled->setIcon(mainWindow->icons["checkbox-on"]);
        ui->sliderPrinterFontXScale->setEnabled(true);
        ui->sliderPrinterFontYScale->setEnabled(true);
        ui->labelPrinterFontXScale->setEnabled(true);
        ui->labelPrinterFontYScale->setEnabled(true);
        ui->labelPrinterFontXScaleValue->setEnabled(true);
        ui->labelPrinterFontYScaleValue->setEnabled(true);
    } else {
        ui->checkBoxPrinterEnabled->setIcon(mainWindow->icons["checkbox-off"]);
        ui->sliderPrinterFontXScale->setEnabled(false);
        ui->sliderPrinterFontYScale->setEnabled(false);
        ui->labelPrinterFontXScale->setEnabled(false);
        ui->labelPrinterFontYScale->setEnabled(false);
        ui->labelPrinterFontXScaleValue->setEnabled(false);
        ui->labelPrinterFontYScaleValue->setEnabled(false);
    }
}

void settingsWindow::on_sliderStarfieldAmount_valueChanged(const int value) const {
    mainWindow->getEffect()->setNumberOfStars(value);
    ui->labelStarfieldAmountValue->setText(QString::number(value));
}

void settingsWindow::on_sliderStarfieldSpeed_valueChanged(const int value) const {
    mainWindow->getEffect()->setStarSpeed(value);
    ui->labelStarfieldSpeedValue->setText(QString::number(value));
}

void settingsWindow::on_comboBoxStarfieldDirection_textActivated(const QString &arg1) const {
    const QString selected = ui->comboBoxStarfieldDirection->itemData(ui->comboBoxStarfieldDirection->currentIndex()).
            toString();
    mainWindow->getEffect()->setStarsDirection(selected);
}

void settingsWindow::on_comboBoxRotatingObjectModel_textActivated(const QString &arg1) const {
    const QString selected = ui->comboBoxRotatingObjectModel->itemData(ui->comboBoxRotatingObjectModel->currentIndex()).
            toString();
    mainWindow->getEffect()->setRotatingObjectModel(selected);
}

void settingsWindow::on_comboBoxRotatingObjectMaterial_textActivated(const QString &arg1) const {
    const QString selected = ui->comboBoxRotatingObjectMaterial->itemData(
        ui->comboBoxRotatingObjectMaterial->currentIndex()).toString();
    mainWindow->getEffect()->setRotatingObjectMaterial(selected);
}

void settingsWindow::on_checkBoxScrollerSinusFontScaling_toggled(const bool isChecked) const {
    ui->checkBoxScrollerSinusFontScaling->setIcon(mainWindow->icons[isChecked ? "checkbox-on" : "checkbox-off"]);
    mainWindow->getEffect()->setSinusFontScalingEnabled(isChecked);
}

void settingsWindow::on_buttonScrollerFontImage_clicked() const {
    if (ui->albumGridScrollerFont->isHidden()) {
        ui->albumGridScrollerFont->setVisible(true);
    } else {
        ui->albumGridScrollerFont->setVisible(false);
    }
}

void settingsWindow::on_buttonPrinterFontImage_clicked() const {
    if (ui->albumGridPrinterFont->isHidden()) {
        ui->albumGridPrinterFont->setVisible(true);
    } else {
        ui->albumGridPrinterFont->setVisible(false);
    }
}

void settingsWindow::on_sliderVisualizerResolutionWidth_valueChanged(const int value) const {
    mainWindow->getEffect()->setResolutionWidth(value);
    ui->labelVisualizerResolutionWidthValue->setText(QString::number(value));
}

void settingsWindow::on_sliderVisualizerResolutionHeight_valueChanged(const int value) const {
    mainWindow->getEffect()->setResolutionHeight(value);
    ui->labelVisualizerResolutionHeightValue->setText(QString::number(value));
}

void settingsWindow::on_checkBoxVisualizerMaintainAspectRatio_toggled(const bool isChecked) const {
    ui->checkBoxVisualizerMaintainAspectRatio->setIcon(mainWindow->icons[isChecked ? "checkbox-on" : "checkbox-off"]);
    mainWindow->getEffect()->setKeepAspectRatio(isChecked);
}

void settingsWindow::on_sliderRasterBarsAmount_valueChanged(const int value) const {
    mainWindow->getEffect()->setNumberOfRasterBars(value);
    ui->labelRasterBarsAmountValue->setText(QString::number(value));
}

void settingsWindow::on_sliderRasterBarsVerticalSpacing_valueChanged(const int value) const {
    mainWindow->getEffect()->setRasterBarsVerticalSpacing(value);
    ui->labelRasterBarsVerticalSpacingValue->setText(QString::number(value));
}

void settingsWindow::on_sliderRasterBarsHeight_valueChanged(const int value) const {
    mainWindow->getEffect()->setRasterBarsBarHeight(value);
    ui->labelRasterBarsHeightValue->setText(QString::number(value));
}

void settingsWindow::on_sliderRasterBarsSpeed_valueChanged(const int value) const {
    mainWindow->getEffect()->setRasterBarsSpeed(value);
    ui->labelRasterBarsSpeedValue->setText(QString::number(value));
}

void settingsWindow::on_sliderRasterBarsOpacity_valueChanged(const int value) const {
    mainWindow->getEffect()->setRasterBarsOpacity(value);
    ui->labelRasterBarsOpacityValue->setText(QString::number(value));
}

void settingsWindow::on_checkBoxRotatingObjectEnabled_toggled(const bool isChecked) const {
    mainWindow->getEffect()->setRotatingObjectEnabled(isChecked);

    if (isChecked) {
        ui->checkBoxRotatingObjectEnabled->setIcon(mainWindow->icons["checkbox-on"]);
        ui->sliderRotatingObjectOrbitSize->setEnabled(true);
        ui->labelRotatingObjectOrbitSize->setEnabled(true);
        ui->labelRotatingObjectOrbitSizeValue->setEnabled(true);
        ui->sliderRotatingObjectOrbitSpeed->setEnabled(true);
        ui->labelRotatingObjectOrbitSpeed->setEnabled(true);
        ui->labelRotatingObjectOrbitSpeedValue->setEnabled(true);
        ui->sliderRotatingObjectFocalLength->setEnabled(true);
        ui->labelRotatingObjectFocalLengthValue->setEnabled(true);
        ui->labelRotatingObjectFocalLength->setEnabled(true);
        ui->labelRotatingObjectModelSize->setEnabled(true);
        ui->buttonRotatingObjectWireframeColor->setEnabled(true);
        ui->labelRotatingObjectWireframeColor->setEnabled(true);
        ui->labelRotatingObjectMaterialColor->setEnabled(true);
        ui->checkBoxRotatingObjectOrbit->setEnabled(true);
        ui->checkBoxRotatingObjectWireframeEnabled->setEnabled(true);
        ui->comboBoxRotatingObjectMaterial->setEnabled(true);
        ui->sliderRotatingObjectModelSize->setEnabled(true);
        ui->labelRotatingObjectMaterial->setEnabled(true);
        ui->labelRotatingObjectModel->setEnabled(true);
        ui->comboBoxRotatingObjectModel->setEnabled(true);
        ui->buttonRotatingObjectMaterialColor->setEnabled(true);
        ui->labelRotatingObjectModelSizeValue->setEnabled(true);
    } else {
        ui->checkBoxRotatingObjectEnabled->setIcon(mainWindow->icons["checkbox-off"]);
        ui->sliderRotatingObjectOrbitSize->setEnabled(false);
        ui->labelRotatingObjectOrbitSize->setEnabled(false);
        ui->labelRotatingObjectOrbitSizeValue->setEnabled(false);
        ui->sliderRotatingObjectOrbitSpeed->setEnabled(false);
        ui->labelRotatingObjectOrbitSpeed->setEnabled(false);
        ui->labelRotatingObjectOrbitSpeedValue->setEnabled(false);
        ui->sliderRotatingObjectFocalLength->setEnabled(false);
        ui->labelRotatingObjectFocalLengthValue->setEnabled(false);
        ui->labelRotatingObjectFocalLength->setEnabled(false);
        ui->labelRotatingObjectModelSize->setEnabled(false);
        ui->buttonRotatingObjectWireframeColor->setEnabled(false);
        ui->labelRotatingObjectWireframeColor->setEnabled(false);
        ui->labelRotatingObjectMaterialColor->setEnabled(false);
        ui->checkBoxRotatingObjectOrbit->setEnabled(false);
        ui->checkBoxRotatingObjectWireframeEnabled->setEnabled(false);
        ui->comboBoxRotatingObjectMaterial->setEnabled(false);
        ui->sliderRotatingObjectModelSize->setEnabled(false);
        ui->labelRotatingObjectMaterial->setEnabled(false);
        ui->labelRotatingObjectModel->setEnabled(false);
        ui->comboBoxRotatingObjectModel->setEnabled(false);
        ui->buttonRotatingObjectMaterialColor->setEnabled(false);
        ui->labelRotatingObjectModelSizeValue->setEnabled(false);
    }
}

void settingsWindow::on_checkBoxRotatingObjectOrbit_toggled(const bool isChecked) const {
    mainWindow->getEffect()->setRotatingObjectOrbit(isChecked);

    if (isChecked) {
        ui->checkBoxRotatingObjectOrbit->setIcon(mainWindow->icons["checkbox-on"]);
        ui->sliderRotatingObjectOrbitSize->setEnabled(true);
        ui->labelRotatingObjectOrbitSize->setEnabled(true);
        ui->labelRotatingObjectOrbitSizeValue->setEnabled(true);
        ui->sliderRotatingObjectOrbitSpeed->setEnabled(true);
        ui->labelRotatingObjectOrbitSpeed->setEnabled(true);
        ui->labelRotatingObjectOrbitSpeedValue->setEnabled(true);
    } else {
        ui->checkBoxRotatingObjectOrbit->setIcon(mainWindow->icons["checkbox-off"]);
        ui->sliderRotatingObjectOrbitSize->setEnabled(false);
        ui->labelRotatingObjectOrbitSize->setEnabled(false);
        ui->labelRotatingObjectOrbitSizeValue->setEnabled(false);
        ui->sliderRotatingObjectOrbitSpeed->setEnabled(false);
        ui->labelRotatingObjectOrbitSpeed->setEnabled(false);
        ui->labelRotatingObjectOrbitSpeedValue->setEnabled(false);
    }
}

void settingsWindow::on_checkBoxRotatingObjectWireframeEnabled_toggled(const bool isChecked) const {
    mainWindow->getEffect()->setRotatingObjectWireframeEnabled(isChecked);
    ui->checkBoxRotatingObjectWireframeEnabled->setIcon(mainWindow->icons[isChecked ? "checkbox-on" : "checkbox-off"]);
}

void settingsWindow::on_checkBoxRasterBarsEnabled_toggled(const bool isChecked) const {
    mainWindow->getEffect()->setRasterBarsEnabled(isChecked);

    if (isChecked) {
        ui->checkBoxRasterBarsEnabled->setIcon(mainWindow->icons["checkbox-on"]);
        ui->labelRasterBarsAmount->setEnabled(true);
        ui->sliderRasterBarsAmount->setEnabled(true);
        ui->labelRasterBarsAmountValue->setEnabled(true);
        ui->labelRasterBarsHeight->setEnabled(true);
        ui->sliderRasterBarsHeight->setEnabled(true);
        ui->labelRasterBarsHeightValue->setEnabled(true);
        ui->labelRasterBarsVerticalSpacing->setEnabled(true);
        ui->sliderRasterBarsVerticalSpacing->setEnabled(true);
        ui->labelRasterBarsVerticalSpacingValue->setEnabled(true);
        ui->labelRasterBarsSpeed->setEnabled(true);
        ui->sliderRasterBarsSpeed->setEnabled(true);
        ui->labelRasterBarsSpeedValue->setEnabled(true);
        ui->labelRasterBarsOpacity->setEnabled(true);
        ui->sliderRasterBarsOpacity->setEnabled(true);
        ui->labelRasterBarsOpacityValue->setEnabled(true);
    } else {
        ui->checkBoxRasterBarsEnabled->setIcon(mainWindow->icons["checkbox-off"]);
        ui->labelRasterBarsAmount->setEnabled(false);
        ui->sliderRasterBarsAmount->setEnabled(false);
        ui->labelRasterBarsAmountValue->setEnabled(false);
        ui->labelRasterBarsHeight->setEnabled(false);
        ui->sliderRasterBarsHeight->setEnabled(false);
        ui->labelRasterBarsHeightValue->setEnabled(false);
        ui->labelRasterBarsVerticalSpacing->setEnabled(false);
        ui->sliderRasterBarsVerticalSpacing->setEnabled(false);
        ui->labelRasterBarsVerticalSpacingValue->setEnabled(false);
        ui->labelRasterBarsSpeed->setEnabled(false);
        ui->sliderRasterBarsSpeed->setEnabled(false);
        ui->labelRasterBarsSpeedValue->setEnabled(false);
        ui->labelRasterBarsOpacity->setEnabled(false);
        ui->sliderRasterBarsOpacity->setEnabled(false);
        ui->labelRasterBarsOpacityValue->setEnabled(false);
    }
}

void settingsWindow::on_checkBoxScrollerCustomTextEnabled_toggled(const bool isChecked) const {
    mainWindow->getEffect()->setCustomScrolltextEnabled(isChecked);
    ui->checkBoxScrollerCustomTextEnabled->setIcon(mainWindow->icons[isChecked ? "checkbox-on" : "checkbox-off"]);

    ui->textEditScrollerCustomText->setEnabled(isChecked);

    updateScrollText();
}

void settingsWindow::updateScrollText() const {
    mainWindow->getEffect()->setCustomScrolltext(ui->textEditScrollerCustomText->toPlainText());
    mainWindow->updateScrollText();
}

void settingsWindow::updateCheckBoxes() const {
    if (ui->checkBoxOnlyOneInstance->isChecked()) {
        ui->checkBoxOnlyOneInstance->setIcon(mainWindow->icons["checkbox-on"]);
        ui->checkBoxEnqueueItems->setIcon(
            mainWindow->icons[ui->checkBoxEnqueueItems->isChecked() ? "checkbox-on" : "checkbox-off"]);
    } else {
        ui->checkBoxOnlyOneInstance->setIcon(mainWindow->icons["checkbox-off"]);
        ui->checkBoxEnqueueItems->setIcon(mainWindow->icons[ui->checkBoxEnqueueItems->isChecked()
                                                                ? "checkbox-on-disabled"
                                                                : "checkbox-off-disabled"]);
    }

    ui->checkBoxScrollerCustomTextEnabled->setIcon(
        mainWindow->icons[ui->checkBoxScrollerCustomTextEnabled->isChecked() ? "checkbox-on" : "checkbox-off"]);
    ui->checkBoxScrollerSinusFontScaling->setIcon(
        mainWindow->icons[ui->checkBoxScrollerSinusFontScaling->isChecked() ? "checkbox-on" : "checkbox-off"]);
    ui->checkBoxVuMeterPeaks->setIcon(
        mainWindow->icons[ui->checkBoxVuMeterPeaks->isChecked() ? "checkbox-on" : "checkbox-off"]);
    ui->checkBoxReflectionEnabled->setIcon(
        mainWindow->icons[ui->checkBoxReflectionEnabled->isChecked() ? "checkbox-on" : "checkbox-off"]);
    ui->checkBoxScrollerEnabled->setIcon(
        mainWindow->icons[ui->checkBoxScrollerEnabled->isChecked() ? "checkbox-on" : "checkbox-off"]);
    ui->checkBoxRasterBarsEnabled->setIcon(
        mainWindow->icons[ui->checkBoxRasterBarsEnabled->isChecked() ? "checkbox-on" : "checkbox-off"]);
    ui->checkBoxRotatingObjectEnabled->setIcon(
        mainWindow->icons[ui->checkBoxRotatingObjectEnabled->isChecked() ? "checkbox-on" : "checkbox-off"]);
    ui->checkBoxRotatingObjectWireframeEnabled->setIcon(
        mainWindow->icons[ui->checkBoxRotatingObjectWireframeEnabled->isChecked() ? "checkbox-on" : "checkbox-off"]);
    ui->checkBoxRotatingObjectOrbit->setIcon(
        mainWindow->icons[ui->checkBoxRotatingObjectOrbit->isChecked() ? "checkbox-on" : "checkbox-off"]);
    ui->checkBoxPrinterEnabled->setIcon(
        mainWindow->icons[ui->checkBoxPrinterEnabled->isChecked() ? "checkbox-on" : "checkbox-off"]);
    ui->checkBoxStarsEnabled->setIcon(
        mainWindow->icons[ui->checkBoxStarsEnabled->isChecked() ? "checkbox-on" : "checkbox-off"]);
    ui->checkBoxVisualizerMaintainAspectRatio->setIcon(
        mainWindow->icons[ui->checkBoxVisualizerMaintainAspectRatio->isChecked() ? "checkbox-on" : "checkbox-off"]);
    ui->checkBoxVuMeterEnabled->setIcon(
        mainWindow->icons[ui->checkBoxVuMeterEnabled->isChecked() ? "checkbox-on" : "checkbox-off"]);

    if (ui->checkBoxSystray->isChecked()) {
        ui->checkBoxSystray->setIcon(mainWindow->icons["checkbox-on"]);
        ui->checkBoxMinimizeToSystray->setIcon(
            mainWindow->icons[ui->checkBoxMinimizeToSystray->isChecked() ? "checkbox-on" : "checkbox-off"]);
    } else {
        ui->checkBoxSystray->setIcon(mainWindow->icons["checkbox-off"]);
        ui->checkBoxMinimizeToSystray->setIcon(
            mainWindow->icons[ui->checkBoxMinimizeToSystray->isChecked()
                                  ? "checkbox-on-disabled"
                                  : "checkbox-off-disabled"]);
    }

    ui->checkBoxMenuBarHidden->setIcon(
        mainWindow->icons[ui->checkBoxMenuBarHidden->isChecked() ? "checkbox-on" : "checkbox-off"]);
    ui->checkBoxNormalizer->setIcon(
        mainWindow->icons[ui->checkBoxNormalizer->isChecked() ? "checkbox-on" : "checkbox-off"]);
    ui->checkBoxReverb->setIcon(mainWindow->icons[ui->checkBoxReverb->isChecked() ? "checkbox-on" : "checkbox-off"]);
    ui->checkBoxDefaultAudioLevel->setIcon(
        mainWindow->icons[ui->checkBoxDefaultAudioLevel->isChecked() ? "checkbox-on" : "checkbox-off"]);
    ui->checkBoxMilliseconds->setIcon(
        mainWindow->icons[ui->checkBoxMilliseconds->isChecked() ? "checkbox-on" : "checkbox-off"]);
    ui->checkBoxShowLoopPoints->setIcon(
        mainWindow->icons[ui->checkBoxShowLoopPoints->isChecked() ? "checkbox-on" : "checkbox-off"]);
    ui->checkBoxDefaultTrackLength->setIcon(
        mainWindow->icons[ui->checkBoxDefaultTrackLength->isChecked() ? "checkbox-on" : "checkbox-off"]);
    ui->checkBoxStartWithCleanDefaultPlaylist->setIcon(
        mainWindow->icons[ui->checkBoxStartWithCleanDefaultPlaylist->isChecked() ? "checkbox-on" : "checkbox-off"]);

    ui->checkBoxAdPlugContinuousPlayback->setIcon(
        mainWindow->icons[ui->checkBoxAdPlugContinuousPlayback->isChecked() ? "checkbox-on" : "checkbox-off"]);
    ui->checkBoxAsapContinuousPlayback->setIcon(
        mainWindow->icons[ui->checkBoxAsapContinuousPlayback->isChecked() ? "checkbox-on" : "checkbox-off"]);
    ui->checkBoxAtariAudioContinuousPlayback->setIcon(
        mainWindow->icons[ui->checkBoxAtariAudioContinuousPlayback->isChecked()
                              ? "checkbox-on"
                              : "checkbox-off"]);
    ui->checkBoxFluidsynthContinuousPlayback->setIcon(
        mainWindow->icons[ui->checkBoxFluidsynthContinuousPlayback->isChecked() ? "checkbox-on" : "checkbox-off"]);
    ui->checkBoxFurnaceContinuousPlayback->setIcon(
        mainWindow->icons[ui->checkBoxFurnaceContinuousPlayback->isChecked() ? "checkbox-on" : "checkbox-off"]);
    ui->checkBoxGameMusicEmuContinuousPlayback->setIcon(
        mainWindow->icons[ui->checkBoxGameMusicEmuContinuousPlayback->isChecked() ? "checkbox-on" : "checkbox-off"]);
    ui->checkBoxHighlyExperimentalContinuousPlayback->setIcon(
        mainWindow->icons[ui->checkBoxHighlyExperimentalContinuousPlayback->isChecked()
                              ? "checkbox-on"
                              : "checkbox-off"]);
    ui->checkBoxHighlyQuixoticContinuousPlayback->setIcon(
        mainWindow->icons[ui->checkBoxHighlyQuixoticContinuousPlayback->isChecked() ? "checkbox-on" : "checkbox-off"]);
    ui->checkBoxHighlyTheoreticalContinuousPlayback->setIcon(
        mainWindow->icons[ui->checkBoxHighlyTheoreticalContinuousPlayback->isChecked()
                              ? "checkbox-on"
                              : "checkbox-off"]);
    ui->checkBoxHivelyTrackerContinuousPlayback->setIcon(
        mainWindow->icons[ui->checkBoxHivelyTrackerContinuousPlayback->isChecked() ? "checkbox-on" : "checkbox-off"]);
    ui->checkBoxJaytraxContinuousPlayback->setIcon(
        mainWindow->icons[ui->checkBoxJaytraxContinuousPlayback->isChecked() ? "checkbox-on" : "checkbox-off"]);
    ui->checkBoxKlystronContinuousPlayback->setIcon(
        mainWindow->icons[ui->checkBoxKlystronContinuousPlayback->isChecked() ? "checkbox-on" : "checkbox-off"]);
    ui->checkBoxLazyusf2ContinuousPlayback->setIcon(
        mainWindow->icons[ui->checkBoxLazyusf2ContinuousPlayback->isChecked() ? "checkbox-on" : "checkbox-off"]);
    ui->checkBoxLibkssContinuousPlayback->setIcon(
        mainWindow->icons[ui->checkBoxLibkssContinuousPlayback->isChecked() ? "checkbox-on" : "checkbox-off"]);
    ui->checkBoxLibopenmptAmigaResampler->setIcon(
        mainWindow->icons[ui->checkBoxLibopenmptAmigaResampler->isChecked() ? "checkbox-on" : "checkbox-off"]);
    ui->checkBoxLibopenmptContinuousPlayback->setIcon(
        mainWindow->icons[ui->checkBoxLibopenmptContinuousPlayback->isChecked() ? "checkbox-on" : "checkbox-off"]);
    ui->checkBoxLibsidplayfpContinuousPlayback->setIcon(
        mainWindow->icons[ui->checkBoxLibsidplayfpContinuousPlayback->isChecked() ? "checkbox-on" : "checkbox-off"]);
    ui->checkBoxLibsidplayfpHvscFilesEnabled->setIcon(
        mainWindow->icons[ui->checkBoxLibsidplayfpHvscFilesEnabled->isChecked()
                              ? "checkbox-on"
                              : "checkbox-off"]);
    ui->checkBoxLibvgmContinuousPlayback->setIcon(
        mainWindow->icons[ui->checkBoxLibvgmContinuousPlayback->isChecked() ? "checkbox-on" : "checkbox-off"]);
    ui->checkBoxLibxmpContinuousPlayback->setIcon(
        mainWindow->icons[ui->checkBoxLibxmpContinuousPlayback->isChecked() ? "checkbox-on" : "checkbox-off"]);
    ui->checkBoxMdxminiCustomPdxDir->setIcon(
        mainWindow->icons[ui->checkBoxMdxminiCustomPdxDir->isChecked() ? "checkbox-on" : "checkbox-off"]);
    ui->checkBoxMdxminiContinuousPlayback->setIcon(
        mainWindow->icons[ui->checkBoxMdxminiContinuousPlayback->isChecked() ? "checkbox-on" : "checkbox-off"]);
    ui->checkBoxUadeContinuousPlayback->setIcon(
        mainWindow->icons[ui->checkBoxUadeContinuousPlayback->isChecked() ? "checkbox-on" : "checkbox-off"]);
    ui->checkBoxUadeFilterEmu->setIcon(
        mainWindow->icons[ui->checkBoxUadeFilterEmu->isChecked() ? "checkbox-on" : "checkbox-off"]);
    ui->checkBoxUadeSilenceTimeout->setIcon(
        mainWindow->icons[ui->checkBoxUadeSilenceTimeout->isChecked() ? "checkbox-on" : "checkbox-off"]);
    ui->checkBoxUadeSongLengths->setIcon(
        mainWindow->icons[ui->checkBoxUadeSongLengths->isChecked() ? "checkbox-on" : "checkbox-off"]);
    ui->checkBoxVgmstreamContinuousPlayback->setIcon(
        mainWindow->icons[ui->checkBoxVgmstreamContinuousPlayback->isChecked() ? "checkbox-on" : "checkbox-off"]);
    ui->checkBoxVio2sfContinuousPlayback->setIcon(
        mainWindow->icons[ui->checkBoxVio2sfContinuousPlayback->isChecked() ? "checkbox-on" : "checkbox-off"]);
    ui->checkBoxZxtuneContinuousPlayback->setIcon(
        mainWindow->icons[ui->checkBoxZxtuneContinuousPlayback->isChecked() ? "checkbox-on" : "checkbox-off"]);
}

void settingsWindow::forceUpdateToSliders() const {
    on_sliderVuMeterOpacity_valueChanged(ui->sliderVuMeterOpacity->value());
    on_sliderScrollerAmplitude_valueChanged(ui->sliderScrollerAmplitude->value());
    on_sliderScrollerFrequency_valueChanged(ui->sliderScrollerFrequency->value());
    on_sliderScrollerSinusSpeed_valueChanged(ui->sliderScrollerSinusSpeed->value());
    on_sliderScrollerScrollSpeed_valueChanged(ui->sliderScrollerScrollSpeed->value());
    on_sliderScrollerVerticalPosition_valueChanged(ui->sliderScrollerVerticalPosition->value());
    on_sliderScrollerFontXScale_valueChanged(ui->sliderScrollerFontXScale->value());
    on_sliderScrollerFontYScale_valueChanged(ui->sliderScrollerFontYScale->value());
    on_sliderPrinterFontXScale_valueChanged(ui->sliderPrinterFontXScale->value());
    on_sliderPrinterFontYScale_valueChanged(ui->sliderPrinterFontYScale->value());
    on_sliderVuMeterPeakHeight_valueChanged(ui->sliderVuMeterPeakHeight->value());
    on_sliderReflectionOpacity_valueChanged(ui->sliderReflectionOpacity->value());
    on_sliderAppearancePlaylistRowHeight_valueChanged(ui->sliderAppearancePlaylistRowHeight->value());
    on_sliderAppearancePlaylistItemRowHeight_valueChanged(ui->sliderAppearancePlaylistItemRowHeight->value());
    on_sliderAppearanceInfoRowHeight_valueChanged(ui->sliderAppearanceInfoRowHeight->value());
    on_sliderAppearanceSamplesRowHeight_valueChanged(ui->sliderAppearanceSamplesRowHeight->value());
    on_sliderAppearanceInstrumentsRowHeight_valueChanged(ui->sliderAppearanceInstrumentsRowHeight->value());
    on_sliderAppearanceNowPlayingFontSize_valueChanged(ui->sliderAppearanceNowPlayingFontSize->value());
    on_sliderDefaultAudioLevel_valueChanged(ui->sliderDefaultAudioLevel->value());
    on_sliderNormalizerFadeTime_valueChanged(ui->sliderNormalizerFadeTime->value());
    on_sliderNormalizerMaxAmp_valueChanged(ui->sliderNormalizerMaxAmp->value());
    on_sliderNormalizerThreshold_valueChanged(ui->sliderNormalizerThreshold->value());
    on_sliderStarfieldAmount_valueChanged(ui->sliderStarfieldAmount->value());
    on_sliderStarfieldSpeed_valueChanged(ui->sliderStarfieldSpeed->value());
    on_sliderVisualizerResolutionWidth_valueChanged(ui->sliderVisualizerResolutionWidth->value());
    on_sliderVisualizerResolutionHeight_valueChanged(ui->sliderVisualizerResolutionHeight->value());
    on_sliderRasterBarsHeight_valueChanged(ui->sliderRasterBarsHeight->value());
    on_sliderRasterBarsSpeed_valueChanged(ui->sliderRasterBarsSpeed->value());
    on_sliderRasterBarsOpacity_valueChanged(ui->sliderRasterBarsOpacity->value());
    on_sliderRasterBarsVerticalSpacing_valueChanged(ui->sliderRasterBarsVerticalSpacing->value());
    on_sliderRasterBarsAmount_valueChanged(ui->sliderRasterBarsAmount->value());
    on_sliderRotatingObjectFocalLength_valueChanged(ui->sliderRotatingObjectFocalLength->value());
    on_sliderRotatingObjectModelSize_valueChanged(ui->sliderRotatingObjectModelSize->value());
}

void settingsWindow::on_checkBoxOnlyOneInstance_clicked() const {
    QMessageBox msgBox;
    msgBox.setText("You need to close all instances of BZR Player for this setting to have effect");
    msgBox.exec();
}

void settingsWindow::on_checkBoxSystray_toggled(const bool isChecked) const {
    ui->checkBoxMinimizeToSystray->setEnabled(isChecked);
    mainWindow->setSystrayOnMinimizeEnabled(isChecked);

    if (isChecked) {
        ui->checkBoxSystray->setIcon(mainWindow->icons["checkbox-on"]);
        ui->checkBoxMinimizeToSystray->setIcon(
            mainWindow->icons[ui->checkBoxMinimizeToSystray->isChecked() ? "checkbox-on" : "checkbox-off"]);
    } else {
        ui->checkBoxSystray->setIcon(mainWindow->icons["checkbox-off"]);
        ui->checkBoxMinimizeToSystray->setIcon(
            mainWindow->icons[ui->checkBoxMinimizeToSystray->isChecked()
                                  ? "checkbox-on-disabled"
                                  : "checkbox-off-disabled"]);
    }
}

void settingsWindow::on_checkBoxMinimizeToSystray_toggled(const bool isChecked) const {
    ui->checkBoxMinimizeToSystray->setIcon(mainWindow->icons[isChecked ? "checkbox-on" : "checkbox-off"]);
}

void settingsWindow::on_checkBoxMenuBarHidden_toggled(const bool isChecked) const {
    ui->checkBoxMenuBarHidden->setIcon(mainWindow->icons[isChecked ? "checkbox-on" : "checkbox-off"]);
}

void settingsWindow::on_sliderAppearanceNowPlayingFontSize_valueChanged(const int value) const {
    ui->labelAppearanceNowPlayingFontSizeValue->setText(QString::number(value) + "px");
    mainWindow->setNowPlayingFontSize(value);
}

void settingsWindow::on_checkBoxDefaultTrackLength_toggled(const bool isChecked) const {
    ui->sliderDefaultTrackLength->setEnabled(isChecked);
    ui->labelDefaultTrackLengthValue->setEnabled(isChecked);
    ui->checkBoxDefaultTrackLength->setIcon(mainWindow->icons[isChecked ? "checkbox-on" : "checkbox-off"]);
}

void settingsWindow::on_checkBoxStartWithCleanDefaultPlaylist_toggled(const bool isChecked) const {
    ui->checkBoxStartWithCleanDefaultPlaylist->setIcon(mainWindow->icons[isChecked ? "checkbox-on" : "checkbox-off"]);
}

void settingsWindow::on_sliderDefaultTrackLength_valueChanged(const int value) const {
    ui->labelDefaultTrackLengthValue->setText(QString::number(value) + "m");
    mainWindow->setDefaultTrackLengthValue(value);
}

void settingsWindow::on_checkBoxAdPlugContinuousPlayback_toggled(const bool isChecked) const {
    ui->checkBoxAdPlugContinuousPlayback->setIcon(mainWindow->icons[isChecked ? "checkbox-on" : "checkbox-off"]);
}

void settingsWindow::on_checkBoxAsapContinuousPlayback_toggled(const bool isChecked) const {
    ui->checkBoxAsapContinuousPlayback->setIcon(mainWindow->icons[isChecked ? "checkbox-on" : "checkbox-off"]);
}

void settingsWindow::on_checkBoxAtariAudioContinuousPlayback_toggled(const bool isChecked) const {
    ui->checkBoxAtariAudioContinuousPlayback->setIcon(
        mainWindow->icons[isChecked ? "checkbox-on" : "checkbox-off"]);
}

void settingsWindow::on_checkBoxFluidsynthContinuousPlayback_toggled(const bool isChecked) const {
    ui->checkBoxFluidsynthContinuousPlayback->setIcon(mainWindow->icons[isChecked ? "checkbox-on" : "checkbox-off"]);
}

void settingsWindow::on_checkBoxFurnaceContinuousPlayback_toggled(const bool isChecked) const {
    ui->checkBoxFurnaceContinuousPlayback->setIcon(mainWindow->icons[isChecked ? "checkbox-on" : "checkbox-off"]);
}

void settingsWindow::on_checkBoxGameMusicEmuContinuousPlayback_toggled(const bool isChecked) const {
    ui->checkBoxGameMusicEmuContinuousPlayback->setIcon(mainWindow->icons[isChecked ? "checkbox-on" : "checkbox-off"]);
}

void settingsWindow::on_checkBoxHighlyExperimentalContinuousPlayback_toggled(const bool isChecked) const {
    ui->checkBoxHighlyExperimentalContinuousPlayback->setIcon(
        mainWindow->icons[isChecked ? "checkbox-on" : "checkbox-off"]);
}

void settingsWindow::on_checkBoxHighlyQuixoticContinuousPlayback_toggled(const bool isChecked) const {
    ui->checkBoxHighlyQuixoticContinuousPlayback->setIcon(
        mainWindow->icons[isChecked ? "checkbox-on" : "checkbox-off"]);
}

void settingsWindow::on_checkBoxHighlyTheoreticalContinuousPlayback_toggled(const bool isChecked) const {
    ui->checkBoxHighlyTheoreticalContinuousPlayback->setIcon(
        mainWindow->icons[isChecked ? "checkbox-on" : "checkbox-off"]);
}

void settingsWindow::on_checkBoxHivelyTrackerContinuousPlayback_toggled(const bool isChecked) const {
    ui->checkBoxHivelyTrackerContinuousPlayback->setIcon(mainWindow->icons[isChecked ? "checkbox-on" : "checkbox-off"]);
}

void settingsWindow::on_checkBoxJaytraxContinuousPlayback_toggled(const bool isChecked) const {
    ui->checkBoxJaytraxContinuousPlayback->setIcon(mainWindow->icons[isChecked ? "checkbox-on" : "checkbox-off"]);
}

void settingsWindow::on_checkBoxKlystronContinuousPlayback_toggled(const bool isChecked) const {
    ui->checkBoxKlystronContinuousPlayback->setIcon(mainWindow->icons[isChecked ? "checkbox-on" : "checkbox-off"]);
}

void settingsWindow::on_sliderKlystronOversampling_valueChanged(const int value) const {
    ui->labelKlystronOversamplingValue->setText(QString::number(value));
}

void settingsWindow::on_checkBoxLazyusf2ContinuousPlayback_toggled(const bool isChecked) const {
    ui->checkBoxLazyusf2ContinuousPlayback->setIcon(mainWindow->icons[isChecked ? "checkbox-on" : "checkbox-off"]);
}

void settingsWindow::on_checkBoxLibkssContinuousPlayback_toggled(const bool isChecked) const {
    ui->checkBoxLibkssContinuousPlayback->setIcon(mainWindow->icons[isChecked ? "checkbox-on" : "checkbox-off"]);
}

void settingsWindow::on_checkBoxLibopenmptAmigaResampler_toggled(const bool isChecked) const {
    if (isChecked) {
        ui->checkBoxLibopenmptAmigaResampler->setIcon(mainWindow->icons["checkbox-on"]);
        ui->labelLibopenmptFilter->setEnabled(true);
        ui->comboBoxLibopenmptFilter->setEnabled(true);
    } else {
        ui->checkBoxLibopenmptAmigaResampler->setIcon(mainWindow->icons["checkbox-off"]);
        ui->labelLibopenmptFilter->setEnabled(false);
        ui->comboBoxLibopenmptFilter->setEnabled(false);
    }
}

void settingsWindow::on_checkBoxLibopenmptContinuousPlayback_toggled(const bool isChecked) const {
    ui->checkBoxLibopenmptContinuousPlayback->setIcon(mainWindow->icons[isChecked ? "checkbox-on" : "checkbox-off"]);
}

void settingsWindow::on_sliderLibopenmptStereoSeparation_valueChanged(const int value) const {
    const int valueAdjusted = value / 2;

    ui->sliderLibopenmptStereoSeparation->blockSignals(true);
    ui->sliderLibopenmptStereoSeparation->setValue(valueAdjusted * 2);
    ui->labelLibopenmptStereoSeparationValue->setText(QString::number(valueAdjusted) + "%");
    ui->sliderLibopenmptStereoSeparation->blockSignals(false);
}

void settingsWindow::on_buttonLibsidplayfpHvscFilesBrowse_clicked() {
    const QString startDir = ui->lineEditLibsidplayfpHvscFilesPath->text();

    if (const QString dir = QFileDialog::getExistingDirectory(this, "Choose your HVSC documents folder", startDir);
        !dir.isEmpty()) {
        static const QStringList requiredFiles = {
            PLUGIN_libsidplayfp_HVSC_SONGLENGTHS_FILENAME,
            PLUGIN_libsidplayfp_HVSC_STIL_FILENAME,
            PLUGIN_libsidplayfp_HVSC_BUGLIST_FILENAME
        };

        bool isDirValid = true;

        for (const QString &filename: requiredFiles) {
            if (!QFileInfo::exists(dir + "/" + filename)) {
                isDirValid = false;
                break;
            }
        }

        if (!isDirValid) {
            QMessageBox::warning(this, tr("Invalid HVSC documents folder"),
                                 tr("It must contain the following files:\n%1")
                                 .arg(requiredFiles.join(", ")));
            return;
        }

        setUiLineEditLibsidplayfpHvscFilesPath(dir);
        mainWindow->setHvscFilesPath(dir);
    }
}

void settingsWindow::on_buttonLibsidplayfpHvscFilesDownload_clicked() {
    const QList hvscUrls = {
        QUrl(PLUGIN_libsidplayfp_HVSC_SONGLENGTHS_URL),
        QUrl(PLUGIN_libsidplayfp_HVSC_STIL_URL),
        QUrl(PLUGIN_libsidplayfp_HVSC_BUGLIST_URL)
    };

    ui->buttonLibsidplayfpHvscFilesDownload->setEnabled(true);
    ui->buttonLibsidplayfpHvscFilesDownload->setText("Downloading...");

    mainWindow->filesDownloaderHvsc = new FilesDownloader(hvscUrls, userPath + PLUGIN_libsidplayfp_DIR, this);

    connect(mainWindow->filesDownloaderHvsc, &FilesDownloader::downloadsFinished, this,
            &settingsWindow::downloadHvscFilesComplete);

    mainWindow->filesDownloaderHvsc->downloadFiles();
}

void settingsWindow::downloadHvscFilesComplete(const QString &error) const {
    if (!error.isEmpty()) {
        logErrorQ("HVSC documents download: " + error, getClassName());
        return;
    }

    mainWindow->bundledHvscFilesDownloadEpoch = QDateTime::currentSecsSinceEpoch();

    const QDateTime qdt = QDateTime::fromSecsSinceEpoch(mainWindow->getBundledHvscFilesDownloadEpoch());
    const QString newHvscFilesPath = userPath + PLUGIN_libsidplayfp_DIR;

    ui->labelLibsidplayfpHvscFilesDownloadDetails->setText(
        "HVSC documents downloaded to " + newHvscFilesPath + "\nLast update at " + qdt.toString("yyyy-MM-dd hh:mm:ss"));
    ui->buttonLibsidplayfpHvscFilesDownload->setEnabled(true);
    ui->buttonLibsidplayfpHvscFilesDownload->setText("Download now");

    mainWindow->setBundledHvscFilesPath(newHvscFilesPath);

    if (ui->lineEditLibsidplayfpHvscFilesPath->text().compare(dataPath + PLUGIN_libsidplayfp_DIR) == 0) {
        mainWindow->setHvscFilesPath(newHvscFilesPath);
        setUiLineEditLibsidplayfpHvscFilesPath(newHvscFilesPath);
    }

    QSettings settings(userPath + "/settings.ini", QSettings::IniFormat);
    settings.setValue("Plugins/libsidplayfpBundledHvscFilesPath", newHvscFilesPath);
    settings.setValue("Plugins/libsidplayfpBundledHvscFilesDownloadEpoch", mainWindow->bundledHvscFilesDownloadEpoch);
}

void settingsWindow::on_checkBoxLibsidplayfpContinuousPlayback_toggled(const bool isChecked) const {
    ui->checkBoxLibsidplayfpContinuousPlayback->setIcon(mainWindow->icons[isChecked ? "checkbox-on" : "checkbox-off"]);
}

void settingsWindow::on_checkBoxLibsidplayfpHvscFilesEnabled_toggled(const bool isChecked) const {
    ui->lineEditLibsidplayfpHvscFilesPath->setEnabled(isChecked);
    ui->buttonLibsidplayfpHvscFilesBrowse->setEnabled(isChecked);
    ui->checkBoxLibsidplayfpHvscFilesEnabled->setIcon(mainWindow->icons[isChecked ? "checkbox-on" : "checkbox-off"]);
}

void settingsWindow::on_comboBoxLibsidplayfpHvscFilesUpdate_textActivated(const QString &arg1) const {
    const QString selected = ui->comboBoxLibsidplayfpHvscFilesUpdate->itemData(
        ui->comboBoxLibsidplayfpHvscFilesUpdate->currentIndex()).toString();
    mainWindow->setBundledHvscFilesUpdateFrequency(selected);
}

void settingsWindow::on_checkBoxLibvgmContinuousPlayback_toggled(const bool isChecked) const {
    ui->checkBoxLibvgmContinuousPlayback->setIcon(mainWindow->icons[isChecked ? "checkbox-on" : "checkbox-off"]);
}

void settingsWindow::on_checkBoxLibxmpContinuousPlayback_toggled(const bool isChecked) const {
    ui->checkBoxLibxmpContinuousPlayback->setIcon(mainWindow->icons[isChecked ? "checkbox-on" : "checkbox-off"]);
}

void settingsWindow::on_buttonMdxminiCustomPdxDirBrowse_clicked() {
    const auto startDir = ui->lineEditMdxminiCustomPdxDirPath->text();

    if (const auto dir = QDir::cleanPath(
            QFileDialog::getExistingDirectory(this, "Choose your custom PDX folder", startDir));
        !dir.isEmpty()) {
        ui->lineEditMdxminiCustomPdxDirPath->setText(dir);
    }
}

void settingsWindow::on_checkBoxMdxminiCustomPdxDir_toggled(const bool isChecked) const {
    if (isChecked) {
        ui->checkBoxMdxminiCustomPdxDir->setIcon(mainWindow->icons["checkbox-on"]);
        ui->lineEditMdxminiCustomPdxDirPath->setEnabled(true);
        ui->buttonMdxminiCustomPdxDirBrowse->setEnabled(true);
    } else {
        ui->checkBoxMdxminiCustomPdxDir->setIcon(mainWindow->icons["checkbox-off"]);
        ui->lineEditMdxminiCustomPdxDirPath->setEnabled(false);
        ui->buttonMdxminiCustomPdxDirBrowse->setEnabled(false);
    }
}

void settingsWindow::on_checkBoxMdxminiContinuousPlayback_toggled(const bool isChecked) const {
    ui->checkBoxMdxminiContinuousPlayback->setIcon(mainWindow->icons[isChecked ? "checkbox-on" : "checkbox-off"]);
}

void settingsWindow::on_buttonUadeSonglengthsBrowse_clicked() {
    QString startDir = ui->lineEditUadeSonglengthsPath->text();

    if (startDir.compare("/" PLUGIN_uade_SONGLENGTHS_FILENAME) == 0) {
        startDir = dataPath + PLUGIN_uade_DIR + "/" PLUGIN_uade_SONGLENGTHS_FILENAME;
    }

    if (const QString file = QFileDialog::getOpenFileName(this, "Choose your " PLUGIN_uade_SONGLENGTHS_FILENAME,
                                                          startDir, PLUGIN_uade_SONGLENGTHS_FILENAME);
        !file.isEmpty()) {
        if (file.compare(dataPath + PLUGIN_uade_DIR + "/" PLUGIN_uade_SONGLENGTHS_FILENAME) == 0) {
            ui->lineEditUadeSonglengthsPath->setText("/" PLUGIN_uade_SONGLENGTHS_FILENAME);
        } else {
            ui->lineEditUadeSonglengthsPath->setText(file);
        }
    }
}

void settingsWindow::on_checkBoxUadeContinuousPlayback_toggled(const bool isChecked) const {
    ui->checkBoxUadeContinuousPlayback->setIcon(mainWindow->icons[isChecked ? "checkbox-on" : "checkbox-off"]);
}

void settingsWindow::on_checkBoxUadeFilterEmu_toggled(const bool isChecked) const {
    if (isChecked) {
        ui->checkBoxUadeFilterEmu->setIcon(mainWindow->icons["checkbox-on"]);
        ui->labelUadeFilterEmuMode->setEnabled(true);
        ui->comboBoxUadeFilterEmuMode->setEnabled(true);
        ui->labelUadeLedFilter->setEnabled(true);
        ui->comboBoxUadeLedFilter->setEnabled(true);
    } else {
        ui->checkBoxUadeFilterEmu->setIcon(mainWindow->icons["checkbox-off"]);
        ui->labelUadeFilterEmuMode->setEnabled(false);
        ui->comboBoxUadeFilterEmuMode->setEnabled(false);
        ui->labelUadeLedFilter->setEnabled(false);
        ui->comboBoxUadeLedFilter->setEnabled(false);
    }
}

void settingsWindow::on_checkBoxUadeSilenceTimeout_toggled(const bool isChecked) const {
    if (isChecked) {
        ui->checkBoxUadeSilenceTimeout->setIcon(mainWindow->icons["checkbox-on"]);
        ui->labelUadeSilenceTimeOutValue->setEnabled(true);
        ui->sliderUadeSilenceTimeOut->setEnabled(true);
    } else {
        ui->checkBoxUadeSilenceTimeout->setIcon(mainWindow->icons["checkbox-off"]);
        ui->labelUadeSilenceTimeOutValue->setEnabled(false);
        ui->sliderUadeSilenceTimeOut->setEnabled(false);
    }
}

void settingsWindow::on_checkBoxUadeSongLengths_toggled(const bool isChecked) const {
    if (isChecked) {
        ui->checkBoxUadeSongLengths->setIcon(mainWindow->icons["checkbox-on"]);
        ui->lineEditUadeSonglengthsPath->setEnabled(true);
        ui->buttonUadeSonglengthsBrowse->setEnabled(true);
    } else {
        ui->checkBoxUadeSongLengths->setIcon(mainWindow->icons["checkbox-off"]);
        ui->lineEditUadeSonglengthsPath->setEnabled(false);
        ui->buttonUadeSonglengthsBrowse->setEnabled(false);
    }
}

void settingsWindow::on_sliderUadePanning_valueChanged(const int value) const {
    ui->labelUadePanningValue->setText(QString::number(static_cast<float>(value) / 10, 'f', 1));
}

void settingsWindow::on_sliderUadeSilenceTimeOut_valueChanged(const int value) const {
    ui->labelUadeSilenceTimeOutValue->setText(QString::number(value) + "s");
}

void settingsWindow::on_checkBoxVgmstreamContinuousPlayback_toggled(const bool isChecked) const {
    ui->checkBoxVgmstreamContinuousPlayback->setIcon(mainWindow->icons[isChecked ? "checkbox-on" : "checkbox-off"]);
}

void settingsWindow::on_checkBoxVio2sfContinuousPlayback_toggled(const bool isChecked) const {
    ui->checkBoxVio2sfContinuousPlayback->setIcon(mainWindow->icons[isChecked ? "checkbox-on" : "checkbox-off"]);
}

void settingsWindow::on_checkBoxZxtuneContinuousPlayback_toggled(const bool isChecked) const {
    ui->checkBoxZxtuneContinuousPlayback->setIcon(mainWindow->icons[isChecked ? "checkbox-on" : "checkbox-off"]);
}
