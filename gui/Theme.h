#pragma once

#include <QColor>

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
}
