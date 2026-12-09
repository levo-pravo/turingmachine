#include "table.h"
#include <QHeaderView>
#include <qcontainerfwd.h>
#include "command.h"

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

    QStringList heads; heads << ":)" << alphabet;

    setHorizontalHeaderLabels(heads);

    if (rowCount() == 0) {
        setRowCount(1);
    }
    setItem(0, 0, new QTableWidgetItem("q0"));
}

QString Table::getCommand(const QString &state, const QString &symbol) const {
    int row = -1;
    int col = -1;

    for (int i = 0; i < rowCount(); ++i) {
        if (verticalHeaderItem(i) && verticalHeaderItem(i)->text() == state) {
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

    if (row != -1 && col != -1 && item(row, col) != nullptr) {
        return item(row, col)->text().trimmed();
    }

    return QString();
}

void Table::highlightCell(int row, int col) {
    clearSelection();
    if (row >= 0 && row < rowCount() && col >= 0 && col < columnCount()) {
        setCurrentCell(row, col);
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
    }
}