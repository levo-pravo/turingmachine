#include "table.h"
#include <QHeaderView>
#include <qcontainerfwd.h>
#include <qdebug.h>
#include "command.h"
#include "ds.h"
#include <QDebug>
#include <qlogging.h>
#include <qtablewidget.h>

Table::Table(QWidget *parent)
    : QTableWidget(parent) {
    
    setEditTriggers(QAbstractItemView::DoubleClicked |
                    QAbstractItemView::EditKeyPressed |
                    QAbstractItemView::AnyKeyPressed);

    horizontalHeader()->setSectionsMovable(false);
    verticalHeader()->hide();

    horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    connect(this, &QTableWidget::cellChanged, this, &Table::onCellChanged);
}

void Table::setupRulesGrid(const QStringList &alphabet) {
    clear();
    setColumnCount(alphabet.size()+1);

    QStringList heads; heads << smile << alphabet;

    setHorizontalHeaderLabels(heads);

    if (rowCount() == 0) {
        setRowCount(1);
    }
    setItem(0, 0, new QTableWidgetItem("q0"));
}

QString Table::getCommand(const QString &state, const QString &symbol) {
    int row = -1;
    int col = -1;

    for (int i = 0; i < rowCount(); ++i) {
        if (item(i, 0) && item(i, 0)->text() == state) {
            row = i;
            break;
        }
    }

    for (int j = 0; j < columnCount(); ++j) {
        if (horizontalHeaderItem(j) && horizontalHeaderItem(j)->text() == symbol) {
            col = j;
            break;
        }
    }

    if (row != -1 && col != -1) {
        if (auto *it = item(row, col); !it) {
            it = new QTableWidgetItem();
            setItem(row, col, it);
        }
        clearSelection();
        setCurrentCell(row, col);
        return item(row, col)->text().trimmed();
    }

    return QString();
}

int Table::hasStop() {
    bool hasIt = 0;
    bool everythingOk = 1;
    for (int i = 0; i < rowCount(); ++i) {
        for (int j = 0; j < columnCount(); ++j) {
            if (!item(i, j)) continue;
            Command cmd(item(i, j)->text());
            onCellChanged(i, j);
            if (cmd.stop) hasIt = 1;
            if (!cmd.ok) everythingOk = 0;
        }
    }
    if (everythingOk && !hasIt) return 1;
    if (!everythingOk && hasIt) return 2;
    if (!everythingOk && !hasIt) return 3;
    return 0;
}

void Table::highlightCell(int row, int col) {
    clearSelection();
    if (row >= 0 && row < rowCount() && col >= 0 && col < columnCount()) {
        setCurrentCell(row, col);
        onCellChanged(row, col);
    }
}

void Table::addRow() {
    int row = currentRow();
    int where = (row >= 0 ? row + 1 : rowCount());
    insertRow(where);
    highlightCell(where, 0);
}
void Table::remRow() {
    int row = currentRow();
    int where = (row >= 0 ? row : rowCount());
    removeRow(where);
    highlightCell(where, 0);
}

void Table::onCellChanged(int row, int column) {
    QTableWidgetItem* it = item(row, column);
    if (!it) return;

    QSignalBlocker blocker(this); // бесконечно зациклится при покраске в противном случае

    QString text = it->text();

    if (column == 0) {
        bool ok = !text.isEmpty() && text[0] == 'q' && !text.contains(' ');
        it->setBackground(ok ? Qt::white : QColor(255, 200, 200));
        return;
    }

    if (text.isEmpty()) {
        it->setBackground(Qt::white);
        return;
    }

    Command cmd(text);
    if (cmd.ok) {
        it->setBackground(Qt::white);
    } else {
        it->setBackground(QColor(255, 200, 200));
        //qDebug() << "fuck yourself";
    }
}

QString Table::getSelectedState() {
    return (item(currentRow(), 0) ? item(currentRow(), 0)->text() : "");
}

void Table::addSymbols(const QSet<QChar> &base, const QSet<QChar> &extra) {
    int column;
    for (int i = 0; i < columnCount(); ++i) {
        if (horizontalHeaderItem(i) && horizontalHeaderItem(i)->text() == LAMBDA) {column = i; break;}
    }

    QList<QChar> sortedBase(base.begin(), base.end());
    std::sort(sortedBase.begin(), sortedBase.end());

    QList<QChar> sortedExtra(extra.begin(), extra.end());
    std::sort(sortedExtra.begin(), sortedExtra.end());

    for (QChar x : sortedBase) {
        insertColumn(column);
        setHorizontalHeaderItem(column++, new QTableWidgetItem(x));
    }
    column++;
    for (QChar x : sortedExtra) {
        insertColumn(column);
        setHorizontalHeaderItem(column++, new QTableWidgetItem(x));
    }
}

void Table::erase() {
    clear();
    setupRulesGrid({{LAMBDA}});
}