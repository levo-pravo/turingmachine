#include "tape.h"

Tape::Tape(QWidget* parent) : QWidget(parent) {
    // Задаем минимальную высоту, чтобы поместились и клетки, и стрелка головки сверху
    setMinimumHeight(90);

    m_anim = new QPropertyAnimation(this, "headX", this);
    m_anim->setEasingCurve(QEasingCurve::InOutQuad); // Плавный разгон и торможение
}

int Tape::visibleCellCount() const {
    return qMax(1, width() / m_cellWidth);
}

void Tape::snapHeadToLogicalPos() {
    m_headX = (m_headPos - m_leftVisibleIndex) * m_cellWidth;
    update();
}

void Tape::setInitialTape(const QString& word, QChar blankSymbol) {
    m_anim->stop();
    m_tape.clear();
    m_blank = blankSymbol;

    for (int i = 0; i < word.size(); ++i) {
        if (word[i] != m_blank) {
            m_tape[i] = word[i];
        }
    }

    m_headPos = 0;
    // Ставим левую границу так, чтобы 0-я клетка оказалась примерно по центру экрана
    m_leftVisibleIndex = -(visibleCellCount() / 2);
    snapHeadToLogicalPos();
}

QChar Tape::readCurrent() const {
    return m_tape.value(m_headPos, m_blank);
}

void Tape::writeCurrent(QChar symbol) {
    if (symbol == m_blank || symbol.isNull()) {
        m_tape.remove(m_headPos); // Не засоряем память пустыми символами
    } else {
        m_tape[m_headPos] = symbol;
    }
    update();
}

void Tape::moveHead(int dir, int animDurationMs) {
    if (dir == 0) return;

    // В твоем Command: L -> 1 (влево, индекс уменьшается), R -> -1 (вправо, индекс увеличивается)
    int step = (dir == 1) ? -1 : 1;
    m_headPos += step;

    int visCount = visibleCellCount();
    int rightVisibleIndex = m_leftVisibleIndex + visCount - 1;

    // Проверяем: вышла ли головка за пределы экрана?
    if (m_headPos < m_leftVisibleIndex || m_headPos > rightVisibleIndex) {
        m_anim->stop();
        // Телепортируем камеру без анимации так, чтобы головка снова была по центру экрана
        m_leftVisibleIndex = m_headPos - (visCount / 2);
        snapHeadToLogicalPos();
    } else {
        // Головка внутри экрана -> плавно анимируем её скольжение!
        m_anim->stop();
        m_anim->setDuration(animDurationMs);
        m_anim->setStartValue(m_headX);
        m_anim->setEndValue(double((m_headPos - m_leftVisibleIndex) * m_cellWidth));
        m_anim->start();
    }
}

void Tape::resizeEvent(QResizeEvent* event) {
    QWidget::resizeEvent(event);
    // Если окно растянули/сжали, поправляем визуальную позицию головки
    if (m_anim->state() != QAbstractAnimation::Running) {
        snapHeadToLogicalPos();
    }
}

void Tape::paintEvent(QPaintEvent* event) {
    Q_UNUSED(event);
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    int visCount = visibleCellCount() + 1; // +1 чтобы не было пустой дырки у правого края
    int tapeTop = 30;                      // Отступ сверху под треугольник головки
    int cellHeight = m_cellWidth;

    QFont font = p.font();
    font.setPointSize(14);
    font.setBold(true);
    p.setFont(font);

    // 1. Рисуем неподвижную ленту и символы
    for (int i = 0; i < visCount; ++i) {
        int logicalIdx = m_leftVisibleIndex + i;
        QRect cellRect(i * m_cellWidth, tapeTop, m_cellWidth, cellHeight);

        p.setPen(QPen(Qt::gray, 1));
        p.setBrush(Qt::white);
        p.drawRect(cellRect);

        QChar ch = m_tape.value(logicalIdx, m_blank);
        p.setPen(Qt::black);
        p.drawText(cellRect, Qt::AlignCenter, QString(ch));
    }

    // 2. Рисуем анимированную головку поверх ленты по координате m_headX
    QRectF headRect(m_headX, tapeTop, m_cellWidth, cellHeight);
    p.setPen(QPen(QColor(220, 50, 50), 3)); // Яркая красная рамка
    p.setBrush(Qt::NoBrush);
    p.drawRect(headRect);

    // Треугольный указатель сверху над рамкой
    double centerX = m_headX + m_cellWidth / 2.0;
    QPolygonF arrow;
    arrow << QPointF(centerX - 8, tapeTop - 16)
          << QPointF(centerX + 8, tapeTop - 16)
          << QPointF(centerX,     tapeTop - 4);

    p.setBrush(QColor(220, 50, 50));
    p.setPen(Qt::NoPen);
    p.drawPolygon(arrow);
}
