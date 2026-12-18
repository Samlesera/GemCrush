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
inline constexpr auto hoverEasing = QEasingCurve::OutCubic;
inline constexpr int swapForwardMs = 250, swapPauseMs = 100, swapReturnMs = 220;
inline constexpr double swapArc = 0.06;
inline constexpr auto swapEasing = QEasingCurve::InOutCubic;
inline const QColor selectionBorder{"#FFE29A"};
inline constexpr double selectionWidth = 3.0, selectionInset = 0.045;
inline constexpr double selectionRadius = 0.15;

// Layout dimensions in cell units.
inline constexpr double margin = 0.48, frame = 0.16, lip = 0.045;
inline constexpr double corner = 0.19, shadowDepth = 0.10;
inline constexpr int shadowLayers = 5;
}
