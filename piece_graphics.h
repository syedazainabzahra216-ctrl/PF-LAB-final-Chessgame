#pragma once

#include <QIcon>
#include <QPainter>

void drawGeometricPiece(QPainter& painter, char pieceChar, int size);
QIcon createSquareIcon(char pieceChar, bool showLegalDot, bool showCaptureRing, int size);
