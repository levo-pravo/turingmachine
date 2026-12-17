#pragma once

#include <QWidget>
#include <QMap>
#include <QPropertyAnimation>
#include <QPainter>
#include <QResizeEvent>

class Tape : public QWidget {
    Q_OBJECT
    Q_PROPERTY(double headX READ getHeadX WRITE setHeadX)

public:
    explicit Tape(QWidget* parent = nullptr);

    void setInitialTape(const QString& word);

    QChar readCurrent() const;
    void writeCurrent(QChar symbol);

    void moveHead(int dir, int animDurationMs);

    double getHeadX() const { return headX; }
    void setHeadX(double x) {
        headX = x;
        update();
    }

    bool isFinishedOkay();

protected:
    void paintEvent(QPaintEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;

private:
    QMap<int, QChar> tape;

    int headPos = 0;
    int leftVisibleIndex = 0;
    int cellWidth = 48;

    double headX = 0.0;
    QPropertyAnimation* anim = nullptr;

    int visibleCellCount() const;
    void snapHeadToLogicalPos();
};
