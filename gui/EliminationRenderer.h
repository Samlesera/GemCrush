#pragma once

#include "GameType.h"
#include <QRectF>

class QPainter;

void drawBlast(QPainter& painter, const QRectF& cell, double ms);
void drawBombCreation(QPainter& painter, const QRectF& cell, GemType original, double ms);

double beamArrival(const MatchLine& line, Position cell);
void drawBeam(QPainter& painter, const QRectF& grid, const MatchLine& line, double ms);
