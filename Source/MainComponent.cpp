#include "MainComponent.h"
#include "Melville.h"
#include "DeskPicker.h"

namespace whitman
{

static constexpr const char* routeDeviceName = "Hawthorne Route";

juce::PropertiesFile& MainComponent::settings()
{
    if (! propsReady)
    {
        juce::PropertiesFile::Options o;
        o.applicationName = "WHITMAN";
        o.filenameSuffix = ".settings";
        o.folderName = "PEQUOD/WHITMAN";
        o.osxLibrarySubFolder = "Application Support";
        props.setStorageParameters (o);
        propsReady = true;
    }
    return *props.getUserSettings();
}

//==============================================================================
MainComponent::MainComponent()
{
    MixState::reset (engine, names);
    if (auto mix = settings().getXmlValue ("mix"))
        MixState::fromXml (*mix, engine, names);
    currentFile = juce::File (settings().getValue ("file"));

    for (auto* b : std::initializer_list<juce::TextButton*> { &audioButton, &openButton, &saveButton, &resetButton, &updateButton })
    {
        b->setWantsKeyboardFocus (false);
        addAndMakeVisible (b);
    }
    for (auto* k : { &audioButton, &openButton, &saveButton, &resetButton }) k->setPartColour (partColour());
    audioButton.setTooltip ("Settings: the meters (VU or PPM) and the audio device (pick Hawthorne Route, ASIO)");
    VUMeter::setPpm (settings().getBoolValue ("ppm", false));
    openButton.setTooltip ("Open a saved mix");
    saveButton.setTooltip ("Save this mix to a file");
    resetButton.setTooltip ("Every fader to 0 dB, pans centred, EQ flat, no echo, nothing muted or soloed");
    master.onPickDesk = [this] { showDeskPicker(); };     // the desk's name plate, top right, picks the desk
    audioButton.onClick = [this] { showAudioSettings(); };
    openButton.onClick  = [this] { openMix(); };
    saveButton.onClick  = [this] { saveMix(); };
    resetButton.onClick = [this] { resetMix(); };
    updateButton.setVisible (false);
    updateButton.setColour (juce::TextButton::buttonColourId, Pequod::Colours::mustardLo);
    updateButton.onClick = [this]
    {
        if (updater.isDownloading()) return;
        juce::AlertWindow::showOkCancelBox (juce::MessageBoxIconType::InfoIcon, "WHITMAN " + updater.getLatestVersion(),
            updater.getReleaseNotes() + "\n\nInstall it now? WHITMAN closes, updates and starts again.", "INSTALL", "LATER", this,
            juce::ModalCallbackFunction::create ([this] (int r) { if (r == 1) { saveSettings(); updater.install(); } }));
    };
    updater.onChange = [this]
    {
        updateButton.setVisible (updater.isUpdateAvailable());
        updateButton.setButtonText (updater.isDownloading() ? "DOWNLOADING " + juce::String (juce::roundToInt (updater.getProgress() * 100)) + "%"
                                                            : "UPDATE " + updater.getLatestVersion());
        resized();
    };
    updater.onStatus = [] (const juce::String&) {};
    updater.checkSoon();

    master.onChanged = [this] { mixChanged(); };
    addAndMakeVisible (master);

    viewport.setViewedComponent (&stripHolder, false);
    viewport.setScrollBarsShown (false, true);
    viewport.setScrollBarThickness (10);
    addAndMakeVisible (viewport);

    setSize (1400, 880);
    openAudio();
    // (WHITMAN_DESK=<number> picks a desk, for pictures)
    if (const auto d = juce::SystemStats::getEnvironmentVariable ("WHITMAN_DESK", {}); d.isNotEmpty())
        engine.desk = juce::jlimit (0, numDesks - 1, d.getIntValue());
    applyDesk();
    applyHawthorneInfo();
    refreshAll();
    startTimerHz (30);
}

MainComponent::~MainComponent()
{
   #if defined (MELVILLE_HOSTED) && MELVILLE_HOSTED
    melville::detach (deviceManager);     // (and out of MELVILLE's session)
    melville::currentDesk = nullptr;
    melville::deskCards().clear();
   #endif
    stopTimer();
    saveSettings();
    deviceManager.removeChangeListener (this);
    deviceManager.removeAudioCallback (this);
    deviceManager.closeAudioDevice();
}

//==============================================================================
// Audio

void MainComponent::openAudio()
{
    auto saved = settings().getXmlValue ("audio");
    // inside MELVILLE: MELVILLE's WHITMAN device, with the same channels as on its own
    const bool hosted = melville::attach (deviceManager, "whitman");
    if (hosted) { openButton.setVisible (false); saveButton.setVisible (false); }   // (the mix is kept with the reel: MELVILLE's LIBRARY)
   #if defined (MELVILLE_HOSTED) && MELVILLE_HOSTED
    melville::addToSession (deviceManager, {
        [this] { return MixState::toXml (engine, names); },
        [this] (const juce::XmlElement& x) { if (MixState::fromXml (x, engine, names)) { applyDesk(); refreshAll(); saveSettings(); } },
        [this] (const melville::NewStudio& made)
        {
            // a new reel: every strip and the master back to flat, on the desk the wizard chose
            juce::XmlElement blank ("WHITMAN_MIX");
            blank.setAttribute ("desk", made.desk >= 0 ? made.desk : engine.desk.load());
            if (MixState::fromXml (blank, engine, names)) { applyDesk(); refreshAll(); saveSettings(); }
        } });
    {
        // the desks, for MELVILLE's new-session wizard
        auto& cards = melville::deskCards();
        cards.clear();
        for (auto d : DeskPicker::order())
        {
            const auto& info = deskInfo (d);
            cards.push_back ({ (int) d, info.name, info.maker, info.history, info.sound,
                               [d] (juce::Graphics& g, juce::Rectangle<float> r) { DeskPicker::preview (g, r, d); } });
        }
        melville::currentDesk = [this] { return engine.desk.load(); };
    }
   #endif
    if (! hosted)
        deviceManager.initialise (maxStrips + 3, maxStrips + 2, saved.get(), true);

    if (saved == nullptr && ! hosted)
    {
        // first run: Hawthorne Route if it's installed
        for (auto* type : deviceManager.getAvailableDeviceTypes())
        {
            type->scanForDevices();
            if (type->getDeviceNames (true).contains (routeDeviceName))
            {
                deviceManager.setCurrentAudioDeviceType (type->getTypeName(), true);
                auto setup = deviceManager.getAudioDeviceSetup();
                setup.inputDeviceName = setup.outputDeviceName = routeDeviceName;
                deviceManager.setAudioDeviceSetup (setup, true);
                break;
            }
        }
    }

    enableAllChannels();
    deviceManager.addChangeListener (this);
    deviceManager.addAudioCallback (this);
}

void MainComponent::enableAllChannels()
{
    auto* dev = deviceManager.getCurrentAudioDevice();
    if (dev == nullptr || ! dev->getName().containsIgnoreCase (routeDeviceName)) return;   // other devices: the user's choice in SETTINGS

    const int ins = dev->getInputChannelNames().size(), outs = dev->getOutputChannelNames().size();
    if (dev->getActiveInputChannels().countNumberOfSetBits() >= ins
        && dev->getActiveOutputChannels().countNumberOfSetBits() >= outs)
        return;

    // Hawthorne Route shows as many tracks as the reel has; when that grows, switch the new ones on too
    auto setup = deviceManager.getAudioDeviceSetup();
    setup.useDefaultInputChannels = setup.useDefaultOutputChannels = false;
    setup.inputChannels.clear();
    setup.inputChannels.setRange (0, ins, true);
    setup.outputChannels.clear();
    setup.outputChannels.setRange (0, outs, true);
    deviceManager.setAudioDeviceSetup (setup, true);
}

void MainComponent::audioDeviceAboutToStart (juce::AudioIODevice* dev)
{
    auto r = Routing::make (dev->getInputChannelNames(), dev->getActiveInputChannels(),
                            dev->getOutputChannelNames(), dev->getActiveOutputChannels());
    shownStrips = r.numStrips;
    deviceIsRoute = r.isHawthorneRoute;
    engine.setRouting (std::move (r));
    engine.prepare (dev->getCurrentSampleRate(), dev->getCurrentBufferSizeSamples());
    routingChanged = true;
}

void MainComponent::audioDeviceStopped() {}

void MainComponent::audioDeviceIOCallbackWithContext (const float* const* in, int numIn, float* const* out, int numOut,
                                                       int n, const juce::AudioIODeviceCallbackContext&)
{
    engine.process (in, numIn, out, numOut, n);
}

void MainComponent::changeListenerCallback (juce::ChangeBroadcaster*)
{
    enableAllChannels();
    routingChanged = true;
    if (auto state = melville::isHosted() ? nullptr : deviceManager.createStateXml())
        settings().setValue ("audio", state.get());
}

//==============================================================================
// Console

void MainComponent::rebuildStrips()
{
    auto* dev = deviceManager.getCurrentAudioDevice();
    deviceName = dev != nullptr ? dev->getName() : juce::String();
    deviceRate = dev != nullptr ? dev->getCurrentSampleRate() : 0.0;

    int n = dev != nullptr ? shownStrips.load() : 0;
    // test hook for screenshots on machines without a sound card
    if (dev == nullptr)
    {
        n = juce::jlimit (0, maxStrips, juce::SystemStats::getEnvironmentVariable ("WHITMAN_PREVIEW_STRIPS", "0").getIntValue());
    }
    // (and WHITMAN_PREVIEW_DESK=<number> shows that desk, for pictures of each)
    if (const auto pd = juce::SystemStats::getEnvironmentVariable ("WHITMAN_PREVIEW_DESK", {}); pd.isNotEmpty())
        engine.desk = (int) deskFromInt (pd.getIntValue());
    while (strips.size() < n)
    {
        auto* s = strips.add (new ChannelStrip (engine, strips.size(), names));
        s->setDesk (engine.getDesk());
        s->onChanged = [this] { mixChanged(); };
       #if defined (MELVILLE_HOSTED) && MELVILLE_HOSTED
        if (melville::isHosted())
            s->onRenameTrack = [] (int t, const juce::String& n) { if (auto& f = melville::tracks().rename) f (t, n); };
       #endif
        const int t = strips.size() - 1;
        if (routeInfo.hasInfo && t < routeInfo.trackNames.size())
            s->setHawthorneTrack (routeInfo.trackNames[t], routeInfo.armed[(size_t) t]);
        stripHolder.addChildComponent (s);
    }
    for (int i = 0; i < strips.size(); ++i)
        strips[i]->setVisible (i < n);
    tracksRev = -1;          // (colours onto any new strips)

    const int w = DeskSkin::of (engine.getDesk()).stripWidth;
    stripHolder.setSize (juce::jmax (1, n * w), juce::jmax (1, viewport.getMaximumVisibleHeight()));
    for (int i = 0; i < n; ++i)
        strips[i]->setBounds (i * w, 0, w, stripHolder.getHeight());
    repaint();
}

void MainComponent::refreshAll()
{
    for (auto* s : strips) s->refreshFromEngine();
    master.refreshFromEngine();
}

void MainComponent::mixChanged()
{
    dirty = true;
    saveCountdown = 30;      // keep it a second after the last move
}

void MainComponent::saveSettings()
{
    if (auto x = MixState::toXml (engine, names))
        settings().setValue ("mix", x.get());
    settings().setValue ("file", currentFile.getFullPathName());
    if (auto state = melville::isHosted() ? nullptr : deviceManager.createStateXml())
        settings().setValue ("audio", state.get());
    settings().saveIfNeeded();
    dirty = false;
}

void MainComponent::timerCallback()
{
   #if defined (MELVILLE_HOSTED) && MELVILLE_HOSTED
    if (const int rev = melville::tracks().rev.load(); rev != tracksRev)     // the reel's track colours
    {
        tracksRev = rev;
        auto& tk = melville::tracks();
        for (int t = 0; t < strips.size(); ++t)
            strips[t]->setTrackColour (tk.colour ? tk.colour (t) : juce::Colours::transparentBlack);
    }
   #endif
    if (routingChanged.exchange (false))
        rebuildStrips();

    for (int i = 0; i < strips.size(); ++i)
    {
        auto* s = strips[i];
        // (a hidden strip's meter isn't drawn, but the meter bridge still wants it)
        const float pk = s->isVisible() ? s->updateMeter() : MixEngine::takePeak (engine.strip (s->getIndex()).peak);
        melville::bridge::level (melville::bridge::whitman, i, pk);
    }
    {
        const auto lr = master.updateMeter();
        melville::bridge::level (melville::bridge::whitman, strips.size(), lr.first);
        melville::bridge::level (melville::bridge::whitman, strips.size() + 1, lr.second);
    }
    if (melville::isHosted() && tick % 8 == 0)      // (what the meter bridge shows: the strips' names and colours)
    {
        juce::StringArray names;
        juce::String armed, colours;
        for (int i = 0; i < strips.size(); ++i)
        {
            names.add (strips[i]->getDisplayName());
            armed << "0";
            if (i > 0) colours << ",";
            const auto c = strips[i]->getTrackColour();
            if (! c.isTransparent()) colours << c.toDisplayString (false).toLowerCase();
        }
        names.add ("MAIN L");
        names.add ("MAIN R");
        armed << "00";
        melville::bridge::layout (melville::bridge::whitman, names, 2, armed, colours, "WHITMAN  " + juce::String (deskInfo (engine.getDesk()).name).toUpperCase(), false);
    }

    if (saveCountdown > 0 && --saveCountdown == 0 && dirty)
        saveSettings();

    if (++tick % 8 == 0)
    {
        if (tick % 16 == 0) enableAllChannels();
        auto now = routeStatus.poll();
        if (! now.sameAs (routeInfo))
        {
            routeInfo = std::move (now);
            applyHawthorneInfo();
            repaint (statusArea);
        }
    }
}

//==============================================================================
// Mix files

void MainComponent::applyHawthorneInfo()
{
    // track names and armed lamps from Hawthorne (nothing from an older Hawthorne, or when it's not running)
    bool use = deviceIsRoute.load() && routeInfo.hawthorneRunning && routeInfo.hasInfo;
    // test hook for screenshots without a sound card: WHITMAN_PREVIEW_HAWTHORNE="Kick,Snare,*Vox" (* = armed)
    const auto preview = juce::SystemStats::getEnvironmentVariable ("WHITMAN_PREVIEW_HAWTHORNE", {});
    if (deviceManager.getCurrentAudioDevice() == nullptr && preview.isNotEmpty())
    {
        routeInfo = {};
        for (auto n : juce::StringArray::fromTokens (preview, ",", {}))
        {
            routeInfo.armed.push_back (n.startsWith ("*"));
            routeInfo.toMix.push_back (false);
            routeInfo.trackNames.add (n.trimCharactersAtStart ("*"));
        }
        routeInfo.hasInfo = routeInfo.hawthorneRunning = true;
        use = true;
    }
    for (int t = 0; t < strips.size(); ++t)
    {
        const bool has = use && t < routeInfo.trackNames.size();
        strips[t]->setHawthorneTrack (has ? routeInfo.trackNames[t] : juce::String(), has && routeInfo.armed[(size_t) t]);
    }
}

juce::String MainComponent::tracksStillInHawthorneMix() const
{
    // tracks that still feed Hawthorne's own master mix: with WHITMAN's mix coming back, they're heard twice
    if (! (deviceIsRoute.load() && routeInfo.hawthorneRunning && routeInfo.hasInfo)) return {};
    juce::StringArray list;
    const int n = (int) routeInfo.toMix.size();
    for (int t = 0; t < n; ++t)
    {
        if (! routeInfo.toMix[(size_t) t]) continue;
        int end = t;
        while (end + 1 < n && routeInfo.toMix[(size_t) end + 1]) ++end;
        list.add (end > t ? juce::String (t + 1) + "-" + juce::String (end + 1) : juce::String (t + 1));
        t = end;
    }
    return list.joinIntoString (", ");
}

void MainComponent::applyDesk()
{
    const auto d = engine.getDesk();
    for (auto* s : strips) s->setDesk (d);
    master.setDesk (d);
    resized();
    repaint();
}

void MainComponent::showDeskPicker()
{
    juce::DialogWindow::LaunchOptions o;
    o.content.setOwned (new DeskPickerView (engine.getDesk(), [this] (Desk d)
    {
        if (d == engine.getDesk()) return;
        engine.desk = (int) d;      // the engine switches at the start of its next block
        applyDesk();
        mixChanged();
    }));
    o.dialogTitle = "WHITMAN desk";
    o.dialogBackgroundColour = Pequod::Colours::bg;
    o.useNativeTitleBar = true;
    o.resizable = true;
    o.componentToCentreAround = this;
    o.launchAsync();
}

void MainComponent::showAudioSettings()
{
    auto* panel = new SettingsPanel (deviceManager, VUMeter::isPpm(), [this] (bool ppm)
    {
        VUMeter::setPpm (ppm);
        settings().setValue ("ppm", ppm);
        settings().saveIfNeeded();
        repaint();
    });
    juce::DialogWindow::LaunchOptions o;
    o.content.setOwned (panel);
    o.dialogTitle = "WHITMAN settings";
    o.dialogBackgroundColour = Pequod::Colours::panel;
    o.useNativeTitleBar = true;
    o.resizable = true;
    o.componentToCentreAround = this;
    o.launchAsync();
}

void MainComponent::openMix()
{
    chooser = std::make_unique<juce::FileChooser> ("Open a WHITMAN mix",
                                                   currentFile.existsAsFile() ? currentFile : juce::File::getSpecialLocation (juce::File::userDocumentsDirectory),
                                                   juce::String ("*") + MixState::fileExtension);
    chooser->launchAsync (juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles, [this] (const juce::FileChooser& fc)
    {
        const auto f = fc.getResult();
        if (! f.existsAsFile()) return;
        auto x = juce::XmlDocument::parse (f);
        if (x == nullptr || ! MixState::fromXml (*x, engine, names))
        {
            juce::AlertWindow::showMessageBoxAsync (juce::MessageBoxIconType::WarningIcon, "WHITMAN", f.getFileName() + " isn't a WHITMAN mix.");
            return;
        }
        currentFile = f;
        applyDesk();
        refreshAll();
        saveSettings();
        repaint();
    });
}

void MainComponent::saveMix()
{
    auto start = currentFile.existsAsFile() ? currentFile
                                            : juce::File::getSpecialLocation (juce::File::userDocumentsDirectory).getChildFile (juce::String ("Mix") + MixState::fileExtension);
    chooser = std::make_unique<juce::FileChooser> ("Save this mix", start, juce::String ("*") + MixState::fileExtension);
    chooser->launchAsync (juce::FileBrowserComponent::saveMode | juce::FileBrowserComponent::warnAboutOverwriting, [this] (const juce::FileChooser& fc)
    {
        auto f = fc.getResult();
        if (f == juce::File()) return;
        f = f.withFileExtension (MixState::fileExtension);
        if (auto x = MixState::toXml (engine, names); x == nullptr || ! x->writeTo (f))
        {
            juce::AlertWindow::showMessageBoxAsync (juce::MessageBoxIconType::WarningIcon, "WHITMAN", "Couldn't save " + f.getFullPathName());
            return;
        }
        currentFile = f;
        saveSettings();
        repaint();
    });
}

void MainComponent::resetMix()
{
    juce::AlertWindow::showOkCancelBox (juce::MessageBoxIconType::QuestionIcon, "Reset the mix?",
        "Every fader back to 0 dB, pans centred, EQ flat, no echo, nothing muted or soloed. Track names are cleared too. The desk stays.", "RESET", "CANCEL", this,
        juce::ModalCallbackFunction::create ([this] (int r)
        {
            if (r != 1) return;
            MixState::reset (engine, names);
            currentFile = juce::File();
            refreshAll();
            saveSettings();
            repaint();
        }));
}

//==============================================================================
// Drawing

juce::String MainComponent::statusLine (juce::Colour& c) const
{
    const auto dot = juce::String (juce::CharPointer_UTF8 ("  \xc2\xb7  "));
    if (deviceName.isEmpty())
    {
        c = Pequod::Colours::danger;
        return "NO AUDIO DEVICE" + dot + "click SETTINGS and pick Hawthorne Route (ASIO)";
    }
    const auto rate = juce::String (deviceRate / 1000.0, 1) + " kHz";
    if (melville::isHosted())
    {
        c = Pequod::Colours::mustard;
        const auto reel = routeInfo.hasInfo && routeInfo.reelName.isNotEmpty() ? "REEL: " + routeInfo.reelName.toUpperCase() + dot : juce::String();
        return reel + juce::String (shownStrips.load()) + " TRACKS" + dot + rate;
    }
    if (deviceIsRoute.load())
    {
       #if JUCE_WINDOWS
        if (! routeInfo.hawthorneRunning)
        {
            c = Pequod::Colours::danger;
            return "HAWTHORNE ROUTE" + dot + "Hawthorne isn't running: start it and the tracks come in";
        }
       #endif
        c = Pequod::Colours::mustard;
        const auto reel = routeInfo.hasInfo && routeInfo.reelName.isNotEmpty() ? "REEL: " + routeInfo.reelName.toUpperCase() + dot : juce::String();
        return "HAWTHORNE ROUTE" + dot + reel + juce::String (shownStrips.load()) + " TRACKS" + dot + rate
               + dot + juce::String (juce::CharPointer_UTF8 ("MIX \xe2\x86\x92 HAWTHORNE MASTER"));
    }
    c = Pequod::Colours::textDim;
    return deviceName.toUpperCase() + dot + rate + dot + "not Hawthorne Route: inputs are strips, the mix goes to outputs 1-2";
}

juce::String MainComponent::hintLine() const
{
    if (melville::isHosted())
        return "A strip per tape track. Its sends, returns and mix are on MELVILLE's PATCHBAY";
    if (deviceIsRoute.load())
    {
        if (routeInfo.hawthorneRunning && routeInfo.hasInfo)
        {
            const auto twice = tracksStillInHawthorneMix();
            if (twice.isNotEmpty())
                return "!! Track" + juce::String (twice.containsAnyOf (",-") ? "s " : " ") + twice
                       + " still feed Hawthorne's own mix, so you'll hear them twice: switch their MIX off in Hawthorne's ROUTING";
            return "In Hawthorne's ROUTING the master L / R inputs should come from ROUTE master L / R";
        }
        return "In Hawthorne's ROUTING: master L / R inputs from ROUTE master L / R, and each track's MIX off (or you'll hear it twice)";
    }
    return "Hawthorne Route is the ASIO driver Hawthorne installs (Hawthorne > SETTINGS)";
}

void MainComponent::paint (juce::Graphics& g)
{
    g.fillAll (Pequod::Colours::bg);
    g.setColour (DeskSkin::of (engine.getDesk()).frame);
    g.fillRect (getLocalBounds().withTrimmedTop (partui::headerHeight + 2));

    // wooden end cheeks: the grain running along them, a rounded edge catching the light
    for (auto c : { cheekL, cheekR })
    {
        if (c.isEmpty()) continue;
        auto w = c.toFloat().withBottom ((float) (armrestArea.isEmpty() ? c.getBottom() : armrestArea.getBottom()));
        g.setGradientFill (juce::ColourGradient (juce::Colour (0xff6b3f22), w.getX(), w.getY(), juce::Colour (0xff3d2213), w.getRight(), w.getY(), false));
        g.fillRoundedRectangle (w, 4.0f);
        juce::Random rnd ((juce::int64) c.getX());
        for (int i = 0; i < 14; ++i)
        {
            const float x = w.getX() + 2.0f + rnd.nextFloat() * (w.getWidth() - 4.0f);
            g.setColour (juce::Colour (0xff2a160c).withAlpha (0.25f + rnd.nextFloat() * 0.25f));
            juce::Path grain;
            grain.startNewSubPath (x, w.getY());
            for (float y = w.getY(); y < w.getBottom(); y += 40.0f)
                grain.lineTo (x + std::sin (y * 0.013f + (float) i) * 2.0f, y + 40.0f);
            g.strokePath (grain, juce::PathStrokeType (0.8f));
        }
        g.setColour (juce::Colours::white.withAlpha (0.10f));
        g.drawVerticalLine ((int) w.getX() + 2, w.getY() + 3.0f, w.getBottom() - 3.0f);
        g.setColour (juce::Colours::black.withAlpha (0.5f));
        g.drawRoundedRectangle (w, 4.0f, 1.0f);
    }
    // the armrest: padded black vinyl, stitched along its top
    if (! armrestArea.isEmpty())
    {
        auto a = armrestArea.toFloat().withTrimmedTop (4.0f);
        g.setColour (juce::Colours::black.withAlpha (0.5f));
        g.fillRoundedRectangle (a.translated (0.0f, 2.0f), 10.0f);
        g.setGradientFill (juce::ColourGradient (juce::Colour (0xff3a3634), a.getX(), a.getY(), juce::Colour (0xff0e0d0d), a.getX(), a.getBottom(), false));
        g.fillRoundedRectangle (a, 10.0f);
        g.setGradientFill (juce::ColourGradient (juce::Colours::white.withAlpha (0.14f), a.getX(), a.getY(), juce::Colours::transparentWhite, a.getX(), a.getY() + a.getHeight() * 0.5f, false));
        g.fillRoundedRectangle (a.reduced (2.0f, 1.0f), 9.0f);
        g.setColour (juce::Colours::black.withAlpha (0.6f));
        const float sy = a.getY() + 6.0f;
        for (float x = a.getX() + 12.0f; x < a.getRight() - 12.0f; x += 9.0f)
            g.drawLine (x, sy, x + 5.0f, sy, 1.0f);
    }

    // top bar
    auto bar = getLocalBounds().removeFromTop (partui::headerHeight);
    partui::drawBar (g, bar, partColour());
    partui::drawWordmark (g, bar.reduced (18, 0).removeFromLeft (190), "WHITMAN",
                          melville::isHosted() ? juce::String ("MIXER")
                                               : "PEQUOD  " + juce::String (juce::CharPointer_UTF8 ("\xc2\xb7")) + "  MIXER  " + juce::String (JUCE_APPLICATION_VERSION_STRING),
                          partColour(), Pequod::heading (30.0f));

    juce::Colour c;
    const auto status = statusLine (c);
    g.setFont (Pequod::heading (13.0f));
    g.setColour (c);
    g.drawText (status, statusArea.withHeight (statusArea.getHeight() / 2).translated (0, 4), juce::Justification::centredLeft, true);
    g.setFont (Pequod::body (12.0f));
    const auto hint = hintLine();
    g.setColour (hint.startsWith ("!! ") ? juce::Colour (0xffe0b050) : Pequod::Colours::textDim);
    const bool warning = hint.startsWith ("!! ");
    const auto shown = warning ? hint.substring (3)
                               : hint + (currentFile.existsAsFile() ? "     [" + currentFile.getFileNameWithoutExtension() + "]" : juce::String());
    g.drawText (shown,
                statusArea.withTrimmedTop (statusArea.getHeight() / 2).translated (0, -2), juce::Justification::centredLeft, true);

    if (std::none_of (strips.begin(), strips.end(), [] (auto* s) { return s->isVisible(); }))
    {
        auto area = viewport.getBounds();
        g.setFont (Pequod::heading (16.0f));
        g.setColour (Pequod::Colours::textDim);
        g.drawText (deviceName.isEmpty() ? "No audio device" : "No input channels",
                    area, juce::Justification::centred);
    }
}

void MainComponent::resized()
{
    auto r = getLocalBounds();
    auto bar = r.removeFromTop (partui::headerHeight).withTrimmedBottom (2).reduced (14, 0);
    bar.removeFromLeft (200);
    bar = partui::placeKeys (bar, { &audioButton, &saveButton, &openButton, &resetButton });   // (the keys every part has, right)
    if (updateButton.isVisible())
    {
        updateButton.setBounds (bar.removeFromRight (150).withSizeKeepingCentre (150, partui::keyHeight));
        bar.removeFromRight (6);
    }
    statusArea = bar.withTrimmedRight (10).withSizeKeepingCentre (bar.getWidth() - 10, 40);

    r.reduce (8, 8);
    const auto& skin = DeskSkin::of (engine.getDesk());
    // the desk's furniture: wooden end cheeks, a padded armrest along the front
    cheekL = cheekR = armrestArea = {};
    if (skin.armrest)    armrestArea = r.removeFromBottom (34);
    if (skin.woodCheeks) { cheekL = r.removeFromLeft (22); cheekR = r.removeFromRight (22); }
    if (! armrestArea.isEmpty() && ! cheekL.isEmpty()) armrestArea = armrestArea.withLeft (cheekL.getX()).withRight (cheekR.getRight());
    master.setBounds (r.removeFromRight (skin.masterWidth));
    r.removeFromRight (8);
    viewport.setBounds (r);
    rebuildStrips();
}

} // namespace whitman
