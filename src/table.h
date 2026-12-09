#pragma once
#include <QTableWidget>
#include <QStringList>

class Table : public QTableWidget {
    Q_OBJECT

public:
    explicit Table(QWidget *parent = nullptr);

    void setupRulesGrid(const QStringList &alphabet);

    QString getCommand(const QString &state, const QString &symbol) const;

    void highlightCell(int row, int col);

    void addRow();
    void remRow();

private slots:
    void onCellChanged(int row, int column);
};