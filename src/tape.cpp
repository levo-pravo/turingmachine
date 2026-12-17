#include "tape.h"
#include "ds.h"
#include "state.h"
#include <qchar.h>
#include <qeasingcurve.h>
#include <qminmax.h>
#include <qpropertyanimation.h>
#include <qwidget.h>

Tape::Tape(QWidget *parent) : QWidget(parent) {
    setMinimumHeight(90);

    anim = new QPropertyAnimation(this, "headX", this);
    anim->setEasingCurve(QEasingCurve::InOutQuad);
}

int Tape::visibleCellCount() const {
    return qMax(1, width() / cellWidth);
}

void Tape::snapHeadToLogicalPos() {
    headX = (headPos - leftVisibleIndex) * cellWidth;
    update();
}

void Tape::setInitialTape(const QString &word) {
    anim->stop();
    tape.clear();
    for (int i = 0; i < word.size(); ++i) {
        if (word[i] != LAMBDA) tape[i] = word[i];
    }
    headPos = 0;
    leftVisibleIndex = - visibleCellCount() / 2;
    snapHeadToLogicalPos();
}

QChar Tape::readCurrent() const {
    return tape.value(headPos, LAMBDA);
}

void Tape::writeCurrent(QChar symbol) {
    if (symbol == LAMBDA || symbol.isNull()) {
        tape.remove(headPos);
    } else {
        tape[headPos] = symbol;
    }
    update();
}

void Tape::moveHead(int dir, int animDurationMs) {
    if (dir == 0) return;
    headPos += dir;

    int visCount = visibleCellCount();
    int rightVisibleIndex = leftVisibleIndex + visCount - 1;

    if (headPos < leftVisibleIndex || headPos > rightVisibleIndex) {
        anim->stop();
        leftVisibleIndex = headPos - (visCount / 2);
        snapHeadToLogicalPos();
    } else {
        anim->stop();
        anim->setDuration(animDurationMs);
        anim->setStartValue(headX);
        anim->setEndValue(double((headPos - leftVisibleIndex) * cellWidth));
        anim->start();
    }
}

void Tape::resizeEvent(QResizeEvent* event) {
    QWidget::resizeEvent(event);
    if (anim->state() != QAbstractAnimation::Running) {
        snapHeadToLogicalPos();
    }
}

void Tape::paintEvent(QPaintEvent* event) {
    Q_UNUSED(event);
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    int visCount = visibleCellCount() + 1;
    int tapeTop = 30;
    int cellHeight = cellWidth;

    QFont font = p.font();
    font.setPointSize(14);
    font.setBold(true);
    p.setFont(font);

    for (int i = 0; i < visCount; ++i) {
        int logicalIdx = leftVisibleIndex + i;
        QRect cellRect(i * cellWidth, tapeTop, cellWidth, cellHeight);

        p.setPen(QPen(Qt::gray, 1));
        p.setBrush(Qt::white);
        p.drawRect(cellRect);

        QChar ch = tape.value(logicalIdx, LAMBDA);
        p.setPen(Qt::black);
        p.drawText(cellRect, Qt::AlignCenter, QString(ch));
    }

    double centerX = headX + cellWidth / 2.0;
    QPolygonF arrow;
    arrow << QPointF(centerX - 8, tapeTop - 16)
          << QPointF(centerX + 8, tapeTop - 16)
          << QPointF(centerX,     tapeTop - 4);

    p.setBrush(QColor(255, 0, 174));
    p.setPen(Qt::NoPen);
    p.drawPolygon(arrow);
}

bool Tape::isFinishedOkay() {
    if (tape.isEmpty()) return true;
    int minKey = tape.firstKey();
    int maxKey = tape.lastKey();
    for (int i = minKey; i <= maxKey; ++i) {
        QChar c = tape.value(i, LAMBDA);
        if (c == LAMBDA || State::instance().alphabets().extra.contains(c)) return false;
    }
    return true;
}