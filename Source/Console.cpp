#include "Console.h"
#include "Wear.h"
#include "DeskPanels.h"
#include "Melville.h"

namespace whitman
{

//==============================================================================
const DeskSkin& DeskSkin::of (Desk d)
{
    using C = juce::Colour;
    static const std::array<DeskSkin, numDesks> skins = [] { std::array<DeskSkin, numDesks> k = {{
        // WHITMAN: PEQUOD charcoal, ink blue
        { Pequod::Colours::bg, Pequod::Colours::panelHi, Pequod::Colours::panel, Pequod::Colours::line,
          Pequod::Colours::text, Pequod::Colours::textDim, Pequod::Colours::mustard, Pequod::Colours::well,
          false, false, true, channelWidth, 236 },
        // REDD.51: EMI grey-green painted steel, cream engraving, black bakelite knobs, Painton quadrant faders, VUs
        { C (0xff252825), C (0xff737a73), C (0xff5f665f), C (0xff383d39),
          C (0xfff2eee0), C (0xffd2cfc0), C (0xfff0dfb0), C (0xff1b1d1b),
          true, true, true, channelWidth, 236, 0, "ABBEY ROAD  -  STUDIO TWO" },
        // REDD.37: the same EMI family, an older, browner grey-green
        { C (0xff262622), C (0xff74776a), C (0xff606355), C (0xff3a3c34),
          C (0xfff2ecda), C (0xffd4cfba), C (0xfff2d9a0), C (0xff1c1c19),
          true, true, true, channelWidth, 236, 0, "ABBEY ROAD  -  STUDIO TWO" },
        // TG12345 Mk I: pale grey modules, black legends, black knobs, straight faders, VUs
        { C (0xff1f2224), C (0xffaeb3b6), C (0xff989da1), C (0xff5c6266),
          C (0xff15181a), C (0xff3a4044), C (0xffd8492e), C (0xff15181a),
          true, false, true, channelWidth, 236, 0, "ABBEY ROAD  -  STUDIO TWO" },
        // TG12345 Mk IV: the same
        { C (0xff1f2224), C (0xffaeb3b6), C (0xff989da1), C (0xff5c6266),
          C (0xff15181a), C (0xff3a4044), C (0xffd8492e), C (0xff15181a),
          true, false, true, channelWidth, 236, 0, "ABBEY ROAD  -  STUDIO TWO" },
        // Trident A-Range: aubergine modules, cream legends, aluminium knobs, slide-fader EQ
        { C (0xff1d1519), C (0xff5a3448), C (0xff47283a), C (0xff2b1822),
          C (0xfff1e7d6), C (0xffcdbfae), C (0xffeec06a), C (0xff1a1214),
          true, false, true, channelWidth, 236, 1, "TRIDENT STUDIOS  -  LONDON" },
        // Neve 8028: blue-grey modules, white legends, grey knobs with coloured caps
        { C (0xff1b1f23), C (0xff5d6c7b), C (0xff4c5a67), C (0xff323b44),
          C (0xfff3f4f2), C (0xffcdd3d8), C (0xffe9c46a), C (0xff15191c),
          true, false, true, channelWidth, 236, 2, "SOUND CITY  -  VAN NUYS" },
        // SSL 4000 E: dark grey, white legends, colour-capped knobs
        { C (0xff151617), C (0xff43464b), C (0xff35383c), C (0xff23252a),
          C (0xfff2f2f2), C (0xffbfc2c6), C (0xfff0c24a), C (0xff111213),
          true, false, true, channelWidth, 236, 2, "OXFORD  -  ENGLAND", 1 },
        // Neotek Elite: light grey, dark legends, grey knobs with coloured caps
        { C (0xff1e2022), C (0xffb2b4b3), C (0xff9fa2a1), C (0xff5d6062),
          C (0xff16181a), C (0xff3a3e41), C (0xff2f6fae), C (0xff16181a),
          true, false, true, channelWidth, 236, 2, "ELECTRICAL AUDIO  -  CHICAGO", 2 },
        // RCA 76-D: RCA's dark grey broadcast enamel, cream engraving, black bakelite knobs, a VU
        { C (0xff1d1f21), C (0xff55595c), C (0xff45494c), C (0xff2c2f31),
          C (0xfff0eadb), C (0xffc9c3b3), C (0xffe8c46a), C (0xff16181a),
          true, false, true, channelWidth, 236, 0, "SUN STUDIO  -  MEMPHIS" },
        // REDD.17: the EMI family's grey-green, a shade lighter
        { C (0xff262824), C (0xff7c8276), C (0xff676d61), C (0xff3c4039),
          C (0xfff2eedf), C (0xffd4d0bf), C (0xfff0dcaa), C (0xff1c1d1a),
          true, false, true, channelWidth, 236, 0, "ABBEY ROAD" },
        // Universal Audio 610: blue-grey hammertone, cream legends, black knobs
        { C (0xff1c2024), C (0xff5f6f7c), C (0xff4e5c68), C (0xff323c45),
          C (0xfff1ede2), C (0xffcfd2cf), C (0xffe9c46a), C (0xff151a1e),
          true, false, true, channelWidth, 236, 0, "UNITED RECORDING  -  HOLLYWOOD" },
        // Helios: dark grey modules, white legends, black knobs with coloured skirts
        { C (0xff1a1b1c), C (0xff4d5155), C (0xff3d4144), C (0xff2a2d30),
          C (0xfff0eee8), C (0xffc6c6c0), C (0xffe8b84a), C (0xff141516),
          true, false, true, channelWidth, 250, 2, "BASING STREET  -  OLYMPIC  -  THE MOBILE" },
        // API: API's blue-grey, white legends, black knobs with coloured caps
        { C (0xff1a1e24), C (0xff6c7f96), C (0xff5a6b80), C (0xff36424f),
          C (0xfff5f6f4), C (0xffd3d9de), C (0xffe8c050), C (0xff141920),
          true, false, true, channelWidth, 250, 2, "NEW YORK" },
        // MCI JH-500: warm grey-beige, dark legends, coloured caps
        { C (0xff221f1b), C (0xffb5aa96), C (0xffa09683), C (0xff5e574b),
          C (0xff1b1915), C (0xff4a443b), C (0xff2f6fae), C (0xff1b1915),
          true, false, true, channelWidth, 250, 2, "FORT LAUDERDALE  -  FLORIDA", 1 },
        // Harrison 32: near-black modules, light legends, coloured knobs
        { C (0xff121314), C (0xff2e3134), C (0xff24272a), C (0xff1a1c1e),
          C (0xffe9eaea), C (0xffb5b8ba), C (0xffe2a944), C (0xff0f1011),
          true, false, true, channelWidth, 250, 2, "NASHVILLE", 1 },
        // Focusrite Forte: deep blue, white legends, Focusrite red accents
        { C (0xff10141c), C (0xff2c3b57), C (0xff223049), C (0xff18212f),
          C (0xfff2f3f5), C (0xffbcc5d3), C (0xffd2412f), C (0xff0d1118),
          true, false, true, channelWidth, 250, 2, "ENGLAND", 2 },
        // Amek 9098: graphite blue-grey, white legends
        { C (0xff16191c), C (0xff464f58), C (0xff3a424a), C (0xff252b31),
          C (0xfff1f2f3), C (0xffc4cad0), C (0xff6fb2d6), C (0xff121417),
          true, false, true, channelWidth, 250, 2, "ENGLAND", 2 },
        // Gold Star: 50s hammertone grey-green, cream engraving, black bakelite knobs
        { C (0xff23251f), C (0xff6f7564), C (0xff5c6253), C (0xff383c32),
          C (0xfff3ecd6), C (0xffd2cbb4), C (0xfff0c46a), C (0xff1a1b17),
          true, false, true, channelWidth, 270, 0, "HOLLYWOOD  -  STUDIO A" },
        // Joe Meek's mixer: EMI-built, battleship grey, cream legends
        { C (0xff232426), C (0xff6e7276), C (0xff5c6064), C (0xff3a3d40),
          C (0xfff2eee2), C (0xffd0ccc0), C (0xffe86a4a), C (0xff19191a),
          true, false, true, channelWidth, 270, 0, "304 HOLLOWAY ROAD  -  LONDON N7" },
        // Conny Plank's desk: home-built, bare aluminium panels, black legends
        { C (0xff1f2021), C (0xffb4b7b9), C (0xffa1a4a7), C (0xff6a6d70),
          C (0xff17191a), C (0xff45494c), C (0xffd8a02a), C (0xff17191a),
          true, false, true, channelWidth, 250, 1, "WOLPERATH" },
        // Cadac: dark charcoal modules, white legends, coloured knob caps
        { C (0xff141516), C (0xff3c3f44), C (0xff313438), C (0xff23262a),
          C (0xfff0f1f2), C (0xffc0c4c8), C (0xffd04a8a), C (0xff101113),
          true, false, true, channelWidth, 260, 2, "WESSEX  -  HIGHBURY NEW PARK" },
        // Studer 169: Studer's light grey, dark legends
        { C (0xff1e2022), C (0xffc6c9ca), C (0xffb4b7b9), C (0xff7c8083),
          C (0xff1a1c1e), C (0xff4a4e52), C (0xffc8372d), C (0xff1a1c1e),
          true, false, true, channelWidth, 240, 2, "REGENSDORF", 0 },
    }};

    // How each was built (sources in Desk.h; the look from the makers' descriptions and the reviews of
    // their reissues). Black chicken-head knobs on the EMI desks, in two sizes; red, black and grey ones
    // on the TG (Tape Op on Chandler's TG cassette). Trident's straight-sided anodised aluminium knobs,
    // coloured by section (Sound On Sound, Trident 78 / 88). Neve's large grey knobs with coloured caps
    // in RAF blue-grey, VUs in a bridge (Vintage King, "Rise of Neve"; Record Production on the BCM10).
    // SSL's colour-capped EQ. The RCA a sloping broadcast panel with one large VU and rotary
    // attenuators (RCA's 76-series instruction books). The 610 desks' "doorknob" rotary faders
    // (Vintage King, History of Consoles). The REDDs' Painton quadrant faders and, in the middle,
    // the VUs with the stereo correlator between them (MusicTech, Studio Icons: REDD.51).
    auto& whitmanOwn = k[(size_t) Desk::whitman];
    whitmanOwn.backlitMeters = true;
    whitmanOwn.faderCap = C (0xff3e4247);

    for (auto d : { Desk::redd51, Desk::redd37, Desk::redd17 })
    {
        auto& e = k[(size_t) d];
        e.oneShell = true;
        e.channelMeters = false;
        e.quadrantFaders = true;          // (the REDD.17 too: Painton faders, groupdiy's rebuild parts list)
        e.knobStyle = 3;
        e.masterWidth = 330;
        e.muteLamp = C (0xffffb04a);      // (a lamp behind a cream cap)
        e.soloLamp = C (0xfff2ead2);
    }
    for (auto d : { Desk::tg12345, Desk::tg12345mk4 })
    {
        auto& t = k[(size_t) d];
        // EMI gun-metal grey, white legends
        t.frame = C (0xff1d2022); t.panelTop = C (0xff6f767b); t.panelBottom = C (0xff5d6469); t.edge = C (0xff3a4044);
        t.engraving = C (0xfff3f1ea); t.engravingDim = C (0xffcfd2d0); t.accent = C (0xfff0c860); t.well = C (0xff16191b);
        t.knobStyle = 3;
        t.knobGain = C (0xff9a9c9a); t.knobEq = C (0xff151515); t.knobDyn = C (0xffb8322a); t.knobSend = C (0xff151515); t.knobPan = C (0xff151515);
        t.modulePairs = 2;                // microphone cassettes, two channels each
        t.channelMeters = true;
        t.faderCap = C (0xff1a1a1a);
        t.masterWidth = 280;
        t.muteLamp = C (0xffffb04a);
        t.soloLamp = C (0xff7ee06a);
    }
    {
        auto& t = k[(size_t) Desk::tridentA];
        t.meterBridge = true; t.backlitMeters = true; t.woodCheeks = true; t.armrest = true;
        t.knobGain = C (0xffc23b32); t.knobEq = C (0xffbfc2c4); t.knobDyn = C (0xffbfc2c4); t.knobSend = C (0xff2f8a4e); t.knobPan = C (0xff1c1c1c);
        t.faderCap = C (0xff1c1c1c);
        t.masterWidth = 260;
        t.hood = C (0xff2a1820);
    }
    {
        auto& n = k[(size_t) Desk::neve8028];
        n.meterBridge = true; n.backlitMeters = true; n.woodCheeks = true; n.armrest = true;
        n.faderCap = C (0xff9aa0a6);
        n.masterWidth = 260;
        n.hood = C (0xff2c343c);
        n.muteLamp = C (0xffff4a3a);
        n.soloLamp = C (0xfff5d36a);
    }
    {
        auto& t = k[(size_t) Desk::ssl4000e];
        t.meterBridge = true; t.armrest = true;
        t.faderCap = C (0xff2b2d30);
        t.mainFaderCap = C (0xffc8372d);
        t.masterWidth = 280;
        t.hood = C (0xff111214);
        t.muteLamp = C (0xffff4a3a);
        t.soloLamp = C (0xff6ad06a);
    }
    {
        auto& t = k[(size_t) Desk::neotek];
        t.meterBridge = true; t.armrest = true;
        t.faderCap = C (0xff2e3134);
        t.masterWidth = 250;
        t.hood = C (0xff2a2d30);
    }
    {
        auto& r = k[(size_t) Desk::rca76d];
        // RCA's umber greys: a lighter front panel on a darker housing (the BC consolettes' published finish)
        r.frame = C (0xff2a2622); r.panelTop = C (0xff7b746b); r.panelBottom = C (0xff6a635b); r.edge = C (0xff3d3833);
        r.engraving = C (0xfff3ede0); r.engravingDim = C (0xffd6cfc0); r.accent = C (0xfff0d39a); r.well = C (0xff1b1916);
        r.oneShell = true;
        r.channelMeters = false;
        r.rotaryFaders = true;
        r.masterWidth = 280;
        r.muteLamp = C (0xffffb04a);
        r.soloLamp = C (0xfff2ead2);
    }
    {
        auto& u = k[(size_t) Desk::ua610];
        u.channelMeters = false;
        u.rotaryFaders = true;
        u.masterWidth = 270;
        u.muteLamp = C (0xffffb04a);
        u.soloLamp = C (0xfff2ead2);
    }
    // fader caps, desk by desk (the master's in its own colour, as the desks did)
    auto caps = [&] (Desk d, int style, juce::uint32 cap, juce::uint32 mainCap, juce::uint32 insert = 0xffe8e6df, juce::uint32 mainInsert = 0)
    {
        auto& t = k[(size_t) d];
        t.capStyle = style; t.faderCap = C (cap); t.mainFaderCap = C (mainCap); t.capInsert = C (insert);
        t.mainCapInsert = mainInsert != 0 ? C (mainInsert) : juce::Colour();
    };
    caps (Desk::tg12345,    1, 0xff1a1a1a, 0xff8a1c18);
    caps (Desk::tg12345mk4, 1, 0xff1a1a1a, 0xff8a1c18);
    caps (Desk::tridentA,   3, 0xff1c1c1c, 0xff1c1c1c, 0xffe8e6df, 0xffc23b32);
    caps (Desk::neve8028,   2, 0xff8e959c, 0xff5d7290);
    caps (Desk::ssl4000e,   3, 0xff2b2d30, 0xff2b2d30, 0xffa8acb0, 0xffc8372d);
    caps (Desk::neotek,     1, 0xff2e3134, 0xff3a5a8a);
    caps (Desk::helios,     2, 0xff6f7a84, 0xff8a3a2a);
    caps (Desk::api,        4, 0xff1a1a1a, 0xff1a1a1a, 0xffe8e6df, 0xffd84a2a);
    caps (Desk::mci500,     4, 0xff2a2a2a, 0xff2a2a2a, 0xffe8e6df, 0xff3a7ac8);
    caps (Desk::harrison32, 3, 0xff202020, 0xff202020, 0xfff2f0e8, 0xffe8c23a);
    caps (Desk::focusrite,  2, 0xff4a5a78, 0xff8a2a3a);
    caps (Desk::amek9098,   3, 0xff2a2c2e, 0xff2a2c2e, 0xffd8b45a, 0xffc8372d);
    caps (Desk::plank,      1, 0xff1c1c1c, 0xffb0322a);
    caps (Desk::cadac,      3, 0xff222326, 0xff222326, 0xffe8e6df, 0xffd04a8a);
    caps (Desk::studer169,  1, 0xff2a2c2e, 0xffc8372d);
    for (auto d : { Desk::goldStar, Desk::meekMixer })
    {
        // 50s desks: one steel shell, rotary pots, the mix's VUs only
        auto& t = k[(size_t) d];
        t.oneShell = true;
        t.channelMeters = false;
        t.rotaryFaders = true;
        t.knobStyle = 0;
        t.muteLamp = C (0xffffb04a);
        t.soloLamp = C (0xfff2ead2);
    }
    {
        auto& t = k[(size_t) Desk::cadac];
        t.meterBridge = true; t.backlitMeters = true; t.armrest = true;
        t.hood = C (0xff16171a);
        t.knobGain = C (0xffc8372d); t.knobEq = C (0xff3a6aa8); t.knobDyn = C (0xff3f8f4a); t.knobSend = C (0xffd8b45a); t.knobPan = C (0xff2a2a2a);
    }
    {
        auto& t = k[(size_t) Desk::plank];
        t.meterBridge = true; t.woodCheeks = true;
        t.hood = C (0xff2a2b2c);
    }

    // every desk's channels the same width, so a mix keeps its shape (and its scroll) when the desk
    // changes: the widest any desk's controls need
    for (auto& d : k) d.stripWidth = channelWidth;
    return k; }();
    return skins[(size_t) juce::jlimit (0, numDesks - 1, (int) d)];
}

/** Hammertone speckle, as a tile (made once). */
static const juce::Image& hammertone()
{
    static const juce::Image im = []
    {
        juce::Image t (juce::Image::ARGB, 256, 256, true);
        juce::Graphics g (t);
        juce::Random rnd (17);
        for (int i = 0; i < 256 * 256 / 70; ++i)
        {
            const bool light = rnd.nextBool();
            g.setColour ((light ? juce::Colours::white : juce::Colours::black).withAlpha (0.025f + rnd.nextFloat() * 0.04f));
            g.fillRect (rnd.nextFloat() * 256.0f, rnd.nextFloat() * 256.0f, 1.5f, 1.5f);
        }
        return t;
    }();
    return im;
}

/** A channel's panel. On a modular desk, a module: its own plate, a seam each side and screws top and
    bottom (a TG cassette holds two channels: the seam every other one). On a one-piece desk, the
    same steel runs on from channel to channel, with only an engraved line between them. */
static void drawPanel (juce::Graphics& g, juce::Rectangle<float> r, const DeskSkin& s, bool lit, int index = 0)
{
    if (! s.bakeliteKnobs)
    {
        // WHITMAN's own: a dark module, lit along the top when it's live
        g.setGradientFill (juce::ColourGradient (s.panelTop, r.getX(), r.getY(), s.panelBottom, r.getX(), r.getBottom(), false));
        g.fillRoundedRectangle (r, 3.0f);
        g.setColour (juce::Colours::white.withAlpha (0.05f));
        g.drawVerticalLine ((int) r.getX() + 1, r.getY() + 3.0f, r.getBottom() - 3.0f);
        g.setColour (lit ? s.accent : s.edge);
        g.fillRect (r.withHeight (3.0f));
        g.setColour (s.edge);
        g.drawRoundedRectangle (r, 3.0f, 1.0f);
        return;
    }

    const bool shell = s.oneShell;
    const bool leftSeam = ! shell && index % juce::jmax (1, s.modulePairs) == 0;
    const bool rightSeam = ! shell && (index + 1) % juce::jmax (1, s.modulePairs) == 0;
    auto p = r;
    if (shell) p = r.expanded (2.0f, 0.0f);              // (edge to edge)
    else { if (! leftSeam) p.setX (r.getX() - 2.0f); if (! rightSeam) p.setRight (r.getRight() + 2.0f); }

    // the paint: lit from above, a faint hammertone speckle in it
    g.setGradientFill (juce::ColourGradient (s.panelTop, p.getX(), p.getY(), s.panelBottom, p.getX(), p.getBottom(), false));
    g.fillRect (p);
    // (the speckle and a few years' use: tiles laid on in one fill each - a thousand dots drawn one by
    //  one, every time a meter moved, was what made the desk heavy to draw)
    wear::fillTiled (g, hammertone(), p, (float) index * 0.37f, 1.0f);
    wear::apply (g, p, (float) index * 0.61f + 0.2f);
    // a soft sheen down the plate, as from a light over the desk
    g.setGradientFill (juce::ColourGradient (juce::Colours::white.withAlpha (0.06f), p.getX(), p.getY(),
                                             juce::Colours::transparentWhite, p.getX(), p.getY() + p.getHeight() * 0.45f, false));
    g.fillRect (p);

    if (shell)
    {
        // the one desk: an engraved line between the channels
        g.setColour (juce::Colours::black.withAlpha (0.22f));
        g.drawVerticalLine ((int) p.getRight() - 1, p.getY() + 6.0f, p.getBottom() - 6.0f);
        g.setColour (juce::Colours::white.withAlpha (0.08f));
        g.drawVerticalLine ((int) p.getRight(), p.getY() + 6.0f, p.getBottom() - 6.0f);
        return;
    }
    // the module's edges: a highlight on the left, a shadow on the right, a dark seam between modules
    if (leftSeam)
    {
        g.setColour (juce::Colours::white.withAlpha (0.12f));
        g.drawVerticalLine ((int) p.getX() + 1, p.getY() + 1.0f, p.getBottom() - 1.0f);
    }
    if (rightSeam)
    {
        g.setColour (juce::Colours::black.withAlpha (0.28f));
        g.drawVerticalLine ((int) p.getRight() - 1, p.getY() + 1.0f, p.getBottom() - 1.0f);
    }
    g.setColour (s.edge);
    if (leftSeam)  g.drawVerticalLine ((int) p.getX(), p.getY(), p.getBottom());
    if (rightSeam) g.drawVerticalLine ((int) p.getRight(), p.getY(), p.getBottom());
    // the module's screws (a TG cassette: two, at its middle)
    const int pair = juce::jmax (1, s.modulePairs);
    if (pair == 1) for (float y : { p.getY() + 8.0f, p.getBottom() - 8.0f }) Pequod::drawScrew (g, { p.getCentreX(), y }, 3.0f);
    else if (rightSeam) for (float y : { p.getY() + 8.0f, p.getBottom() - 8.0f }) Pequod::drawScrew (g, { p.getRight() - 2.0f, y }, 3.0f);
    juce::ignoreUnused (lit);
}

//==============================================================================
float Meter::dbToPos (float db) noexcept
{
    // more room near the top, where mixing happens: -60..-20 gets the bottom fifth
    db = juce::jlimit (-60.0f, 6.0f, db);
    if (db < -20.0f) return (db + 60.0f) / 40.0f * 0.2f;
    return 0.2f + (db + 20.0f) / 26.0f * 0.8f;
}

void Meter::push (float p0, float p1)
{
    const float in[2] = { p0, p1 };
    bool changed = false;
    for (int c = 0; c < numChannels; ++c)
    {
        const float db = in[c] > 0.0f ? juce::Decibels::gainToDecibels (in[c]) : -100.0f;
        const float fallen = level[(size_t) c] - 1.2f;                 // ~36 dB/s at 30 fps
        const float nl = juce::jmax (db, fallen);
        if (std::abs (nl - level[(size_t) c]) > 0.05f) changed = true;
        level[(size_t) c] = nl;
        if (db >= hold[(size_t) c]) { hold[(size_t) c] = db; holdFrames[(size_t) c] = 45; changed = true; }
        else if (--holdFrames[(size_t) c] <= 0 && hold[(size_t) c] > -100.0f) { hold[(size_t) c] = juce::jmax (-100.0f, hold[(size_t) c] - 1.5f); changed = true; }
    }
    if (changed) repaint();
}

void Meter::paint (juce::Graphics& g)
{
    if (style != 0)
    {
        // a meter-bridge bargraph: lit segments up a black window, with a scale beside it
        auto r = getLocalBounds().toFloat();
        g.setColour (juce::Colour (0xff070707));
        g.fillRoundedRectangle (r, 2.0f);
        auto col = r.reduced (3.0f).removeFromRight (r.getWidth() * 0.42f);
        auto scale = r.reduced (3.0f).withRight (col.getX() - 2.0f);
        const int segs = 30;
        const float sh = col.getHeight() / (float) segs;
        g.setFont (Pequod::heading (7.5f, false));
        for (float db : { 0.0f, -10.0f, -20.0f })
        {
            const float y = col.getBottom() - col.getHeight() * dbToPos (db + nominalDbfs + 3.0f);   // marked in VU
            g.setColour (juce::Colour (0xff9a9a9a));
            g.drawText (db == 0.0f ? juce::String ("0") : juce::String ((int) db), scale.withY (y - 5.0f).withHeight (10.0f), juce::Justification::centredRight, false);
        }
        for (int i = 0; i < segs; ++i)
        {
            const float pos = ((float) i + 0.5f) / (float) segs;
            const auto seg = juce::Rectangle<float> (col.getX(), col.getBottom() - (float) (i + 1) * sh, col.getWidth(), sh).reduced (0.0f, sh * 0.18f);
            // the segment's level in dBFS, for its colour
            float dbAt = -60.0f;
            for (float d = -60.0f; d <= 6.0f; d += 0.25f) if (dbToPos (d) <= pos) dbAt = d;
            const bool lit = level[0] > -60.0f && pos <= dbToPos (level[0]);
            const bool peak = hold[0] > -60.0f && std::abs (pos - dbToPos (hold[0])) < 0.5f / (float) segs;
            juce::Colour on;
            if (style == 1) on = dbAt > -18.0f + 6.0f ? juce::Colour (0xffff5a2a) : juce::Colour (0xffff8a2e);          // plasma glows orange
            else            on = dbAt > -3.0f ? juce::Colour (0xffff3b2e) : dbAt > -18.0f + 3.0f ? juce::Colour (0xffffc23a) : juce::Colour (0xff46d65a);
            g.setColour (lit || peak ? on : on.withAlpha (0.10f));
            g.fillRect (seg);
        }
        return;
    }

    auto r = getLocalBounds().toFloat();
    g.setColour (Pequod::Colours::rail);
    g.fillRoundedRectangle (r, 2.0f);
    r.reduce (2.0f, 2.0f);
    const float gap = 2.0f;
    const float w = (r.getWidth() - gap * (float) (numChannels - 1)) / (float) numChannels;

    for (int c = 0; c < numChannels; ++c)
    {
        auto col = r.withX (r.getX() + (float) c * (w + gap)).withWidth (w);
        const float top = col.getBottom() - col.getHeight() * dbToPos (level[(size_t) c]);
        if (level[(size_t) c] > -60.0f)
        {
            auto fill = col.withTop (top);
            const float y6 = col.getBottom() - col.getHeight() * dbToPos (-6.0f);
            const float y0 = col.getBottom() - col.getHeight() * dbToPos (0.0f);
            g.setColour (lowColour);
            g.fillRect (fill.withTop (juce::jmax (fill.getY(), y6)));
            if (fill.getY() < y6) { g.setColour (midColour); g.fillRect (fill.withTop (juce::jmax (fill.getY(), y0)).withBottom (y6)); }
            if (fill.getY() < y0) { g.setColour (Pequod::Colours::danger); g.fillRect (fill.withBottom (y0)); }
        }
        if (hold[(size_t) c] > -60.0f)
        {
            const float hy = col.getBottom() - col.getHeight() * dbToPos (hold[(size_t) c]);
            g.setColour (hold[(size_t) c] > 0.0f ? Pequod::Colours::danger : Pequod::Colours::text);
            g.fillRect (col.getX(), hy - 1.0f, col.getWidth(), 1.5f);
        }
    }
}

//==============================================================================
void VUMeter::push (float peak)
{
    // PPM: peaks straight in, then falls 24 dB in 2.8 s
    const float rel = peak > 0.0f ? juce::Decibels::gainToDecibels (peak) - nominalDbfs : -40.0f;
    const float nextPpm = juce::jlimit (-40.0f, 20.0f, juce::jmax (rel, ppmDb - 8.6f / 30.0f));
    if (ppm && std::abs (nextPpm - ppmDb) > 0.05f) repaint();
    ppmDb = nextPpm;

    // a VU reads the average: a sine's is ~3 dB under its peak. 0 VU = -18 dBFS.
    const float vu = peak > 0.0f ? juce::Decibels::gainToDecibels (peak * 0.707f) - nominalDbfs : -40.0f;
    const float target = juce::jlimit (-22.0f, 4.0f, vu);
    const float next = needle + (target - needle) * 0.32f;     // ~300 ms to settle, like a real VU
    if (std::abs (next - needle) > 0.02f) { needle = next; if (! ppm) repaint(); }
}

/** A meter's bezel: a black moulding with a lip of light on its top edge and its window recessed. */
static juce::Rectangle<float> drawMeterBezel (juce::Graphics& g, juce::Rectangle<float> r)
{
    g.setColour (juce::Colours::black.withAlpha (0.45f));
    g.fillRoundedRectangle (r.translated (0.0f, 1.5f), 5.0f);
    g.setGradientFill (juce::ColourGradient (juce::Colour (0xff2e2f2e), r.getX(), r.getY(), juce::Colour (0xff0a0a0a), r.getX(), r.getBottom(), false));
    g.fillRoundedRectangle (r, 5.0f);
    g.setColour (juce::Colours::white.withAlpha (0.10f));
    g.drawHorizontalLine ((int) r.getY() + 1, r.getX() + 4.0f, r.getRight() - 4.0f);
    auto face = r.reduced (juce::jmax (3.0f, r.getWidth() * 0.045f));
    g.setColour (juce::Colour (0xff050505));
    g.fillRoundedRectangle (face.expanded (1.0f), 3.0f);
    return face;
}

void VUMeter::paintGlass (juce::Graphics& g, juce::Rectangle<float> face)
{
    // the shadow the bezel throws on the face, and a reflection across the glass
    g.setGradientFill (juce::ColourGradient (juce::Colours::black.withAlpha (0.35f), face.getX(), face.getY(),
                                             juce::Colours::transparentBlack, face.getX(), face.getY() + face.getHeight() * 0.2f, false));
    g.fillRoundedRectangle (face, 2.5f);
    juce::Path sheen;
    sheen.startNewSubPath (face.getX(), face.getY());
    sheen.lineTo (face.getX() + face.getWidth() * 0.62f, face.getY());
    sheen.lineTo (face.getX() + face.getWidth() * 0.38f, face.getBottom());
    sheen.lineTo (face.getX(), face.getBottom());
    sheen.closeSubPath();
    juce::Graphics::ScopedSaveState clip (g);
    g.reduceClipRegion (face.toNearestInt());
    g.setGradientFill (juce::ColourGradient (juce::Colours::white.withAlpha (0.16f), face.getX(), face.getY(),
                                             juce::Colours::white.withAlpha (0.0f), face.getX() + face.getWidth() * 0.5f, face.getBottom(), false));
    g.fillPath (sheen);
}

// PPM scale: marks 1..7, 4 = reference level, 4 dB a mark (6 dB between 1 and 2), as in Hawthorne
static float ppmMarkPos (float mark) { return 0.06f + (mark - 1.0f) / 6.0f * 0.88f; }

void VUMeter::paintPpm (juce::Graphics& g)
{
    auto r = getLocalBounds().toFloat();
    auto face = drawMeterBezel (g, r);
    g.setColour (juce::Colour (0xff141414));
    g.fillRoundedRectangle (face, 2.5f);

    const juce::Point<float> pivot (face.getCentreX(), face.getBottom() + face.getHeight() * 0.06f);
    const float radius = face.getHeight() * 0.64f;
    const float span = 0.62f;
    auto angleOf = [span] (float pos) { return -span + 2.0f * span * pos; };
    auto onArc = [&] (float a, float rad) { return pivot.translated (rad * std::sin (a), -rad * std::cos (a)); };
    const bool small = getWidth() < 130;

    const juce::Colour ink (0xfff2f2ee);
    g.setColour (ink);
    g.setFont (Pequod::heading (small ? 8.5f : 10.0f));
    for (int m = 1; m <= 7; ++m)
    {
        const float a = angleOf (ppmMarkPos ((float) m));
        g.drawLine (juce::Line<float> (onArc (a, radius), onArc (a, radius + 5.0f)), 1.4f);
        if (! small || m % 2 == 0 || m == 7)
            g.drawText (juce::String (m), juce::Rectangle<float> (14.0f, 10.0f).withCentre (onArc (a, radius + 12.0f)), juce::Justification::centred);
        if (m < 7)
        {
            const float h = angleOf (ppmMarkPos ((float) m + 0.5f));
            g.drawLine (juce::Line<float> (onArc (h, radius), onArc (h, radius + 2.5f)), 0.9f);
        }
    }
    g.setFont (Pequod::heading (small ? 10.0f : 12.0f));
    g.drawText ("PPM", face.withTrimmedTop (face.getHeight() * 0.52f).withHeight (14.0f), juce::Justification::centred);
    if (caption.isNotEmpty())
    {
        g.setFont (Pequod::heading (8.5f, false));
        g.drawText (caption, face.withTrimmedTop (face.getHeight() * 0.52f + 14.0f).withHeight (11.0f), juce::Justification::centred);
    }

    // needle: white on the black face
    const float mark = ppmDb >= -8.0f ? 4.0f + ppmDb / 4.0f : 2.0f + (ppmDb + 8.0f) / 6.0f;
    const float pos = juce::jlimit (0.0f, 1.06f, mark < 1.0f ? ppmMarkPos (1.0f) * juce::jmax (0.0f, mark) : ppmMarkPos (mark));
    const float a = angleOf (pos);
    {
        juce::Graphics::ScopedSaveState clip (g);
        g.reduceClipRegion (face.toNearestInt());
        g.setColour (juce::Colour (0xfffafafa));
        g.drawLine (juce::Line<float> (onArc (a, radius * 0.25f), onArc (a, radius + 8.0f)), 1.6f);
    }
    g.setColour (juce::Colour (0xff111211));
    g.fillRect (face.withTop (face.getBottom() - 10.0f));
    paintGlass (g, face);
}

void VUMeter::paint (juce::Graphics& g)
{
    if (ppm) { paintPpm (g); return; }
    auto r = getLocalBounds().toFloat();
    auto face = drawMeterBezel (g, r);
    if (backlit)
        // lit from behind: warm and bright low in the middle, falling off to the corners
        g.setGradientFill (juce::ColourGradient (juce::Colour (0xfffff1c8), face.getCentreX(), face.getBottom(),
                                                 juce::Colour (0xffd2bb80), face.getX(), face.getY(), true));
    else
        g.setGradientFill (juce::ColourGradient (juce::Colour (0xfff3e8cb), face.getCentreX(), face.getY(),
                                                 juce::Colour (0xffdccfa6), face.getCentreX(), face.getBottom(), false));
    g.fillRoundedRectangle (face, 2.5f);

    // the scale: an arc, -20 at the left, +3 at the right
    const juce::Point<float> pivot (face.getCentreX(), face.getBottom() + face.getHeight() * 0.06f);
    const float radius = face.getHeight() * 0.64f;
    const float span = 0.62f;    // radians either side of vertical
    auto angleOf = [&] (float vu)
    {
        // VU scales are linear in voltage, not dB
        const float v  = std::pow (10.0f, juce::jlimit (-22.0f, 4.0f, vu) / 20.0f);
        const float v0 = std::pow (10.0f, -20.0f / 20.0f), v1 = std::pow (10.0f, 3.0f / 20.0f);
        return -span + 2.0f * span * (v - v0) / (v1 - v0);
    };
    auto onArc = [&] (float a, float rad) { return pivot.translated (rad * std::sin (a), -rad * std::cos (a)); };

    juce::Path arc, red;
    arc.addCentredArc (pivot.x, pivot.y, radius, radius, 0.0f, angleOf (-20.0f), angleOf (0.0f), true);
    red.addCentredArc (pivot.x, pivot.y, radius, radius, 0.0f, angleOf (0.0f), angleOf (3.0f), true);
    g.setColour (juce::Colour (0xff1b1a16));
    g.strokePath (arc, juce::PathStrokeType (1.4f));
    g.setColour (juce::Colour (0xffb8261b));
    g.strokePath (red, juce::PathStrokeType (3.5f));

    g.setFont (Pequod::heading (9.0f));
    for (float vu : { -20.0f, -10.0f, -7.0f, -5.0f, -3.0f, -2.0f, -1.0f, 0.0f, 1.0f, 2.0f, 3.0f })
    {
        const float a = angleOf (vu);
        g.setColour (vu > 0.0f ? juce::Colour (0xffb8261b) : juce::Colour (0xff1b1a16));
        g.drawLine (juce::Line<float> (onArc (a, radius), onArc (a, radius + 5.0f)), 1.2f);
        const bool small = getWidth() < 130;    // a channel's meter: fewer numbers, or they run together
        if (small ? (vu == -10.0f || vu == 0.0f || vu == 3.0f)
                  : (vu == -20.0f || vu == -10.0f || vu == -5.0f || vu == -3.0f || vu == 0.0f || vu == 3.0f))
        {
            const auto p = onArc (a, radius + 12.0f);
            g.drawText (juce::String ((int) std::abs (vu)), juce::Rectangle<float> (18.0f, 10.0f).withCentre (p), juce::Justification::centred);
        }
    }
    g.setColour (juce::Colour (0xff1b1a16));
    g.setFont (Pequod::heading (12.0f));
    g.drawText ("VU", face.withTrimmedTop (face.getHeight() * 0.52f).withHeight (14.0f), juce::Justification::centred);
    g.setFont (Pequod::heading (8.5f, false));
    g.drawText (caption, face.withTrimmedTop (face.getHeight() * 0.52f + 14.0f).withHeight (11.0f), juce::Justification::centred);

    // needle, and its shadow on the face
    const float a = angleOf (needle);
    {
        juce::Graphics::ScopedSaveState clip (g);
        g.reduceClipRegion (face.toNearestInt());
        g.setColour (juce::Colours::black.withAlpha (0.16f));
        g.drawLine (juce::Line<float> (onArc (a, radius * 0.25f).translated (2.0f, 2.5f), onArc (a, radius + 8.0f).translated (2.0f, 2.5f)), 1.8f);
        g.setColour (juce::Colour (0xff141414));
        g.drawLine (juce::Line<float> (onArc (a, radius * 0.25f), onArc (a, radius + 8.0f)), 1.6f);
    }
    // the needle's pivot cover
    g.setGradientFill (juce::ColourGradient (juce::Colour (0xff2a2b2a), face.getX(), face.getBottom() - 10.0f, juce::Colour (0xff0b0b0b), face.getX(), face.getBottom(), false));
    g.fillRect (face.withTop (face.getBottom() - 10.0f));
    paintGlass (g, face);
}

//==============================================================================
Fader::Fader() : juce::Slider (juce::Slider::LinearVertical, juce::Slider::NoTextBox)
{
    setRange (faderMinDb, faderMaxDb, 0.1);
    setSkewFactorFromMidPoint (-14.0);
    setDoubleClickReturnValue (true, 0.0);
    setVelocityBasedMode (false);
    setMouseDragSensitivity (400);
    setScrollWheelEnabled (false);       // the wheel scrolls the console, it never moves a fader
    setWantsKeyboardFocus (false);
    setPopupDisplayEnabled (false, false, nullptr);
}

juce::String Fader::getTextFromValue (double v)
{
    if (v <= faderMinDb + 0.05) return "-inf";
    return (v > 0.05 ? "+" : "") + juce::String (v, 1);
}

double Fader::getValueFromText (const juce::String& t)
{
    if (t.containsIgnoreCase ("inf")) return faderMinDb;
    return t.retainCharacters ("-+.0123456789").getDoubleValue();
}

void Fader::paint (juce::Graphics& g)
{
    if (skin != nullptr && skin->rotaryFaders)        paintRotary (g);
    else if (skin != nullptr && skin->quadrantFaders) paintQuadrant (g);
    else                                              paintStraight (g);
}

void Fader::paintRotary (juce::Graphics& g)
{
    // A rotary attenuator, as on the broadcast boards and the 610 desks: a big black knob with a
    // skirt, on a dial engraved round it. Drag up and down as on a fader; clockwise is louder.
    const auto& s = *skin;
    auto r = getLocalBounds().toFloat();
    const float size = juce::jmin (r.getWidth(), r.getHeight());
    const auto c = r.getCentre();
    const float dialR = size * 0.47f, skirtR = size * 0.36f, capR = size * 0.25f;
    const float start = juce::MathConstants<float>::pi * -0.78f, end = juce::MathConstants<float>::pi * 0.78f;
    auto angleOf = [&] (double db) { return start + (end - start) * (float) valueToProportionOfLength (db); };
    auto at = [&] (float a, float rad) { return c.translated (std::sin (a) * rad, -std::cos (a) * rad); };

    // the dial
    g.setFont (Pequod::heading (juce::jlimit (8.0f, 10.5f, size * 0.09f), false));
    for (double db : { 10.0, 5.0, 0.0, -5.0, -10.0, -20.0, -30.0, -40.0, -60.0 })
    {
        const float a = angleOf (db);
        g.setColour (db == 0.0 ? s.accent : s.engraving);
        g.drawLine (juce::Line<float> (at (a, skirtR + 3.0f), at (a, dialR - 6.0f)), db == 0.0 ? 1.8f : 1.1f);
        if (db == 10.0 || db == 0.0 || db == -10.0 || db == -30.0 || db == -60.0)
        {
            const auto p = at (a, dialR + 2.0f);
            g.drawText (db <= faderMinDb ? juce::String (juce::CharPointer_UTF8 ("\xe2\x88\x9e")) : (db > 0.0 ? "+" : "") + juce::String ((int) std::abs (db)),
                        juce::Rectangle<float> (24.0f, 11.0f).withCentre (p), juce::Justification::centred, false);
        }
    }
    const float a = angleOf (getValue());
    // the skirt: black bakelite, fluted, with a white line on it
    g.setColour (juce::Colours::black.withAlpha (0.4f));
    g.fillEllipse (juce::Rectangle<float> (skirtR * 2.0f, skirtR * 2.0f).withCentre (c.translated (1.5f, 3.0f)));
    g.setGradientFill (juce::ColourGradient (juce::Colour (0xff3a3a3a), c.x - skirtR, c.y - skirtR, juce::Colour (0xff050505), c.x + skirtR, c.y + skirtR, true));
    g.fillEllipse (juce::Rectangle<float> (skirtR * 2.0f, skirtR * 2.0f).withCentre (c));
    g.setColour (juce::Colours::black);
    for (int i = 0; i < 24; ++i)
    {
        const float f = juce::MathConstants<float>::twoPi * (float) i / 24.0f + a;
        g.drawLine (juce::Line<float> (at (f, capR + 1.0f), at (f, skirtR - 1.0f)), 0.8f);
    }
    // the cap: a dome
    g.setGradientFill (juce::ColourGradient (juce::Colour (0xff4a4a4a), c.x - capR * 0.6f, c.y - capR * 0.7f, juce::Colour (0xff0d0d0d), c.x + capR, c.y + capR, true));
    g.fillEllipse (juce::Rectangle<float> (capR * 2.0f, capR * 2.0f).withCentre (c));
    g.setColour (juce::Colours::white.withAlpha (0.10f));
    g.fillEllipse (juce::Rectangle<float> (capR * 0.9f, capR * 0.5f).withCentre (c.translated (-capR * 0.25f, -capR * 0.45f)));
    g.setColour (getValue() <= faderMinDb + 0.05 ? juce::Colour (0xff7a7a7a) : juce::Colour (0xfff4efe0));
    g.drawLine (juce::Line<float> (at (a, capR * 0.35f), at (a, skirtR - 2.0f)), 2.6f);
}

void Fader::paintStraight (juce::Graphics& g)
{
    auto r = getLocalBounds().toFloat();
    const float capH = 34.0f, inset = capH * 0.5f;
    const float top = r.getY() + inset, bottom = r.getBottom() - inset;
    auto yOf = [&] (double db) { return (float) (bottom - (bottom - top) * valueToProportionOfLength (db)); };

    g.setFont (Pequod::body (9.5f));
    for (double db : { 10.0, 5.0, 0.0, -5.0, -10.0, -20.0, -30.0, -40.0, -60.0 })
    {
        const float y = yOf (db);
        const bool unity = db == 0.0;
        g.setColour (unity ? (skin != nullptr ? skin->accent : Pequod::Colours::mustard)
                           : (skin != nullptr ? skin->engravingDim : Pequod::Colours::textDim.withAlpha (0.6f)));
        g.drawHorizontalLine ((int) y, r.getX(), r.getX() + (unity ? 10.0f : 6.0f));
        g.drawText (db <= faderMinDb ? juce::String (juce::CharPointer_UTF8 ("\xe2\x88\x9e")) : (db > 0.0 ? "+" : "") + juce::String ((int) std::abs (db)),
                    juce::Rectangle<float> (r.getX() + 10.0f, y - 6.0f, 20.0f, 12.0f), juce::Justification::centredLeft, false);
    }

    // the slot, cut through the panel: dark, its far edge catching the light
    auto slot = juce::Rectangle<float> (6.0f, bottom - top + 10.0f).withCentre ({ r.getCentreX() + 8.0f, (top + bottom) * 0.5f });
    g.setColour (juce::Colour (0xff050505));
    g.fillRoundedRectangle (slot, 2.5f);
    g.setColour (juce::Colours::black.withAlpha (0.35f));
    g.drawVerticalLine ((int) slot.getX() - 1, slot.getY() + 2.0f, slot.getBottom() - 2.0f);
    g.setColour (juce::Colours::white.withAlpha (0.12f));
    g.drawVerticalLine ((int) slot.getRight(), slot.getY() + 2.0f, slot.getBottom() - 2.0f);

    // the cap: a long-throw fader's knob - a moulded block with a finger dip and a white line
    const float y = yOf (getValue());
    auto base = skin != nullptr ? (isMain && ! skin->mainFaderCap.isTransparent() ? skin->mainFaderCap : skin->faderCap) : juce::Colour (0xff3e4247);
    auto cap = juce::Rectangle<float> (30.0f, capH).withCentre ({ slot.getCentreX(), y });
    // its shadow on the panel: soft, as from a light over the desk
    wear::shadow (g, cap, 3.5f, 5.0f, 0.55f);
    const bool off = getValue() <= faderMinDb + 0.05;
    if (skin != nullptr && skin->capStyle != 0)
    {
        paintCap (g, cap, base, off);
        return;
    }
    g.setGradientFill (juce::ColourGradient (base.brighter (0.35f), cap.getX(), cap.getY(), base.darker (0.45f), cap.getX(), cap.getBottom(), false));
    g.fillRoundedRectangle (cap, 3.5f);
    // the dip: darker towards the middle, lit on its lower lip
    auto dip = cap.reduced (3.0f, 5.0f);
    g.setGradientFill (juce::ColourGradient (base.darker (0.5f), dip.getX(), dip.getY(), base.brighter (0.15f), dip.getX(), dip.getBottom(), false));
    g.fillRoundedRectangle (dip, 2.5f);
    g.setColour (juce::Colours::white.withAlpha (0.18f));
    g.drawHorizontalLine ((int) cap.getY() + 1, cap.getX() + 3.0f, cap.getRight() - 3.0f);
    g.setColour (juce::Colours::black.withAlpha (0.6f));
    g.drawRoundedRectangle (cap, 3.5f, 0.8f);
    const bool lightCap = base.getPerceivedBrightness() > 0.55f;
    g.setColour (getValue() <= faderMinDb + 0.05 ? juce::Colour (0xff7a7a7a)
                                                 : (lightCap ? juce::Colour (0xff111111) : juce::Colour (0xfff4f2ea)));
    g.fillRect (cap.getX() + 2.0f, y - 1.0f, cap.getWidth() - 4.0f, 2.0f);
}

void Fader::paintCap (juce::Graphics& g, juce::Rectangle<float> cap, juce::Colour base, bool off) const
{
    const auto& s = *skin;
    const float y = cap.getCentreY();
    const auto lineInk = off ? juce::Colour (0xff7a7a7a) : base.getPerceivedBrightness() > 0.55f ? juce::Colour (0xff111111) : juce::Colour (0xfff4f2ea);
    switch (s.capStyle)
    {
        case 1:
        {
            // a chunky black block: square shoulders, a ridge across its top, a white line
            g.setGradientFill (juce::ColourGradient (base.brighter (0.25f), cap.getX(), cap.getY(), base.darker (0.5f), cap.getX(), cap.getBottom(), false));
            g.fillRoundedRectangle (cap, 1.5f);
            g.setColour (juce::Colours::white.withAlpha (0.10f));
            g.fillRect (cap.withHeight (cap.getHeight() * 0.42f).reduced (2.0f, 2.0f));
            g.setColour (juce::Colours::black.withAlpha (0.7f));
            g.drawRoundedRectangle (cap, 1.5f, 0.8f);
            g.setColour (lineInk);
            g.fillRect (cap.getX() + 3.0f, y - 1.0f, cap.getWidth() - 6.0f, 2.0f);
            break;
        }
        case 2:
        {
            // a slanted cap: its top face (lit) leaning back, its front face in shade, a line across the top
            auto top = cap.withHeight (cap.getHeight() * 0.58f), front = cap.withTrimmedTop (top.getHeight());
            g.setGradientFill (juce::ColourGradient (base.brighter (0.45f), top.getX(), top.getY(), base.brighter (0.1f), top.getX(), top.getBottom(), false));
            g.fillRoundedRectangle (top.withBottom (top.getBottom() + 3.0f), 3.0f);
            g.setGradientFill (juce::ColourGradient (base.darker (0.25f), front.getX(), front.getY(), base.darker (0.6f), front.getX(), front.getBottom(), false));
            g.fillRoundedRectangle (front, 2.5f);
            g.setColour (juce::Colours::white.withAlpha (0.25f));
            g.drawHorizontalLine ((int) top.getY() + 1, top.getX() + 3.0f, top.getRight() - 3.0f);
            g.setColour (juce::Colours::black.withAlpha (0.55f));
            g.drawRoundedRectangle (cap, 3.0f, 0.8f);
            g.setColour (lineInk);
            g.fillRect (cap.getX() + 3.0f, top.getCentreY() - 1.0f, cap.getWidth() - 6.0f, 2.0f);
            break;
        }
        case 3:
        {
            // a square cap with a coloured insert along its top
            g.setGradientFill (juce::ColourGradient (base.brighter (0.3f), cap.getX(), cap.getY(), base.darker (0.5f), cap.getX(), cap.getBottom(), false));
            g.fillRoundedRectangle (cap, 2.0f);
            const auto ins = isMain && ! s.mainCapInsert.isTransparent() ? s.mainCapInsert : s.capInsert;
            auto stripe = juce::Rectangle<float> (cap.getWidth() - 6.0f, 6.0f).withCentre ({ cap.getCentreX(), y });
            g.setColour (off ? ins.withSaturation (0.0f).darker (0.4f) : ins);
            g.fillRoundedRectangle (stripe, 1.5f);
            g.setColour (juce::Colours::white.withAlpha (0.3f));
            g.drawHorizontalLine ((int) stripe.getY(), stripe.getX() + 1.0f, stripe.getRight() - 1.0f);
            g.setColour (juce::Colours::black.withAlpha (0.6f));
            g.drawRoundedRectangle (cap, 2.0f, 0.8f);
            break;
        }
        default:
        {
            // a chrome-topped cap: a polished plate on a dark body, a coloured line across it
            g.setColour (base);
            g.fillRoundedRectangle (cap, 3.0f);
            auto plate = cap.reduced (2.5f, 3.0f);
            juce::ColourGradient chrome (juce::Colour (0xffeef0ee), plate.getX(), plate.getY(), juce::Colour (0xff7d817f), plate.getX(), plate.getBottom(), false);
            chrome.addColour (0.45, juce::Colour (0xffb8bcba));
            chrome.addColour (0.55, juce::Colour (0xff9a9e9c));
            g.setGradientFill (chrome);
            g.fillRoundedRectangle (plate, 2.0f);
            const auto ins = isMain && ! s.mainCapInsert.isTransparent() ? s.mainCapInsert : juce::Colour (0xff111111);
            g.setColour (off ? juce::Colour (0xff6a6a6a) : ins);
            g.fillRect (plate.getX() + 1.0f, y - 1.2f, plate.getWidth() - 2.0f, 2.4f);
            g.setColour (juce::Colours::black.withAlpha (0.6f));
            g.drawRoundedRectangle (cap, 3.0f, 0.8f);
            break;
        }
    }
}

void Fader::paintQuadrant (juce::Graphics& g)
{
    // A Painton quadrant fader: the lever swings on an arc under the panel, but from above you
    // see a straight slot in a chrome plate, with the lever's black knob riding along it.
    // Up is louder.
    const auto& s = *skin;
    auto r = getLocalBounds().toFloat();
    const float knobH = 22.0f, inset = knobH * 0.5f + 6.0f;
    const float top = r.getY() + inset, bottom = r.getBottom() - inset;
    const float len = bottom - top;
    const float x = r.getRight() - 16.0f;
    auto yOf = [&] (double db) { return (float) (bottom - len * valueToProportionOfLength (db)); };

    // chrome plate, the slot down its middle
    auto plate = juce::Rectangle<float> (18.0f, len + 26.0f).withCentre ({ x, (top + bottom) * 0.5f });
    g.setGradientFill (juce::ColourGradient (juce::Colour (0xffd4d7d2), plate.getX(), plate.getY(),
                                             juce::Colour (0xff8e918c), plate.getRight(), plate.getY(), false));
    g.fillRoundedRectangle (plate, 3.0f);
    g.setColour (juce::Colour (0xff5d605b));
    g.drawRoundedRectangle (plate, 3.0f, 0.8f);
    for (float y : { plate.getY() + 5.0f, plate.getBottom() - 5.0f })
        Pequod::drawScrew (g, { x, y }, 2.4f);
    g.setColour (juce::Colour (0xff0d0e0d));
    g.fillRoundedRectangle (juce::Rectangle<float> (4.0f, len + 4.0f).withCentre ({ x, (top + bottom) * 0.5f }), 2.0f);

    // engraved scale, left of the plate
    g.setFont (Pequod::heading (9.5f, false));
    for (double db : { 10.0, 5.0, 0.0, -5.0, -10.0, -20.0, -30.0, -40.0, -60.0 })
    {
        const float y = yOf (db);
        const bool unity = db == 0.0;
        g.setColour (unity ? s.accent : s.engravingDim);
        g.drawLine (plate.getX() - 9.0f, y, plate.getX() - 3.0f, y, unity ? 1.6f : 1.0f);
        g.drawText (db <= faderMinDb ? juce::String (juce::CharPointer_UTF8 ("\xe2\x88\x9e")) : (db > 0.0 ? "+" : "") + juce::String ((int) std::abs (db)),
                    juce::Rectangle<float> (plate.getX() - 36.0f, y - 6.0f, 25.0f, 12.0f), juce::Justification::centredRight, false);
    }

    // the lever's knob: black, rounded, with a white line across it
    const float y = yOf (getValue());
    auto knob = juce::Rectangle<float> (26.0f, knobH).withCentre ({ x, y });
    g.setColour (juce::Colours::black.withAlpha (0.35f));
    g.fillRoundedRectangle (knob.translated (1.5f, 2.5f), 6.0f);
    g.setGradientFill (juce::ColourGradient (juce::Colour (0xff3d3d3d), x, knob.getY(), juce::Colour (0xff0a0a0a), x, knob.getBottom(), false));
    g.fillRoundedRectangle (knob, 6.0f);
    g.setColour (getValue() <= faderMinDb + 0.05 ? juce::Colour (0xff6a6a6a) : juce::Colour (0xfff2eee0));
    g.fillRect (knob.getX() + 4.0f, y - 1.0f, knob.getWidth() - 8.0f, 2.0f);
}

//==============================================================================
DeskKnob::DeskKnob() : juce::Slider (juce::Slider::RotaryHorizontalVerticalDrag, juce::Slider::NoTextBox)
{
    setWantsKeyboardFocus (false);
    setScrollWheelEnabled (false);       // the wheel never turns a knob
    setMouseDragSensitivity (180);
}

void DeskKnob::paint (juce::Graphics& g)
{
    if (skin == nullptr || ! skin->bakeliteKnobs)
    {
        juce::Slider::paint (g);
        return;
    }

    const auto rp = getRotaryParameters();
    auto r = getLocalBounds().toFloat();
    const float size = juce::jmin (r.getWidth(), r.getHeight());
    const auto c = r.getCentre();
    const float knobR = size * 0.36f;
    const float pos = (float) valueToProportionOfLength (getValue());
    const float angle = rp.startAngleRadians + pos * (rp.endAngleRadians - rp.startAngleRadians);

    // a dot for each switch position (or the ends and the middle for a smooth control)
    const double interval = getInterval();
    const int steps = interval > 0.0 ? (int) std::round ((getMaximum() - getMinimum()) / interval) : 0;
    g.setColour (skin->engraving);
    auto dot = [&] (float p, float rad)
    {
        const float a = rp.startAngleRadians + p * (rp.endAngleRadians - rp.startAngleRadians);
        g.fillEllipse (juce::Rectangle<float> (rad * 2.0f, rad * 2.0f).withCentre (c.translated (std::sin (a) * size * 0.47f, -std::cos (a) * size * 0.47f)));
    };
    if (steps > 0 && steps <= 30)
        for (int i = 0; i <= steps; ++i) dot ((float) i / (float) steps, i == steps / 2 ? 1.6f : 1.0f);
    else
        for (float p : { 0.0f, 0.5f, 1.0f }) dot (p, 1.4f);

    if (skin->knobStyle == 3)
    {
        // a chicken-head: a round boss with a tapering pointer that is the knob, in bakelite
        const auto body = cap.isTransparent() ? juce::Colour (0xff141414) : cap;
        auto shape = [&] (juce::Point<float> o)
        {
            // one outline: a round boss that draws out into a long tapering beak
            juce::Path p;
            const float b = knobR * 0.62f;
            p.startNewSubPath (o.x - b, o.y);
            p.cubicTo (o.x - b, o.y + b * 1.35f, o.x + b, o.y + b * 1.35f, o.x + b, o.y);
            p.cubicTo (o.x + b, o.y - knobR * 0.45f, o.x + knobR * 0.20f, o.y - knobR * 0.95f, o.x + knobR * 0.09f, o.y - knobR * 1.22f);
            p.quadraticTo (o.x, o.y - knobR * 1.32f, o.x - knobR * 0.09f, o.y - knobR * 1.22f);
            p.cubicTo (o.x - knobR * 0.20f, o.y - knobR * 0.95f, o.x - b, o.y - knobR * 0.45f, o.x - b, o.y);
            p.closeSubPath();
            p.applyTransform (juce::AffineTransform::rotation (angle, o.x, o.y));
            return p;
        };
        g.setColour (juce::Colours::black.withAlpha (0.4f));
        g.fillPath (shape (c.translated (1.5f, 2.5f)));
        const auto path = shape (c);
        g.setGradientFill (juce::ColourGradient (body.brighter (0.55f), c.x - knobR, c.y - knobR, body.darker (0.6f), c.x + knobR, c.y + knobR, true));
        g.fillPath (path);
        g.setColour (juce::Colours::black.withAlpha (0.6f));
        g.strokePath (path, juce::PathStrokeType (0.8f));
        // the white line inlaid along the pointer
        const bool light = body.getPerceivedBrightness() > 0.55f;
        g.setColour (light ? juce::Colour (0xff111111) : juce::Colour (0xfff4f1e6));
        g.drawLine (juce::Line<float> (c.translated (std::sin (angle) * knobR * 0.15f, -std::cos (angle) * knobR * 0.15f),
                                       c.translated (std::sin (angle) * knobR * 1.08f, -std::cos (angle) * knobR * 1.08f)), 1.8f);
        return;
    }
    if (skin->knobStyle == 1)
    {
        // straight-sided anodised aluminium (coloured by section on the Trident), a black line for a pointer
        const auto tint = cap.isTransparent() ? juce::Colour (0xffcfd1d2) : cap;
        g.setColour (juce::Colours::black.withAlpha (0.35f));
        g.fillEllipse (juce::Rectangle<float> (knobR * 2.0f, knobR * 2.0f).withCentre (c.translated (1.0f, 2.0f)));
        g.setGradientFill (juce::ColourGradient (tint.brighter (0.45f), c.x - knobR, c.y - knobR, tint.darker (0.45f), c.x + knobR, c.y + knobR, true));
        g.fillEllipse (juce::Rectangle<float> (knobR * 2.0f, knobR * 2.0f).withCentre (c));
        g.setColour (juce::Colour (0xff6b6d6f));
        g.drawEllipse (juce::Rectangle<float> (knobR * 2.0f, knobR * 2.0f).withCentre (c), 0.8f);
        // the top: brushed rings
        g.setColour (tint.brighter (0.2f));
        g.fillEllipse (juce::Rectangle<float> (knobR * 1.3f, knobR * 1.3f).withCentre (c));
        for (float k = 0.25f; k < 0.65f; k += 0.08f)
        {
            g.setColour ((k > 0.45f ? juce::Colours::white : juce::Colours::black).withAlpha (0.06f));
            g.drawEllipse (juce::Rectangle<float> (knobR * 2.0f * k, knobR * 2.0f * k).withCentre (c), 0.7f);
        }
        g.setColour (tint.getPerceivedBrightness() > 0.45f ? juce::Colour (0xff111111) : juce::Colour (0xfff4f4f2));
        g.drawLine (juce::Line<float> (c.translated (std::sin (angle) * knobR * 0.2f, -std::cos (angle) * knobR * 0.2f),
                                       c.translated (std::sin (angle) * knobR * 0.95f, -std::cos (angle) * knobR * 0.95f)), 2.0f);
        return;
    }
    if (skin->knobStyle == 2)
    {
        // a grey skirted knob with a coloured cap
        g.setColour (juce::Colours::black.withAlpha (0.35f));
        g.fillEllipse (juce::Rectangle<float> (knobR * 2.0f, knobR * 2.0f).withCentre (c.translated (1.0f, 2.0f)));
        g.setGradientFill (juce::ColourGradient (juce::Colour (0xff5b5e62), c.x - knobR, c.y - knobR, juce::Colour (0xff1d1f21), c.x + knobR, c.y + knobR, true));
        g.fillEllipse (juce::Rectangle<float> (knobR * 2.0f, knobR * 2.0f).withCentre (c));
        const auto capColour = cap.isTransparent() ? juce::Colour (0xff7d8186) : cap;
        g.setGradientFill (juce::ColourGradient (capColour.brighter (0.35f), c.x - knobR * 0.6f, c.y - knobR * 0.6f, capColour.darker (0.3f), c.x + knobR * 0.6f, c.y + knobR * 0.6f, true));
        g.fillEllipse (juce::Rectangle<float> (knobR * 1.25f, knobR * 1.25f).withCentre (c));
        g.setColour (juce::Colour (0xfff4f4f2));
        g.drawLine (juce::Line<float> (c.translated (std::sin (angle) * knobR * 0.3f, -std::cos (angle) * knobR * 0.3f),
                                       c.translated (std::sin (angle) * knobR * 0.98f, -std::cos (angle) * knobR * 0.98f)), 2.0f);
        return;
    }

    // black bakelite, with a fluted edge
    g.setColour (juce::Colours::black.withAlpha (0.35f));
    g.fillEllipse (juce::Rectangle<float> (knobR * 2.0f, knobR * 2.0f).withCentre (c.translated (1.0f, 2.0f)));
    g.setGradientFill (juce::ColourGradient (juce::Colour (0xff3c3c3c), c.x - knobR, c.y - knobR,
                                             juce::Colour (0xff070707), c.x + knobR, c.y + knobR, true));
    g.fillEllipse (juce::Rectangle<float> (knobR * 2.0f, knobR * 2.0f).withCentre (c));
    g.setColour (juce::Colour (0xff000000));
    for (int i = 0; i < 18; ++i)
    {
        const float a = juce::MathConstants<float>::twoPi * (float) i / 18.0f + angle;
        g.drawLine (juce::Line<float> (c.translated (std::sin (a) * knobR * 0.86f, -std::cos (a) * knobR * 0.86f),
                                       c.translated (std::sin (a) * knobR, -std::cos (a) * knobR)), 1.0f);
    }
    g.setColour (juce::Colour (0xff2a2a2a));
    g.fillEllipse (juce::Rectangle<float> (knobR * 1.3f, knobR * 1.3f).withCentre (c));
    // the white pointer
    g.setColour (juce::Colour (0xfff4f1e6));
    g.drawLine (juce::Line<float> (c.translated (std::sin (angle) * knobR * 0.25f, -std::cos (angle) * knobR * 0.25f),
                                   c.translated (std::sin (angle) * knobR * 0.95f, -std::cos (angle) * knobR * 0.95f)), 2.2f);
}

//==============================================================================
void LampButton::paintButton (juce::Graphics& g, bool over, bool down)
{
    // a square push-button in a black bezel: its cap a lamp - dark when off, glowing when on
    auto r = getLocalBounds().toFloat().reduced (1.0f);
    const bool on = getToggleState();
    g.setColour (juce::Colours::black.withAlpha (0.5f));
    g.fillRoundedRectangle (r.translated (0.0f, 1.0f), 3.0f);
    g.setColour (juce::Colour (0xff0b0b0b));
    g.fillRoundedRectangle (r, 3.0f);
    auto cap = r.reduced (2.5f).translated (0.0f, down ? 1.0f : 0.0f);
    if (on)
    {
        g.setColour (lamp.withAlpha (0.35f));
        g.fillRoundedRectangle (r.expanded (1.5f), 4.0f);
        g.setGradientFill (juce::ColourGradient (lamp.brighter (0.6f), cap.getCentreX(), cap.getCentreY(), lamp.darker (0.15f), cap.getX(), cap.getY(), true));
    }
    else
        g.setGradientFill (juce::ColourGradient (lamp.withMultipliedSaturation (0.35f).withMultipliedBrightness (0.42f), cap.getX(), cap.getY(),
                                                 lamp.withMultipliedSaturation (0.3f).withMultipliedBrightness (0.25f), cap.getX(), cap.getBottom(), false));
    g.fillRoundedRectangle (cap, 2.0f);
    g.setColour (juce::Colours::white.withAlpha (over ? 0.22f : 0.12f));
    g.drawHorizontalLine ((int) cap.getY() + 1, cap.getX() + 2.0f, cap.getRight() - 2.0f);
    g.setColour (on ? juce::Colour (0xff1a1410) : juce::Colours::white.withAlpha (0.55f));
    g.setFont (Pequod::heading (juce::jmin (11.5f, cap.getHeight() * 0.62f)));
    g.drawText (getButtonText(), cap, juce::Justification::centred, false);
    juce::ignoreUnused (skin);
}

//==============================================================================
static juce::String signedDb (double v)
{
    const int i = juce::roundToInt (v);
    return i == 0 ? juce::String ("0") : (i > 0 ? "+" : "") + juce::String (i);
}

static juce::String presenceLabel (int i)
{
    if (presenceIsShelf (i)) return "10k SHELF";
    const float hz = presenceHz (i);
    return hz >= 1000.0f ? juce::String (hz / 1000.0f, std::fmod (hz, 1000.0f) != 0.0f ? 1 : 0) + "k" : juce::String ((int) hz);
}

static juce::String sendText (double v)
{
    return v <= echoMinDb + 0.05 ? juce::String ("OFF") : signedDb (v);
}

ChannelStrip::ChannelStrip (MixEngine& e, int i, juce::StringArray& n) : engine (e), index (i), names (n)
{
    nameLabel.setEditable (false, true, false);
    nameLabel.setJustificationType (juce::Justification::centred);
    nameLabel.setFont (Pequod::heading (13.0f));
    nameLabel.onTextChange = [this]
    {
        // a name typed here wins; clear it (or type Hawthorne's) to follow Hawthorne again
        auto t = nameLabel.getText().trim().substring (0, 24);
        if (onRenameTrack)
        {
            // inside MELVILLE one name per track, kept on the reel
            if (t.isNotEmpty() && t != hawthorneName) onRenameTrack (index, t);
            showName();
            return;
        }
        if (t == juce::String (index + 1) || t == hawthorneName) t = {};
        names.set (index, t);
        showName();
        changed();
    };
    addAndMakeVisible (nameLabel);

    // GAIN: the channel amp's input, switched in 2 dB steps
    input.setRange (-10.0, 20.0, 0.5);
    input.setDoubleClickReturnValue (true, 0.0);
    input.setTooltip ("GAIN into the valve channel amp (double-click for 0). Push it to drive the valves; bring the fader down to match.");
    input.onValueChange = [this] { engine.strip (index).inputDb = (float) input.getValue(); repaint(); changed(); };

    treble.setRange (-10.0, 10.0, 0.5);
    treble.setDoubleClickReturnValue (true, 0.0);
    treble.setTooltip ("TREBLE (double-click for flat). Pop: lift is a bell at 5 kHz, cut a shelf at 10 kHz. Classic: a 10 kHz shelf.");
    treble.onValueChange = [this] { engine.strip (index).trebleDb = (float) treble.getValue(); repaint(); changed(); };

    bass.setRange (-10.0, 10.0, 0.5);
    bass.setDoubleClickReturnValue (true, 0.0);
    bass.setTooltip ("BASS: a 100 Hz shelf (double-click for flat)");
    bass.onValueChange = [this] { engine.strip (index).bassDb = (float) bass.getValue(); repaint(); changed(); };

    echo.setRange (echoMinDb, 6.0, 0.5);
    echo.setSkewFactorFromMidPoint (-14.0);
    echo.setDoubleClickReturnValue (true, echoMinDb);
    echo.setTooltip ("ECHO send to the chamber, after the fader (double-click for off)");
    echo.onValueChange = [this] { engine.strip (index).echoDb = (float) echo.getValue(); repaint(); changed(); };

    pan.setRange (-1.0, 1.0, 0.01);
    pan.setDoubleClickReturnValue (true, 0.0);
    pan.setTooltip ("Pan (double-click to centre)");
    pan.onValueChange = [this] { engine.strip (index).pan = (float) pan.getValue(); repaint(); changed(); };

    presence.setRange (-10.0, 10.0, 0.5);
    presence.setDoubleClickReturnValue (true, 0.0);
    presence.setTooltip ("PRESENCE: a bell at the frequency on the small switch (double-click for flat)");
    presence.onValueChange = [this] { engine.strip (index).presenceDb = (float) presence.getValue(); repaint(); changed(); };

    presenceFreq.setRange (0.0, numPresenceFreqs - 1, 1.0);
    presenceFreq.setDoubleClickReturnValue (true, 4.0);
    presenceFreq.setTooltip ("Presence frequency: a bell at 500, 800, 1.2k, 1.8k, 2.8k, 4.2k or 6.8k, or a 10 kHz shelf");
    presenceFreq.onValueChange = [this] { engine.strip (index).presenceFreq = (int) presenceFreq.getValue(); repaint(); changed(); };

    comp.setRange (0.0, 24.0, 1.0);
    comp.setDoubleClickReturnValue (true, 0.0);
    comp.setTooltip ("COMPRESS: how hard the channel compressor / limiter is driven (with some make-up gain). The figure is the gain reduction now.");
    comp.onValueChange = [this] { engine.strip (index).compDb = (float) comp.getValue(); repaint(); changed(); };

    recovery.setRange (0.0, numRecoveries - 1, 1.0);
    recovery.setDoubleClickReturnValue (true, 2.0);
    recovery.setTooltip ("RECOVERY: how fast it lets go - 0.1, 0.25, 0.5, 1, 2 or 5 seconds");
    recovery.onValueChange = [this] { engine.strip (index).recovery = (int) recovery.getValue(); repaint(); changed(); };

    for (auto* k : { &input, &treble, &presence, &presenceFreq, &bass, &comp, &recovery, &echo, &pan }) addChildComponent (k);
    pan.setVisible (true);

    compMode.setWantsKeyboardFocus (false);
    compMode.setTooltip ("The channel's compressor: OFF, COMP (2:1) or LIMIT (8:1)");
    compMode.onClick = [this]
    {
        auto& s = engine.strip (index);
        s.compMode = (s.compMode.load() + 1) % 3;
        showCompMode();
        repaint();
        changed();
    };
    addChildComponent (compMode);

    trebleMode.setWantsKeyboardFocus (false);
    trebleMode.setTooltip ("Tone module: POP (treble lift a 4.7 kHz bell, bass reaching higher) or CLASSIC (100 Hz and 10 kHz shelves). Studio Two's desks ran Pop modules.");
    trebleMode.onClick = [this]
    {
        auto& s = engine.strip (index);
        s.classic = ! s.classic.load();
        trebleMode.setButtonText (s.classic.load() ? "CLAS" : "POP");
        changed();
    };
    addChildComponent (trebleMode);

    mute.setClickingTogglesState (true);
    mute.setColour (juce::TextButton::buttonOnColourId, Pequod::Colours::danger);
    mute.setTooltip ("Mute");
    mute.onClick = [this] { engine.strip (index).mute = mute.getToggleState(); changed(); };
    solo.setClickingTogglesState (true);
    solo.setColour (juce::TextButton::buttonOnColourId, juce::Colour (0xffe0c060));
    solo.setTooltip ("Solo (more than one can be soloed)");
    solo.onClick = [this] { engine.strip (index).solo = solo.getToggleState(); changed(); };
    ins.setClickingTogglesState (true);
    ins.setColour (juce::TextButton::buttonOnColourId, juce::Colour (0xffe08a3a));
    ins.setTooltip ("Insert: switches the channel's insert return in, after its EQ and dynamics, before the fader "
                    "(INSERT SEND and RETURN are on MELVILLE's PATCHBAY). The send is always live.");
    ins.onClick = [this] { engine.strip (index).insertIn = ins.getToggleState(); changed(); };
    for (auto* b : { &mute, &solo }) { b->setWantsKeyboardFocus (false); addAndMakeVisible (b); }
    ins.setWantsKeyboardFocus (false);
    addChildComponent (ins);
    ins.setVisible (melville::isHosted());        // (the insert jacks are MELVILLE's)

    fader.setTooltip ("Level (double-click for 0 dB)");
    fader.onValueChange = [this]
    {
        engine.strip (index).gainDb = (float) fader.getValue();
        dbLabel.setText (fader.getTextFromValue (fader.getValue()), juce::dontSendNotification);
        changed();
    };
    addAndMakeVisible (fader);
    addAndMakeVisible (meter);
    addChildComponent (chanVu);

    bandPanel = std::make_unique<BandEqPanel> (engine, index);
    bandPanel->onChanged = [this] { changed(); };
    addChildComponent (*bandPanel);
    dynPanel = std::make_unique<SslDynamicsPanel> (engine, index);
    dynPanel->onChanged = [this] { changed(); };
    addChildComponent (*dynPanel);

    dbLabel.setJustificationType (juce::Justification::centred);
    dbLabel.setFont (Pequod::heading (12.0f, false));
    addAndMakeVisible (dbLabel);

    setDesk (Desk::whitman);
    refreshFromEngine();
}

ChannelStrip::~ChannelStrip() = default;

void ChannelStrip::setDesk (Desk d)
{
    desk = d;
    skin = &DeskSkin::of (d);
    const auto& info = deskInfo (d);
    input.setVisible (info.hasGain);
    treble.setVisible (info.eq == EqStyle::redd || info.eq == EqStyle::tgMk1);
    bass.setVisible (info.eq != EqStyle::none);
    trebleMode.setVisible (info.eq == EqStyle::redd);
    presence.setVisible (info.eq == EqStyle::tgMk4);
    presenceFreq.setVisible (info.eq == EqStyle::tgMk4);
    // a meter on each channel only where the desk had one: in its bridge, as its own kind
    chanVu.setVisible (skin->channelMeters && skin->meterStyle == 0);
    meter.setVisible (skin->channelMeters && skin->meterStyle != 0);
    meter.style = skin->meterStyle;
    chanVu.backlit = skin->backlitMeters;
    mute.lamp = skin->muteLamp;
    solo.lamp = skin->soloLamp;
    ins.lamp = juce::Colour (0xffffa040);
    mute.setSkin (skin);
    solo.setSkin (skin);
    ins.setSkin (skin);
    // the readout window is WHITMAN's own; the old desks show the level on the fader's scale (and while it's dragged)
    dbLabel.setVisible (! skin->bakeliteKnobs);
    fader.setPopupDisplayEnabled (skin->bakeliteKnobs, true, this);
    if (bandPanel != nullptr) bandPanel->setDesk (d);
    if (dynPanel != nullptr) { dynPanel->setVisible (info.sslDynamics); dynPanel->setSkin (skin); }
    echo.setTooltip (juce::String (info.sendName) + " send, after the fader (double-click for off)");
    comp.setVisible (info.hasComp);
    recovery.setVisible (info.hasComp);
    compMode.setVisible (info.hasComp);
    echo.setVisible (info.hasEcho);
    input.setTooltip (info.channelAsym > 0.2f
        ? "GAIN into the valve channel amp (double-click for 0). Push it to drive the valves; bring the fader down to match."
        : "GAIN into the channel amp (double-click for 0). Push it and the transistors get edgy; bring the fader down to match.");
    const bool tg = info.eq == EqStyle::tgMk1 || info.eq == EqStyle::tgMk4;
    const bool redd = info.eq == EqStyle::redd;
    const bool stepped = redd || info.steppedPan;
    pan.setVisible (! info.mono);
    // the REDDs' tone controls and pan pots were switches: EQ in 2 dB steps, pan 5 positions either side of centre
    treble.setRange (-10.0, 10.0, redd ? 2.0 : 0.5);
    bass.setRange (-10.0, 10.0, redd ? 2.0 : 0.5);
    pan.setRange (-1.0, 1.0, stepped ? 0.2 : 0.01);
    bass.setTooltip (tg ? "BASS: a 50 Hz shelf (double-click for flat)"
                        : "BASS, switched in 2 dB steps (double-click for flat). Classic: a 100 Hz shelf. Pop: a broader shelf that reaches up to about 500 Hz.");
    treble.setTooltip (tg ? "TREBLE (double-click for flat): the lift is a bell at 5 kHz, the cut a shelf at 10 kHz"
                          : "TREBLE, switched in 2 dB steps (double-click for flat). Pop: lift is a broad bell at 4.7 kHz, cut a shelf from about 2 kHz. Classic: a 10 kHz shelf.");
    pan.setTooltip (stepped ? "Pan: a switch, 5 positions either side of centre (double-click to centre)" : "Pan (double-click to centre)");
    for (auto* k : { &input, &treble, &presence, &presenceFreq, &bass, &comp, &recovery, &echo, &pan }) k->setSkin (skin);
    fader.setSkin (skin);
    input.cap = d == Desk::neve8028 ? juce::Colour (0xffb8322a) : skin->knobGain;   // the Neve's gain knob is red
    for (auto* k : { &treble, &bass, &presence }) k->cap = skin->knobEq;
    presenceFreq.cap = skin->knobEq;
    for (auto* k : { &comp, &recovery }) k->cap = skin->knobDyn;
    echo.cap = skin->knobSend;
    pan.cap = skin->knobPan;

    nameLabel.setColour (juce::Label::backgroundColourId, juce::Colours::transparentBlack);   // the tape is painted under it
    nameLabel.setColour (juce::Label::textColourId, juce::Colour (0xff1c1c22));             // marker ink
    nameLabel.setColour (juce::Label::textWhenEditingColourId, juce::Colour (0xff1c1c22));
    nameLabel.setColour (juce::Label::backgroundWhenEditingColourId, juce::Colour (0xfff6f3ea));
    dbLabel.setColour (juce::Label::textColourId, skin->accent);
    meter.lowColour = skin->bakeliteKnobs ? juce::Colour (0xffcbbf98) : Pequod::Colours::mustardLo.brighter (0.25f);
    meter.midColour = skin->bakeliteKnobs ? skin->accent : Pequod::Colours::mustard;
    const bool lightPanel = skin->panelTop.getPerceivedBrightness() > 0.6f;
    for (auto* b : std::initializer_list<juce::TextButton*> { &mute, &solo, &trebleMode, &compMode })
    {
        b->setColour (juce::TextButton::buttonColourId, skin->bakeliteKnobs ? juce::Colour (0xff2b2d2b) : Pequod::Colours::panelHi);
        b->setColour (juce::TextButton::textColourOffId, skin->bakeliteKnobs ? (lightPanel ? juce::Colour (0xffeceae2) : skin->engraving) : Pequod::Colours::text);
    }
    if (lightPanel) meter.lowColour = juce::Colour (0xff4b5a63), meter.midColour = skin->accent;
    resized();
    repaint();
}

void ChannelStrip::setHawthorneTrack (const juce::String& name, bool armed)
{
    if (name == hawthorneName && armed == hawthorneArmed) return;
    hawthorneName = name;
    hawthorneArmed = armed;
    showName();
    repaint();
}

void ChannelStrip::showName()
{
    const auto own = names[index];
    const auto shown = own.isNotEmpty() ? own : (hawthorneName.isNotEmpty() ? hawthorneName : juce::String (index + 1));
    nameLabel.setText (shown, juce::dontSendNotification);
    nameLabel.setTooltip (own.isNotEmpty() ? juce::String ("Named here. Double-click to rename; clear it to use the name from Hawthorne.")
                        : hawthorneName.isNotEmpty() ? juce::String ("Name from Hawthorne. Double-click to rename it here.")
                                                     : juce::String ("Double-click to name this track (or name it in Hawthorne)"));
}

void ChannelStrip::refreshFromEngine()
{
    auto& s = engine.strip (index);
    showName();
    pan.setValue (s.pan.load(), juce::dontSendNotification);
    input.setValue (s.inputDb.load(), juce::dontSendNotification);
    treble.setValue (s.trebleDb.load(), juce::dontSendNotification);
    bass.setValue (s.bassDb.load(), juce::dontSendNotification);
    echo.setValue (s.echoDb.load(), juce::dontSendNotification);
    trebleMode.setButtonText (s.classic.load() ? "CLAS" : "POP");
    presence.setValue (s.presenceDb.load(), juce::dontSendNotification);
    presenceFreq.setValue (s.presenceFreq.load(), juce::dontSendNotification);
    comp.setValue (s.compDb.load(), juce::dontSendNotification);
    recovery.setValue (s.recovery.load(), juce::dontSendNotification);
    showCompMode();
    if (bandPanel != nullptr) bandPanel->refresh();
    if (dynPanel != nullptr) dynPanel->refresh();
    mute.setToggleState (s.mute.load(), juce::dontSendNotification);
    solo.setToggleState (s.solo.load(), juce::dontSendNotification);
    ins.setToggleState (s.insertIn.load(), juce::dontSendNotification);
    fader.setValue (s.gainDb.load(), juce::dontSendNotification);
    dbLabel.setText (fader.getTextFromValue (fader.getValue()), juce::dontSendNotification);
    repaint();
}

float ChannelStrip::updateMeter()
{
    const float pk = MixEngine::takePeak (engine.strip (index).peak);
    meter.push (pk);
    chanVu.push (pk);
    auto& s = engine.strip (index);
    const bool d = s.mute.load() || (engine.anySolo() && ! s.solo.load());
    if (d != dimmed) { dimmed = d; repaint(); }
    if (mute.getToggleState() != s.mute.load()) mute.setToggleState (s.mute.load(), juce::dontSendNotification);
    if (solo.getToggleState() != s.solo.load()) solo.setToggleState (s.solo.load(), juce::dontSendNotification);
    if (dynPanel != nullptr && dynPanel->isVisible()) dynPanel->updateMeters();
    if (comp.isVisible())
    {
        const float gr = s.gainReduction.load();
        if (std::abs (gr - shownGr) > 0.4f || (gr < 0.05f) != (shownGr < 0.05f))
        {
            shownGr = gr;
            repaint (comp.getBounds().translated (0, -14).withHeight (14).withX (0).withWidth (getWidth()));
        }
    }
    return pk;
}

void ChannelStrip::showCompMode()
{
    const int m = engine.strip (index).compMode.load();
    compMode.setButtonText (m == 2 ? "LIMIT" : m == 1 ? "COMP" : "OFF");
    compMode.setToggleState (m != 0, juce::dontSendNotification);
    compMode.setColour (juce::TextButton::buttonOnColourId, m == 2 ? juce::Colour (0xffd8492e) : juce::Colour (0xffd9a521));
    compMode.setColour (juce::TextButton::textColourOnId, juce::Colour (0xff111111));
}

void ChannelStrip::drawKnobCaption (juce::Graphics& g, const DeskKnob& k, const juce::String& title, const juce::String& value)
{
    if (! k.isVisible()) return;
    auto b = k.getBounds().toFloat();
    g.setFont (Pequod::heading (11.0f));
    g.setColour (skin->engraving);
    g.drawText (title, juce::Rectangle<float> ((float) getWidth(), 12.0f).withPosition (0.0f, b.getY() - 13.0f).reduced (6.0f, 0.0f),
                skin->bakeliteKnobs ? juce::Justification::centredLeft : juce::Justification::centred, false);
    if (value.isNotEmpty())
    {
        g.setFont (Pequod::heading (11.0f));
        g.setColour (skin->bakeliteKnobs ? skin->accent : skin->engravingDim);
        g.drawText (value, juce::Rectangle<float> ((float) getWidth(), 12.0f).withPosition (0.0f, b.getY() - 13.0f).reduced (6.0f, 0.0f),
                    skin->bakeliteKnobs ? juce::Justification::centredRight : juce::Justification::centred, false);
    }
}

void ChannelStrip::paint (juce::Graphics& g)
{
    auto r = getLocalBounds().toFloat().reduced (2.0f, 0.0f);
    drawPanel (g, r, *skin, ! dimmed, index);
    if (skin->meterBridge && hoodBottom > 0)
    {
        // the meter bridge: a hood across the desk, edge to edge, the meter set into it
        const auto hoodCol = skin->hood.isTransparent() ? skin->frame.brighter (0.15f) : skin->hood;
        auto hb = getLocalBounds().toFloat().withHeight ((float) hoodBottom);
        g.setGradientFill (juce::ColourGradient (hoodCol.brighter (0.18f), hb.getX(), hb.getY(), hoodCol.darker (0.25f), hb.getX(), hb.getBottom(), false));
        g.fillRect (hb);
        g.setColour (juce::Colours::black.withAlpha (0.55f));
        g.fillRect (hb.withTop (hb.getBottom() - 3.0f));                  // its lip's shadow on the panel
        g.setColour (juce::Colours::white.withAlpha (0.10f));
        g.drawHorizontalLine ((int) hb.getBottom() - 4, hb.getX(), hb.getRight());
    }
    if (! trackColour.isTransparent())
    {
        g.setColour (trackColour);
        g.fillRect (r.withHeight (5.0f));        // the track's colour, across the top
    }

    g.setFont (Pequod::heading (11.5f));
    g.setColour (skin->meterBridge ? juce::Colour (0xffd8d8d4) : skin->engraving);
    g.drawText ((skin->bakeliteKnobs ? "CH " : "TRK ") + juce::String (index + 1), r.withTop (12.0f).withHeight (14.0f), juce::Justification::centred);
    if (hawthorneArmed)
    {
        // armed to record in Hawthorne: a red lamp by the number
        const auto lamp = juce::Rectangle<float> (7.0f, 7.0f).withCentre ({ r.getRight() - 11.0f, r.getY() + 19.0f });
        g.setColour (Pequod::Colours::danger.withAlpha (0.35f));
        g.fillEllipse (lamp.expanded (2.5f));
        g.setColour (juce::Colour (0xffe8432f));
        g.fillEllipse (lamp);
    }

    // the fader's reading in a recessed window (WHITMAN's own)
    if (dbLabel.isVisible())
    {
        auto w = dbLabel.getBounds().toFloat().reduced (4.0f, 0.0f);
        g.setColour (skin->well);
        g.fillRoundedRectangle (w, 2.5f);
        g.setColour (juce::Colours::black.withAlpha (0.5f));
        g.drawHorizontalLine ((int) w.getY(), w.getX() + 2.0f, w.getRight() - 2.0f);
        g.setColour (juce::Colours::white.withAlpha (0.10f));
        g.drawHorizontalLine ((int) w.getBottom(), w.getX() + 2.0f, w.getRight() - 2.0f);
    }
    // a strip of white tape under the fader, where the engineer wrote the track's name
    {
        auto t = nameLabel.getBounds().toFloat();
        g.setColour (juce::Colours::black.withAlpha (0.30f));
        g.fillRect (t.translated (0.0f, 1.5f));
        g.setColour (juce::Colour (0xffe9e5d8));
        g.fillRect (t.expanded (0.0f, 1.0f));
        g.setColour (juce::Colours::black.withAlpha (0.08f));
        for (float x : { t.getX(), t.getRight() - 1.0f })            // its torn ends
            for (float y = t.getY() - 1.0f; y < t.getBottom() + 1.0f; y += 3.0f)
                g.fillRect (x + (std::fmod (y * 7.0f, 3.0f) - 1.0f), y, 1.0f, 2.0f);
    }

    if (skin->bakeliteKnobs)
    {
        // engraved rules between the sections: input | EQ | dynamics | sends and pan | mute, solo, fader
        const float x0 = r.getX() + 6.0f, x1 = r.getRight() - 6.0f;
        auto above = [&] (const juce::Component& c, int caption) { if (c.isVisible()) drawSectionRule (g, *skin, x0, x1, (float) (c.getY() - caption) - 4.0f); };
        if (bandPanel != nullptr && bandPanel->isVisible()) above (*bandPanel, -1);
        else if (treble.isVisible()) above (treble, 13);
        else if (bass.isVisible()) above (bass, 13);
        if (dynPanel != nullptr && dynPanel->isVisible()) above (*dynPanel, -1);
        if (comp.isVisible()) above (comp, 13);
        above (echo, 13);
        above (mute, 0);
    }

    const float p = (float) pan.getValue();
    const auto panTxt = std::abs (p) < 0.005f ? juce::String ("C") : (p < 0 ? "L" : "R") + juce::String (juce::roundToInt (std::abs (p) * 100.0f));
    if (skin->bakeliteKnobs)
    {
        drawKnobCaption (g, input, "GAIN", signedDb (input.getValue()));
        drawKnobCaption (g, treble, "TREBLE", signedDb (treble.getValue()));
        {
            drawKnobCaption (g, presence, "PRES " + presenceLabel ((int) presenceFreq.getValue()), signedDb (presence.getValue()));
        }
        drawKnobCaption (g, bass, "BASS", signedDb (bass.getValue()));
        if (comp.isVisible())
        {
            const auto& st = engine.strip (index);
            const auto gr = st.compMode.load() != 0 && shownGr >= 0.05f ? juce::String (juce::CharPointer_UTF8 ("\xe2\x88\x92")) + juce::String (shownGr, 1)
                                                                       : juce::String (juce::roundToInt (comp.getValue()));
            const float rs = recoverySeconds ((int) recovery.getValue());
            drawKnobCaption (g, comp, "COMP " + (rs < 1.0f ? juce::String (rs, rs < 0.2f ? 1 : 2).trimCharactersAtStart ("0") : juce::String ((int) rs)) + "s", gr);
        }
        drawKnobCaption (g, echo, deskInfo (desk).sendName, sendText (echo.getValue()));
        drawKnobCaption (g, pan, "PAN", panTxt);
    }
    else
    {
        g.setFont (Pequod::heading (10.5f, false));
        g.setColour (skin->engravingDim);
        g.drawText (panTxt, pan.getBounds().translated (0, pan.getHeight() - 4).withHeight (14), juce::Justification::centred);
    }

    if (dimmed)
    {
        g.setColour (juce::Colours::black.withAlpha (0.3f));
        g.fillRoundedRectangle (r, 3.0f);
    }
}

/** Every desk's faders (channels and master) are the same length, set by the window's height. */
static int faderLengthFor (int stripHeight) { return juce::jlimit (150, 280, juce::roundToInt ((float) stripHeight * 0.23f)); }
/** Below the fader: a gap, the dB window, a gap, the tape, the panel's screw. The master lines up with it. */
static int underFader (const DeskSkin& s) { return s.bakeliteKnobs ? 10 + 22 + 16 : 10 + 18 + 6 + 22 + 6; }

void ChannelStrip::resized()
{
    if (skin == nullptr) return;
    // The fader is the same length on every desk, along the bottom. The controls are laid out at
    // whatever scale fills the space above it: knobs grow until they fill the strip's width, and
    // past that only the spacing grows, so a desk with few controls spreads them evenly instead of
    // leaving a hole.
    auto full = getLocalBounds().reduced (6, 0);
    const int faderLen = skin->rotaryFaders ? juce::jmin (full.getWidth() + 8, faderLengthFor (getHeight())) : faderLengthFor (getHeight());
    const int faderBottom = full.getBottom() - underFader (*skin);
    const int faderTop = faderBottom - faderLen;
    const int targetTop = faderTop - 10;
    const int width = full.getWidth();

    auto layoutAt = [&] (float s, int pad) -> int          // returns the y below the mute / solo buttons
    {
        auto r = full;
        auto px = [s] (int v) { return juce::roundToInt ((float) v * s); };
        auto gapPx = [s] (int v) { return juce::roundToInt ((float) v * (1.0f + (s - 1.0f) * 1.6f)); };   // spacing grows faster than the knobs
        r.removeFromTop (28);
        if (chanVu.isVisible())   { chanVu.setBounds (r.removeFromTop (skin->meterBridge ? 60 : 52)); r.removeFromTop (4); }
        else if (meter.isVisible()) { meter.setBounds (r.removeFromTop (72).withSizeKeepingCentre (34, 72)); r.removeFromTop (4); }
        if (skin->meterBridge) { hoodBottom = r.getY() + 6; r.removeFromTop (14); }
        else hoodBottom = 0;
        r.removeFromTop (pad);

        if (skin->bakeliteKnobs)
        {
            const bool many = comp.isVisible();          // the TG has more rows: smaller knobs
            const int k = juce::jmin (width - 30, px (many ? 34 : 40), 56), gap = juce::jmax (16, gapPx (many ? 15 : 17));
            auto knobRow = [&] (DeskKnob& knob)
            {
                if (! knob.isVisible()) return juce::Rectangle<int>();
                r.removeFromTop (gap);
                auto row = r.removeFromTop (k);
                knob.setBounds (row.withSizeKeepingCentre (k, k));
                return row;
            };
            auto withSide = [&] (DeskKnob& knob, juce::Component* button, DeskKnob* small)
            {
                auto row = knobRow (knob);
                if (row.isEmpty()) return;
                // the knob centred in the left two thirds, its switch or small knob in the right third
                auto side = row.removeFromRight (juce::jmax (30, row.getWidth() / 3));
                knob.setBounds (row.withSizeKeepingCentre (k, k));
                const int sk = juce::jmin (side.getWidth() - 2, px (26), 36);
                if (button != nullptr && small != nullptr)
                {
                    auto b = side.withSizeKeepingCentre (side.getWidth(), 16 + 2 + sk);
                    button->setBounds (b.removeFromTop (16).reduced (1, 0));
                    b.removeFromTop (2);
                    small->setBounds (b.withSizeKeepingCentre (sk, sk));
                }
                else if (button != nullptr) button->setBounds (side.withSizeKeepingCentre (side.getWidth() - 2, 18));
                else if (small != nullptr)  small->setBounds (side.withSizeKeepingCentre (sk, sk));
            };
            if (bandPanel != nullptr && bandPanel->isVisible())
            {
                const int kk = juce::jmin (width - 40, px (30), 46), gg = juce::jmax (14, gapPx (14));
                auto smallRow = [&] (DeskKnob& knob)
                {
                    r.removeFromTop (gg);
                    knob.setBounds (r.removeFromTop (kk).withSizeKeepingCentre (kk, kk));
                };
                smallRow (input);
                r.removeFromTop (juce::jmax (6, gapPx (6)));
                bandPanel->setScale (s, width);
                bandPanel->setBounds (r.removeFromTop (bandPanel->preferredHeight()));
                if (dynPanel->isVisible()) { dynPanel->setScale (s, width); dynPanel->setBounds (r.removeFromTop (dynPanel->preferredHeight())); }
                smallRow (echo);
                smallRow (pan);
                r.removeFromTop (juce::jmax (10, gapPx (10)));
            }
            else
            {
                knobRow (input);
                withSide (treble, trebleMode.isVisible() ? &trebleMode : nullptr, nullptr);
                withSide (presence, nullptr, &presenceFreq);
                knobRow (bass);
                withSide (comp, &compMode, &recovery);
                knobRow (echo);
                knobRow (pan);
                r.removeFromTop (juce::jmax (10, gapPx (10)));
            }
        }
        else
        {
            r.removeFromTop (6);
            pan.setBounds (r.removeFromTop (54).withSizeKeepingCentre (54, 54));
            r.removeFromTop (16);
        }

        auto ms = r.removeFromTop (22);
        if (ins.isVisible())
        {
            const int w3 = (ms.getWidth() - 4) / 3;
            mute.setBounds (ms.removeFromLeft (w3));
            ms.removeFromLeft (2);
            solo.setBounds (ms.removeFromLeft (w3));
            ms.removeFromLeft (2);
            ins.setBounds (ms);
        }
        else
        {
            mute.setBounds (ms.removeFromLeft (ms.getWidth() / 2 - 1));
            ms.removeFromLeft (2);
            solo.setBounds (ms);
        }
        return ms.getBottom();
    };

    if (skin->bakeliteKnobs && skin->rotaryFaders)
    {
        // the broadcast and 610 desks have few controls: their own size, gathered just above the attenuator
        const int slack = juce::jmax (0, targetTop - layoutAt (1.15f, 0));
        layoutAt (1.15f, slack);
    }
    else if (skin->bakeliteKnobs)
    {
        // the largest scale that fits
        float lo = 0.6f, hi = 3.0f;
        if (layoutAt (hi, 0) <= targetTop) lo = hi;
        for (int i = 0; i < 24 && hi - lo > 0.002f; ++i)
        {
            const float mid = 0.5f * (lo + hi);
            if (layoutAt (mid, 0) <= targetTop) lo = mid; else hi = mid;
        }
        layoutAt (lo, 0);
    }
    else
    {
        // the plain desk has only a pan pot: keep it, and mute / solo, just above the fader
        const int slack = juce::jmax (0, targetTop - layoutAt (1.0f, 0));
        layoutAt (1.0f, slack);
    }

    auto r = full.withTop (faderTop);
    fader.setBounds (skin->rotaryFaders ? r.withHeight (faderLen).withSizeKeepingCentre (faderLen, faderLen)    // (a rotary attenuator: square)
                                        : r.withHeight (faderLen));
    r = full.withTop (faderBottom);
    r.removeFromTop (10);
    if (dbLabel.isVisible()) { dbLabel.setBounds (r.removeFromTop (18)); r.removeFromTop (6); }
    nameLabel.setBounds (r.removeFromTop (22).reduced (1, 0));
}

//==============================================================================
MasterStrip::MasterStrip (MixEngine& e) : engine (e)
{
    fader.isMain = true;
    fader.setTooltip ("Master level (double-click for 0 dB)");
    fader.onValueChange = [this]
    {
        engine.masterDb = (float) fader.getValue();
        dbLabel.setText (fader.getTextFromValue (fader.getValue()), juce::dontSendNotification);
        if (onChanged) onChanged();
    };
    addAndMakeVisible (fader);
    addAndMakeVisible (meter);
    addChildComponent (vuL);
    addChildComponent (vuR);

    echoReturn.setRange (echoMinDb, 6.0, 0.5);
    echoReturn.setSkewFactorFromMidPoint (-14.0);
    echoReturn.setDoubleClickReturnValue (true, -6.0);
    echoReturn.setTooltip ("ECHO RETURN: how much of the chamber comes back into the mix");
    echoReturn.onValueChange = [this] { engine.echoReturnDb = (float) echoReturn.getValue(); repaint(); if (onChanged) onChanged(); };
    addChildComponent (echoReturn);

    mainPresence.setRange (-10.0, 10.0, 0.5);
    mainPresence.setDoubleClickReturnValue (true, 0.0);
    mainPresence.setTooltip ("PRESENCE on the main outputs: a bell at the frequency on the small switch, or a 10 kHz shelf (double-click for flat)");
    mainPresence.onValueChange = [this] { engine.mainPresenceDb = (float) mainPresence.getValue(); repaint(); if (onChanged) onChanged(); };
    addChildComponent (mainPresence);
    mainPresenceFreq.setRange (0.0, numPresenceFreqs - 1, 1.0);
    mainPresenceFreq.setDoubleClickReturnValue (true, 4.0);
    mainPresenceFreq.setTooltip ("Presence frequency on the mains");
    mainPresenceFreq.onValueChange = [this] { engine.mainPresenceFreq = (int) mainPresenceFreq.getValue(); repaint(); if (onChanged) onChanged(); };
    addChildComponent (mainPresenceFreq);

    spread.setRange (0.0, 2.0, 0.05);
    spread.setDoubleClickReturnValue (true, 1.0);
    spread.setTooltip ("SPREAD: the width of the stereo mix - 0 mono, the middle as panned, right of it wider (double-click for as panned)");
    spread.onValueChange = [this] { engine.spread = (float) spread.getValue(); repaint(); if (onChanged) onChanged(); };
    addChildComponent (spread);

    dbLabel.setJustificationType (juce::Justification::centred);
    dbLabel.setFont (Pequod::heading (13.0f));
    addAndMakeVisible (dbLabel);
    setDesk (Desk::whitman);
    refreshFromEngine();
}

void MasterStrip::setDesk (Desk d)
{
    desk = d;
    skin = &DeskSkin::of (d);
    const auto& info = deskInfo (d);
    meter.setVisible (false);         // every desk reads its mix on VUs: a pair, or one on the mono RCA
    vuL.setVisible (true);
    vuR.setVisible (! info.mono);
    vuL.backlit = vuR.backlit = skin->backlitMeters;
    fader.setPopupDisplayEnabled (skin->bakeliteKnobs, true, this);
    dbLabel.setVisible (! skin->bakeliteKnobs);
    echoReturn.cap = skin->knobSend;
    spread.cap = skin->knobPan;
    mainPresence.cap = mainPresenceFreq.cap = skin->knobEq;
    echoReturn.setVisible (info.hasEcho);
    echoReturn.setSkin (skin);
    spread.setVisible (info.hasSpread);
    spread.setSkin (skin);
    mainPresence.setVisible (info.hasMainPresence);
    mainPresenceFreq.setVisible (info.hasMainPresence);
    mainPresence.setSkin (skin);
    mainPresenceFreq.setSkin (skin);
    spread.setTooltip (desk == Desk::redd51 || desk == Desk::redd17 ? "SPREADER: the width of the stereo mix - 0 mono, the middle as panned, right of it wider (double-click for as panned)"
                                            : "SPREAD: the width of the stereo mix - 0 mono, the middle as panned, right of it wider (double-click for as panned)");
    fader.setSkin (skin);
    dbLabel.setColour (juce::Label::textColourId, skin->accent);
    resized();
    repaint();
}

void MasterStrip::refreshFromEngine()
{
    fader.setValue (engine.masterDb.load(), juce::dontSendNotification);
    echoReturn.setValue (engine.echoReturnDb.load(), juce::dontSendNotification);
    spread.setValue (engine.spread.load(), juce::dontSendNotification);
    mainPresence.setValue (engine.mainPresenceDb.load(), juce::dontSendNotification);
    mainPresenceFreq.setValue (engine.mainPresenceFreq.load(), juce::dontSendNotification);
    dbLabel.setText (fader.getTextFromValue (fader.getValue()), juce::dontSendNotification);
    repaint();
}

std::pair<float, float> MasterStrip::updateMeter()
{
    const float l = MixEngine::takePeak (engine.masterPeakL), r = MixEngine::takePeak (engine.masterPeakR);
    meter.push (l, r);
    vuL.push (l);
    vuR.push (r);
    const bool c = engine.masterClipped.load();
    if (c != clipped) { clipped = c; repaint (lampArea); }
    if (! corrArea.isEmpty())
    {
        const float t = engine.correlation.load();
        const float target = t > 1.5f ? 1.0f : juce::jlimit (-1.0f, 1.0f, t);   // at rest the needle sits at +1
        shownCorr += (target - shownCorr) * 0.2f;
        repaint (corrArea);
    }
    return { l, r };
}

void MasterStrip::mouseDown (const juce::MouseEvent& e)
{
    if (lampArea.contains (e.getPosition())) { engine.masterClipped = false; clipped = false; repaint (lampArea); }
    else if (plateArea.contains (e.getPosition()) && onPickDesk) onPickDesk();
}

void MasterStrip::mouseMove (const juce::MouseEvent& e)
{
    const bool over = plateArea.contains (e.getPosition());
    if (over != plateHover)
    {
        plateHover = over;
        setMouseCursor (over ? juce::MouseCursor::PointingHandCursor : juce::MouseCursor::NormalCursor);
        setTooltip (over ? "Change desk: pick the console the tracks are mixed on" : "");
        repaint (plateArea.expanded (2));
    }
}

void MasterStrip::mouseExit (const juce::MouseEvent&)
{
    if (plateHover) { plateHover = false; setMouseCursor (juce::MouseCursor::NormalCursor); setTooltip (""); repaint (plateArea.expanded (2)); }
}

void MasterStrip::paintPlateCue (juce::Graphics& g, juce::Rectangle<float> plate)
{
    // a small chevron at the right of the plate says it opens a choice; hovering lights the plate's edge
    const float cx = plate.getRight() - 12.0f, cy = plate.getCentreY();
    juce::Path chev;
    chev.startNewSubPath (cx - 4.0f, cy - 2.0f);
    chev.lineTo (cx, cy + 2.5f);
    chev.lineTo (cx + 4.0f, cy - 2.0f);
    g.setColour (plateHover ? skin->accent : skin->accent.withAlpha (0.55f));
    g.strokePath (chev, juce::PathStrokeType (1.5f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    if (plateHover)
    {
        g.setColour (skin->accent.withAlpha (0.8f));
        g.drawRoundedRectangle (plate.expanded (1.0f), 3.0f, 1.2f);
    }
}

void MasterStrip::paintCorrelator (juce::Graphics& g)
{
    if (desk == Desk::ssl4000e)
    {
        // a phase meter as a bar of lamps: -1 to +1, lit from the middle to where the correlation is
        auto r = corrArea.toFloat();
        g.setColour (juce::Colour (0xff070707));
        g.fillRoundedRectangle (r, 2.5f);
        auto bar = r.reduced (6.0f, 0.0f).withTrimmedTop (5.0f).withHeight (8.0f);
        const int segs = 21;
        const float w = bar.getWidth() / (float) segs;
        const int lit = juce::roundToInt ((shownCorr + 1.0f) * 0.5f * (float) (segs - 1));
        for (int i = 0; i < segs; ++i)
        {
            const bool on = (i >= segs / 2 && i <= lit) || (i <= segs / 2 && i >= lit);
            const auto col = i < segs / 2 ? juce::Colour (0xffff4a3a) : juce::Colour (0xff6ad06a);
            g.setColour (on ? col : col.withAlpha (0.12f));
            g.fillRect (juce::Rectangle<float> (bar.getX() + (float) i * w, bar.getY(), w - 1.5f, bar.getHeight()));
        }
        g.setColour (juce::Colour (0xffbfc2c6));
        g.setFont (Pequod::heading (8.0f, false));
        auto lab = r.withTrimmedTop (15.0f).reduced (6.0f, 0.0f);
        g.drawText ("-1", lab, juce::Justification::centredLeft);
        g.drawText ("PHASE", lab, juce::Justification::centred);
        g.drawText ("+1", lab, juce::Justification::centredRight);
        return;
    }
    // a small moving-coil meter: -1 (out of phase) on the left, 0, +1 (mono) on the right
    auto r = corrArea.toFloat();
    g.setColour (juce::Colour (0xff141414));
    g.fillRoundedRectangle (r, 3.0f);
    auto face = r.reduced (4.0f);
    g.setColour (juce::Colour (0xfff1e6c8));
    g.fillRoundedRectangle (face, 2.0f);
    const float arcR = face.getHeight() * 0.95f;
    const auto pivot = juce::Point<float> (face.getCentreX(), face.getBottom() + face.getHeight() * 0.12f);
    const float span = juce::jmin (1.0f, std::asin (juce::jmin (0.95f, face.getWidth() * 0.42f / arcR)));
    const float radius = arcR;
    auto at = [&] (float v, float rad) { const float a = v * span; return pivot + juce::Point<float> (std::sin (a), -std::cos (a)) * rad; };
    juce::Path arc;
    arc.addCentredArc (pivot.x, pivot.y, arcR, arcR, 0.0f, -span, span, true);
    g.setColour (juce::Colour (0xff2a2a2a));
    g.strokePath (arc, juce::PathStrokeType (1.0f));
    juce::Path red;
    red.addCentredArc (pivot.x, pivot.y, arcR, arcR, 0.0f, -span, 0.0f, true);
    g.setColour (juce::Colour (0xffc0392b));
    g.strokePath (red, juce::PathStrokeType (2.5f));
    g.setColour (juce::Colour (0xff2a2a2a));
    g.setFont (Pequod::heading (8.5f, false));
    for (float v : { -1.0f, -0.5f, 0.0f, 0.5f, 1.0f })
    {
        g.drawLine (juce::Line<float> (at (v, arcR * 0.92f), at (v, arcR * 1.06f)), 1.0f);
        if (v == -1.0f || v == 0.0f || v == 1.0f)
        {
            const auto p = at (v, arcR * 0.74f);
            g.drawText (v == 0.0f ? juce::String ("0") : (v < 0 ? juce::String ("-1") : juce::String ("+1")),
                        juce::Rectangle<float> (p.x - 10.0f, p.y - 5.0f, 20.0f, 10.0f), juce::Justification::centred);
        }
    }
    g.setFont (Pequod::heading (7.0f, false));
    g.drawText ("PHASE", face.withTrimmedTop (face.getHeight() * 0.68f), juce::Justification::centred);
    g.saveState();
    g.reduceClipRegion (face.toNearestInt());
    g.setColour (juce::Colour (0xff111111));
    g.drawLine (juce::Line<float> (at (shownCorr, radius * 0.25f), at (shownCorr, radius * 1.08f)), 1.3f);
    g.restoreState();
}

void MasterStrip::paint (juce::Graphics& g)
{
    auto r = getLocalBounds().toFloat().reduced (2.0f, 0.0f);
    drawPanel (g, r, *skin, true);
    const auto& info = deskInfo (desk);

    if (! hoodArea.isEmpty())
    {
        // the meters' housing: on the 1970s desks the bridge carries on over the centre section; on the
        // older desks a raised box, painted like the desk and darker, the meters set into its face
        auto h = hoodArea.toFloat();
        if (skin->meterBridge)
        {
            const auto hoodCol = skin->hood.isTransparent() ? skin->frame.brighter (0.15f) : skin->hood;
            h = h.withX (0.0f).withWidth ((float) getWidth()).withY (0.0f);
            g.setGradientFill (juce::ColourGradient (hoodCol.brighter (0.18f), 0.0f, h.getY(), hoodCol.darker (0.25f), 0.0f, h.getBottom(), false));
            g.fillRect (h);
            g.setColour (juce::Colours::black.withAlpha (0.55f));
            g.fillRect (h.withTop (h.getBottom() - 3.0f));
            g.setColour (juce::Colours::white.withAlpha (0.10f));
            g.drawHorizontalLine ((int) h.getBottom() - 4, h.getX(), h.getRight());
        }
        else if (skin->bakeliteKnobs)
        {
            g.setColour (juce::Colours::black.withAlpha (0.45f));
            g.fillRoundedRectangle (h.translated (0.0f, 3.0f), 4.0f);
            g.setGradientFill (juce::ColourGradient (skin->panelBottom.darker (0.15f), h.getX(), h.getY(), skin->panelBottom.darker (0.45f), h.getX(), h.getBottom(), false));
            g.fillRoundedRectangle (h, 4.0f);
            g.setColour (juce::Colours::white.withAlpha (0.12f));
            g.drawHorizontalLine ((int) h.getY() + 1, h.getX() + 4.0f, h.getRight() - 4.0f);
            g.setColour (juce::Colours::black.withAlpha (0.5f));
            g.drawRoundedRectangle (h, 4.0f, 1.0f);
            for (auto p : { h.getTopLeft().translated (7.0f, 7.0f), h.getTopRight().translated (-7.0f, 7.0f),
                            h.getBottomLeft().translated (7.0f, -7.0f), h.getBottomRight().translated (-7.0f, -7.0f) })
                Pequod::drawScrew (g, p, 2.6f);
        }
    }

    if (skin->bakeliteKnobs)
    {
        // an engraved maker's plate
        auto plate = plateArea.toFloat();
        g.setColour (plateHover ? juce::Colour (0xff252825) : juce::Colour (0xff1b1d1b));
        g.fillRoundedRectangle (plate, 2.0f);
        paintPlateCue (g, plate);
        g.setColour (skin->accent);
        g.setFont (Pequod::heading (17.0f));
        g.drawText (isEmi (desk) ? juce::String ("EMI  ") + info.badge : juce::String (info.name).toUpperCase(), plate.withTrimmedBottom (12.0f), juce::Justification::centred);
        g.setFont (Pequod::heading (8.5f, false));
        g.setColour (skin->engravingDim);
        g.setColour (juce::Colour (0xffcfcab8));
        g.drawText (juce::String (skin->plateLine).replace ("  -  ", juce::String (juce::CharPointer_UTF8 ("  \xc2\xb7  "))), plate.withTrimmedTop (21.0f), juce::Justification::centred);

        g.setFont (Pequod::heading (10.0f));
        g.setColour (skin->engraving);
        auto knobLabel = [&] (const DeskKnob& k, const juce::String& title, const juce::String& value)
        {
            if (! k.isVisible()) return;
            auto b = k.getBounds().toFloat();
            g.setFont (Pequod::heading (10.0f));
            g.setColour (skin->engraving);
            g.drawText (title, juce::Rectangle<float> (b.getX() - 76.0f, b.getY(), 72.0f, b.getHeight()), juce::Justification::centredRight);
            g.setColour (skin->panelTop.getPerceivedBrightness() > 0.6f ? skin->engraving : skin->accent);
            g.setFont (Pequod::heading (10.0f, false));
            g.drawText (value, juce::Rectangle<float> (b.getRight() + 4.0f, b.getY(), 50.0f, b.getHeight()), juce::Justification::centredLeft);
        };
        knobLabel (echoReturn, juce::String (info.sendName) + " RETURN", sendText (echoReturn.getValue()));
        {
            const float sp = (float) spread.getValue();
            knobLabel (spread, desk == Desk::redd51 || desk == Desk::redd17 ? "SPREADER" : "SPREAD", sp < 0.025f ? juce::String ("MONO") : juce::String (juce::roundToInt (sp * 100.0f)) + "%");
        }
        if (mainPresence.isVisible())
        {
            auto b = mainPresence.getBounds().toFloat();
            g.setFont (Pequod::heading (10.0f));
            g.setColour (skin->engraving);
            g.drawText ("PRESENCE", juce::Rectangle<float> (b.getX() - 76.0f, b.getY(), 72.0f, b.getHeight() * 0.5f), juce::Justification::centredRight);
            g.setFont (Pequod::heading (10.0f, false));
            g.drawText (signedDb (mainPresence.getValue()) + "  " + presenceLabel ((int) mainPresenceFreq.getValue()),
                        juce::Rectangle<float> (b.getX() - 76.0f, b.getCentreY(), 72.0f, b.getHeight() * 0.5f), juce::Justification::centredRight);
        }
        g.setFont (Pequod::heading (11.0f));
        g.setColour (skin->engraving);
        g.drawText (juce::String (juce::CharPointer_UTF8 ("MAIN  \xe2\x86\x92  2-TRACK")),
                    juce::Rectangle<float> (r.getX(), (float) fader.getY() - 20.0f, r.getWidth(), 14.0f), juce::Justification::centred);
    }
    else
    {
        auto plate = plateArea.toFloat();
        g.setColour (plateHover ? skin->well.brighter (0.15f) : skin->well);
        g.fillRoundedRectangle (plate, 3.0f);
        paintPlateCue (g, plate);
        g.setFont (Pequod::heading (15.0f));
        g.setColour (skin->accent);
        g.drawText (juce::String (info.badge) + "  MASTER", plate.withHeight (22.0f).translated (0.0f, 2.0f), juce::Justification::centred);
        g.setFont (Pequod::body (10.5f));
        g.setColour (skin->engravingDim);
        g.drawText (juce::CharPointer_UTF8 ("\xe2\x86\x92 HAWTHORNE 2-TRACK"), plate.withTrimmedTop (21.0f), juce::Justification::centred);
    }

    if (! corrArea.isEmpty()) paintCorrelator (g);

    // the mix's tape, like the channels'
    {
        auto t = tapeArea.toFloat();
        g.setColour (juce::Colours::black.withAlpha (0.30f));
        g.fillRect (t.translated (0.0f, 1.5f));
        g.setColour (juce::Colour (0xffe9e5d8));
        g.fillRect (t.expanded (0.0f, 1.0f));
        g.setColour (juce::Colour (0xff1c1c22));
        g.setFont (Pequod::heading (13.0f));
        g.drawText ("MIX", t, juce::Justification::centred);
    }

    // the master fader's reading in a recessed window, like the channels' (WHITMAN's own)
    if (dbLabel.isVisible())
    {
        auto w = dbLabel.getBounds().toFloat().withSizeKeepingCentre (juce::jmin ((float) dbLabel.getWidth(), 150.0f), (float) dbLabel.getHeight());
        g.setColour (skin->well);
        g.fillRoundedRectangle (w, 2.5f);
        g.setColour (juce::Colours::black.withAlpha (0.5f));
        g.drawHorizontalLine ((int) w.getY(), w.getX() + 2.0f, w.getRight() - 2.0f);
        g.setColour (juce::Colours::white.withAlpha (0.10f));
        g.drawHorizontalLine ((int) w.getBottom(), w.getX() + 2.0f, w.getRight() - 2.0f);
    }

    if (! lampArea.isEmpty())
    {
        auto lamp = lampArea.toFloat();
        g.setColour (clipped ? Pequod::Colours::danger : Pequod::Colours::rail);
        g.fillRoundedRectangle (lamp, 3.0f);
        g.setFont (Pequod::heading (11.0f));
        g.setColour (clipped ? Pequod::Colours::text : Pequod::Colours::textDim);
        g.drawText ("CLIP", lamp, juce::Justification::centred);
    }
}

void MasterStrip::resized()
{
    if (skin == nullptr) return;
    const auto& info = deskInfo (desk);
    auto r = getLocalBounds().reduced (10, 0);
    plateArea = skin->bakeliteKnobs ? getLocalBounds().reduced (16, 0).withTop (18).withHeight (34)
                                    : getLocalBounds().reduced (16, 0).withTop (8).withHeight (38);
    r.removeFromTop (skin->bakeliteKnobs ? 62 : 54);

    // the meters: in the bridge, or a box of their own on the older desks
    const bool redd = desk == Desk::redd51 || desk == Desk::redd37;
    const int meterH = juce::jlimit (96, 132, (r.getWidth() - (redd ? 76 : 6)) * 9 / 20);
    hoodArea = {};
    if (skin->meterBridge)
    {
        // the bridge runs over the top: the plate sits in it with the meters
        auto hood = getLocalBounds().withHeight (r.getY() + meterH + 16);
        hoodArea = hood;
    }
    else if (skin->bakeliteKnobs)
        hoodArea = r.withHeight (meterH + 20).expanded (2, 0);
    auto meters = r.removeFromTop (meterH + (hoodArea.isEmpty() ? 0 : 20));
    if (! hoodArea.isEmpty()) meters = meters.reduced (skin->meterBridge ? 0 : 10, 10);
    if (info.mono)
        vuL.setBounds (meters.withSizeKeepingCentre (juce::jmin (meters.getWidth(), meterH * 2), meters.getHeight()));   // the RCA's one large VU
    else if (redd)
    {
        // the REDDs: the stereo correlator between the VUs
        const int vw = (meters.getWidth() - 64 - 8) / 2;
        vuL.setBounds (meters.removeFromLeft (vw));
        vuR.setBounds (meters.removeFromRight (vw));
        corrArea = meters.reduced (4, 0).withSizeKeepingCentre (meters.getWidth() - 8, juce::jmin (meters.getHeight(), 56));
    }
    else
    {
        vuL.setBounds (meters.removeFromLeft (meters.getWidth() / 2 - 3));
        meters.removeFromLeft (6);
        vuR.setBounds (meters);
    }
    if (! redd) corrArea = {};
    r.removeFromTop (10);
    if (! skin->bakeliteKnobs)
    {
        lampArea = r.removeFromTop (20).withSizeKeepingCentre (54, 20);
        r.removeFromTop (8);
    }
    else lampArea = {};      // the modelled desks' main amps round off before they clip: no lamp
    if (desk == Desk::ssl4000e)
    {
        corrArea = r.removeFromTop (32).withSizeKeepingCentre (juce::jmin (r.getWidth(), 190), 32);   // its phase meter
        r.removeFromTop (8);
    }
    if (echoReturn.isVisible())
        echoReturn.setBounds (r.removeFromTop (44).withSizeKeepingCentre (44, 44));
    if (spread.isVisible())
    {
        r.removeFromTop (4);
        spread.setBounds (r.removeFromTop (44).withSizeKeepingCentre (44, 44));
    }
    if (mainPresence.isVisible())
    {
        r.removeFromTop (4);
        auto row = r.removeFromTop (44).withSizeKeepingCentre (44 + 6 + 28, 44);
        mainPresence.setBounds (row.removeFromLeft (44));
        mainPresenceFreq.setBounds (row.removeFromRight (28).withSizeKeepingCentre (28, 28));
    }
    // the same length as the channels' faders, and lined up with them: their tape too
    const int faderBottom = getHeight() - underFader (*skin);
    const int len = faderLengthFor (getHeight());
    if (skin->rotaryFaders)
    {
        const int k = juce::jmin (getWidth() - 40, 150, len);
        fader.setBounds (juce::Rectangle<int> (0, faderBottom - k, getWidth(), k).withSizeKeepingCentre (k, k));
    }
    else
        fader.setBounds (juce::Rectangle<int> (0, faderBottom - len, getWidth(), len).withSizeKeepingCentre (96, len));
    auto u = getLocalBounds().reduced (10, 0).withTop (faderBottom);
    u.removeFromTop (10);
    if (dbLabel.isVisible()) { dbLabel.setBounds (u.removeFromTop (18)); u.removeFromTop (6); }
    tapeArea = u.removeFromTop (22).withSizeKeepingCentre (juce::jmin (u.getWidth(), 150), 22);
}

} // namespace whitman
