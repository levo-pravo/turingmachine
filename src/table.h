#pragma once
#include <QTableWidget>
#include <QStringList>

class Table : public QTableWidget {
    Q_OBJECT

public:
    explicit Table(QWidget *parent = nullptr);

    // Метод для настройки состояний (слева) и алфавита (сверху)
    void setupRulesGrid(const QStringList &states, const QStringList &alphabet);

    // Удобный метод для чтения команды по названию состояния и символу
    QString getCommand(const QString &state, const QString &symbol) const;

    // Подсветка текущей активной ячейки во время работы машины
    void highlightCell(int row, int col);
};