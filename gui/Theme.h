#pragma once

#include <QColor>
#include <QEasingCurve>
#include <QSize>

namespace Theme {
inline constexpr double bombPadding = 0.025;
inline constexpr double gemSize = 0.90;

struct Palette {
    QColor light, primary, shade, deep;
};

inline const Palette ruby{"#ffb2ac","#ff294a","#db003e","#8e0039"};
inline const Palette amber{"#fffdbb","#ffdf19","#ff9a00","#d96100"};
inline const Palette sapphire{"#b5faff","#18bcff","#1261f5","#1629a5"};
inline const Palette emerald{"#bbffdb","#16ee99","#00ab78","#00645e"};

inline const QColor shine{255,255,255,210}, sheen{255,255,255,85}, shadow{24,9,49,65};
inline const QColor steel{"#a1b1cc"}, graphite{"#374156"}, black{"#0b0c1c"};
inline const QColor rope{"#714029"}, cord{"#ffca78"}, fire{"#ff7914"}, spark{"#fff47c"};

inline constexpr QSize initialWindow{1000, 800}, minimumWindow{360, 360};
namespace Window {
inline constexpr QSize design{1080, 760}, minimum{720, 510};
inline constexpr int rail = 320, panelWidth = 272, panelLeft = 36;
inline constexpr int buttonTop = 652, buttonHeight = 68;
inline constexpr int titleSize = 56, labelSize = 21, movesSize = 88, scoreSize = 42;
inline const QColor sky{"#071934"}, middle{"#122553"}, violet{"#30215e"};
inline const QColor ice{"#a2eaff"}, frost{"#e8faff"}, blue{"#529fea"}, rim{"#4975af"};
inline const QColor gold{"#ffdc8b"}, honey{"#e99543"}, done{"#62f8b1"};
inline const QColor panelTop{24,53,101,232}, panelBottom{10,19,53,240}, shade{2,7,34,120};
inline const QColor button{"#316bd0"}, hover{"#4198ee"}, pressed{"#224a99"};
inline const QColor metal{"#182c56"}, steel{"#477abc"}, bevel{"#83c8ef"};
inline const QColor aurora{39,157,255,83}, nebula{153,87,255,69};
inline constexpr int stars = 128;
}
inline const QColor background{"#EAF2FC"}, boardBase{"#1B2942"};
inline const QColor frameTop{"#435E85"}, frameBottom{"#304465"};
inline const QColor squares[]{"#202F49", "#253650"};
inline const QColor frameShadow{30, 54, 90, 14};
inline const QColor gridLine{"#526887"};
inline constexpr double gridOpacity = 0.72;
inline constexpr double gridWidthRatio = 0.019;
inline constexpr double minGridWidth = 1.0, maxGridWidth = 2.0;
inline constexpr double gemInset = 0.03;
inline constexpr double dragThreshold = 0.20;
inline const QColor hoverFill{255, 255, 255, 46};
inline const QColor selectedFill{255, 226, 154, 56};
inline constexpr int hoverInMs = 120, hoverOutMs = 100;
inline constexpr double hoverScale = 1.06, liftRatio = 0.025, maxLift = 2.0;
// Leave room for the spark under the rounded top-right board clip.
inline constexpr double bombHoverScale = 1.03, bombLiftRatio = 0.012;
inline constexpr auto hoverEasing = QEasingCurve::OutCubic;
inline constexpr int swapForwardMs = 250, swapPauseMs = 100, swapReturnMs = 220;
inline constexpr double swapArc = 0.06;
inline constexpr auto swapEasing = QEasingCurve::InOutCubic;
inline constexpr int fallUnitMs = 150, landingMs = 70;
inline constexpr double landingSquash = 0.05, landingStretch = 0.03;

inline constexpr int chargeMs = 45, fractureMs = 80, fadeMs = 210, eliminationMs = 340;
inline constexpr int beamTravelMs = 145, beamFadeMs = 85;
inline constexpr double beamHalo = .19, beamCore = .044;
inline const QColor beamGold{255, 216, 119, 195};
inline constexpr int activateMs = 80, coreStartMs = 200, gatherMs = 260, revealMs = 280;
inline constexpr int blastChargeMs = 70, blastMs = 480;
inline constexpr int corePeakMs = 320, overshootMs = 420, recoilMs = 465, creationMs = 500;
inline constexpr double tightenScale = .92, seedScale = .42, bombPeak = 1.08, recoilScale = .97;
inline constexpr double haloRadius = .46, arcRadius = .41, trailLength = .17;
inline const QColor warmWhite{"#fffbea"}, paleGold{"#ffdc84"};
// Fixed local trajectories. Distances and half lengths are in cell units.
struct Shard { double angle, distance, size, spin; };
inline constexpr Shard inward[] = {
    {  7, .89, .076,  93}, { 38, 1.08, .054, -72}, { 69, .74, .064, 124},
    { 98, 1.16, .048, -97}, {124, .95, .082,  80}, {159, .72, .054, -63},
    {185, 1.12, .065, 109}, {211, .86, .048, -88}, {245, .98, .079,  69},
    {278, .78, .056,-113}, {309, 1.18, .067,  98}, {335, .81, .047, -83}
};
inline constexpr double peakScale = 1.10, glintRadius = 0.31, glintOpacity = 0.60;
inline constexpr auto chargeCurve = QEasingCurve::OutCubic;
inline constexpr auto scatterCurve = QEasingCurve::OutQuad;
inline constexpr int crystalPixels = 192;
inline constexpr double gravity = 0.19, crackGap = 0.035, spinVariation = 11;
inline constexpr double edgeLight = 0.65, edgeShade = 0.55;
inline constexpr int sparks = 5;
inline constexpr double sparkSize = 0.038, sparkReach = 0.87;
inline constexpr int sparkEndMs = 185;
// Voronoi seeds relative to gem center, travel in cell units, spin in degrees.
struct Cut { double x, y, travel, spin; };
inline constexpr Cut cuts[] = {
    {-0.12,-0.14,0.61,-112}, {0.11,-0.12,0.72,153}, {0.17,0.07,0.63,-139},
    {-0.03,0.16,0.68,106}, {-0.17,0.04,0.65,178},
    {-0.04,-0.34,0.88,244}, {0.23,-0.22,0.78,-207}, {0.36,0.01,0.86,285},
    {0.20,0.25,0.83,-235}, {-0.04,0.36,0.81,198}, {-0.24,0.20,0.91,-284},
    {-0.35,-0.06,0.79,226}, {-0.22,-0.23,0.89,-192}
};
inline const QColor selectionBorder{"#FFE29A"};
inline constexpr double selectionWidth = 3.0, selectionInset = 0.045;
inline constexpr double selectionRadius = 0.15;

// Layout dimensions in cell units.
inline constexpr double margin = 0.48, frame = 0.16, lip = 0.045;
inline constexpr double corner = 0.19, shadowDepth = 0.10;
inline constexpr int shadowLayers = 5;
}
