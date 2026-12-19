#pragma once

#include "GameType.h"
#include <QRectF>

class QPainter;

void drawBombCreation(QPainter& painter, const QRectF& cell, GemType original, double ms);
