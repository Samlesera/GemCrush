#pragma once

#include "GameType.h"
#include <QRectF>

class QPainter;

// Center the artwork in the largest square inside rect.
void drawGem(QPainter& painter, const QRectF& rect, GemType type);
