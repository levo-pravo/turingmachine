#pragma once
#include <QTableWidget>
#include <QStringList>
#include <qchar.h>
#include <qlist.h>

class Table : public QTableWidget {
    Q_OBJECT

public:
    explicit Table(QWidget *parent = nullptr);

    void setupRulesGrid(const QStringList &alphabet);

    QString getCommand(const QString &state, const QString &symbol);

    void highlightCell(int row, int col);

    void addRow();
    void remRow();
    void addSymbols(const QSet<QChar> &base, const QSet<QChar> &extra);
    void erase();

    QString getSelectedState();

    int hasStop();

private slots:
    void onCellChanged(int row, int column);
};