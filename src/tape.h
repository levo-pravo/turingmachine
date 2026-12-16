#pragma once

#include <QWidget>
#include <QMap>
#include <QPropertyAnimation>
#include <QPainter>
#include <QResizeEvent>

class Tape : public QWidget {
    Q_OBJECT
    // Свойство для QPropertyAnimation: координата головки в пикселях от левого края виджета
    Q_PROPERTY(double headX READ headX WRITE setHeadX)

public:
    explicit Tape(QWidget* parent = nullptr);

    // Загрузка начального слова на ленту (с индекса 0) и сброс головки
    void setInitialTape(const QString& word, QChar blankSymbol = '_');

    // Чтение и запись в текущую ячейку под головкой
    QChar readCurrent() const;
    void writeCurrent(QChar symbol);

    // Сдвиг головки: dir = 1 (влево), -1 (вправо), 0 (на месте) — как в твоем Command!
    void moveHead(int dir, int animDurationMs = 200);

    // Геттер и сеттер для Q_PROPERTY
    double headX() const { return m_headX; }
    void setHeadX(double x) {
        m_headX = x;
        update(); // Перерисовываем виджет на каждом кадре анимации
    }

protected:
    void paintEvent(QPaintEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;

private:
    QMap<int, QChar> m_tape;        // Бесконечная лента: индекс -> символ
    QChar m_blank = '_';            // Символ пустой ячейки

    int m_headPos = 0;              // Логический индекс головки на ленте
    int m_leftVisibleIndex = 0;     // Индекс самой левой видимой клетки на экране
    int m_cellWidth = 48;           // Ширина одной квадратной клетки в пикселях

    double m_headX = 0.0;           // Визуальная X-координата головки на экране
    QPropertyAnimation* m_anim = nullptr;

    // Вспомогательный метод: сколько клеток сейчас влезает в ширину виджета
    int visibleCellCount() const;
    // Пересчитать m_headX мгновенно (без анимации) для текущего m_headPos
    void snapHeadToLogicalPos();
};
