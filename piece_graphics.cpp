#include "piece_graphics.h"
#include "chess_logic.h"

#include <QPen>
#include <QPixmap>
#include <QPolygonF>

void drawGeometricPiece(QPainter& painter, char pieceChar, int size) {
  if (pieceChar == '.') return;

  painter.save();
  painter.setRenderHint(QPainter::Antialiasing, true);
  painter.scale(size / 100.0, size / 100.0);

  QColor fill("#1A1E24");
  QColor stroke("#0B0D10");
  QColor accent("#D4AF37");
  QColor plinth("#323A45");

  if (getPieceColor(pieceChar) == WHITE) {
    fill = QColor("#F7F2E7");
    stroke = QColor("#2B2118");
    accent = QColor("#9C6B43");
    plinth = QColor("#D9CEBA");
  }

  char lower = toLowerChar(pieceChar);
  QPen outlinePen(stroke, 3.2, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
  QPen accentPen(accent, 3.0, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);

  painter.setPen(Qt::NoPen);
  painter.setBrush(QColor(0, 0, 0, 55));
  painter.drawEllipse(QPointF(50.0, 88.0), 28.0, 4.5);

  painter.setPen(outlinePen);
  painter.setBrush(fill);

  if (lower == 'p') {
    QPolygonF head;
    head << QPointF(50, 18) << QPointF(62, 31) << QPointF(50, 42) << QPointF(38, 31);
    painter.drawPolygon(head);

    QPolygonF body;
    body << QPointF(41, 44) << QPointF(59, 44) << QPointF(67, 74) << QPointF(33, 74);
    painter.drawPolygon(body);

    painter.setBrush(plinth);
    painter.drawRoundedRect(QRectF(27, 74, 46, 9), 3, 3);

    painter.setPen(accentPen);
    painter.drawLine(QPointF(37, 58), QPointF(63, 58));

    painter.setPen(Qt::NoPen);
    painter.setBrush(accent);
    QPolygonF gem;
    gem << QPointF(50, 23) << QPointF(56, 31) << QPointF(50, 37) << QPointF(44, 31);
    painter.drawPolygon(gem);
  } else if (lower == 'r') {
    QPolygonF tower;
    tower << QPointF(26, 18) << QPointF(36, 18) << QPointF(36, 27)
          << QPointF(45, 27) << QPointF(45, 18) << QPointF(55, 18)
          << QPointF(55, 27) << QPointF(64, 27) << QPointF(64, 18)
          << QPointF(74, 18) << QPointF(74, 36) << QPointF(66, 42)
          << QPointF(66, 73) << QPointF(34, 73) << QPointF(34, 42)
          << QPointF(26, 36);
    painter.drawPolygon(tower);

    painter.setPen(accentPen);
    painter.drawLine(QPointF(44, 45), QPointF(44, 69));
    painter.drawLine(QPointF(56, 45), QPointF(56, 69));

    painter.setPen(outlinePen);
    painter.setBrush(plinth);
    painter.drawRoundedRect(QRectF(24, 73, 52, 10), 3, 3);
  } else if (lower == 'n') {
    QPolygonF horse;
    horse << QPointF(31, 73) << QPointF(37, 51) << QPointF(22, 52)
          << QPointF(19, 41) << QPointF(37, 24) << QPointF(44, 14)
          << QPointF(54, 22) << QPointF(71, 27) << QPointF(77, 49)
          << QPointF(71, 73);
    painter.drawPolygon(horse);

    painter.setPen(accentPen);
    painter.drawLine(QPointF(54, 23), QPointF(64, 34));
    painter.drawLine(QPointF(64, 34), QPointF(66, 54));
    painter.drawLine(QPointF(66, 54), QPointF(62, 67));

    painter.setPen(Qt::NoPen);
    painter.setBrush(accent);
    QPolygonF eye;
    eye << QPointF(39, 31) << QPointF(44, 33) << QPointF(41, 37);
    painter.drawPolygon(eye);

    painter.setPen(outlinePen);
    painter.setBrush(plinth);
    painter.drawRoundedRect(QRectF(24, 73, 52, 10), 3, 3);
  } else if (lower == 'b') {
    painter.setBrush(accent);
    QPolygonF topDiamond;
    topDiamond << QPointF(50, 12) << QPointF(57, 19) << QPointF(50, 26) << QPointF(43, 19);
    painter.drawPolygon(topDiamond);

    painter.setBrush(fill);
    QPolygonF miter;
    miter << QPointF(50, 25) << QPointF(68, 48) << QPointF(61, 73)
          << QPointF(39, 73) << QPointF(32, 48);
    painter.drawPolygon(miter);

    painter.setPen(accentPen);
    painter.drawLine(QPointF(42, 42), QPointF(59, 55));

    painter.setPen(outlinePen);
    painter.setBrush(plinth);
    painter.drawRoundedRect(QRectF(25, 73, 50, 10), 3, 3);
  } else if (lower == 'q') {
    QPolygonF crown;
    crown << QPointF(28, 72) << QPointF(19, 31) << QPointF(35, 47)
          << QPointF(38, 20) << QPointF(48, 44) << QPointF(50, 15)
          << QPointF(52, 44) << QPointF(62, 20) << QPointF(65, 47)
          << QPointF(81, 31) << QPointF(72, 72);
    painter.drawPolygon(crown);

    painter.setBrush(accent);
    painter.drawEllipse(QPointF(19, 28), 3.8, 3.8);
    painter.drawEllipse(QPointF(38, 18), 3.8, 3.8);
    painter.drawEllipse(QPointF(50, 13), 4.4, 4.4);
    painter.drawEllipse(QPointF(62, 18), 3.8, 3.8);
    painter.drawEllipse(QPointF(81, 28), 3.8, 3.8);
    painter.drawRoundedRect(QRectF(27, 64, 46, 8), 2, 2);

    painter.setBrush(plinth);
    painter.drawRoundedRect(QRectF(23, 73, 54, 10), 3, 3);
  } else if (lower == 'k') {
    painter.setBrush(accent);
    painter.drawRoundedRect(QRectF(46.5, 10, 7, 19), 1.5, 1.5);
    painter.drawRoundedRect(QRectF(40, 15.5, 20, 6.5), 1.5, 1.5);

    painter.setBrush(fill);
    QPolygonF body;
    body << QPointF(31, 72) << QPointF(22, 37) << QPointF(38, 29)
         << QPointF(50, 39) << QPointF(62, 29) << QPointF(78, 37)
         << QPointF(69, 72);
    painter.drawPolygon(body);

    painter.setPen(Qt::NoPen);
    painter.setBrush(accent);
    QPolygonF crest;
    crest << QPointF(50, 45) << QPointF(58, 56) << QPointF(50, 65) << QPointF(42, 56);
    painter.drawPolygon(crest);

    painter.setPen(outlinePen);
    painter.setBrush(plinth);
    painter.drawRoundedRect(QRectF(23, 73, 54, 10), 3, 3);
  }

  painter.restore();
}

QIcon createSquareIcon(char pieceChar, bool showLegalDot, bool showCaptureRing, int size) {
  QPixmap pixmap(size, size);
  pixmap.fill(Qt::transparent);

  QPainter painter(&pixmap);
  painter.setRenderHint(QPainter::Antialiasing, true);

  if (pieceChar != '.') {
    drawGeometricPiece(painter, pieceChar, size);
  }

  if (showCaptureRing) {
    painter.setPen(QPen(QColor(15, 23, 42, 130), 4.0));
    painter.setBrush(Qt::NoBrush);
    painter.drawEllipse(QRectF(5, 5, size - 10, size - 10));
  } else if (showLegalDot) {
    painter.setPen(Qt::NoPen);
    painter.setBrush(QColor(15, 23, 42, 110));
    double radius = size * 0.14;
    painter.drawEllipse(QPointF(size / 2.0, size / 2.0), radius, radius);
  }

  painter.end();
  return QIcon(pixmap);
}
