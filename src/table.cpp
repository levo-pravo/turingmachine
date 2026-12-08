#include "table.h"
#include <QHeaderView>

Table::Table(QWidget *parent)
    : QTableWidget(parent) {
    
    // Настраиваем ввод с клавиатуры (как в Excel)
    setEditTriggers(QAbstractItemView::DoubleClicked |
                    QAbstractItemView::EditKeyPressed |
                    QAbstractItemView::AnyKeyPressed);

    // Запрещаем перетаскивание заголовков
    horizontalHeader()->setSectionsMovable(false);
    verticalHeader()->setSectionsMovable(false);

    // Настраиваем размеры
    horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    verticalHeader()->setMinimumWidth(80);
}

void Table::setupRulesGrid(const QStringList &states, const QStringList &alphabet) {
    clear(); // Очищаем старые данные
    setRowCount(states.size());
    setColumnCount(alphabet.size());

    // Задаем неизменяемые поля сверху и сбоку
    setVerticalHeaderLabels(states);
    setHorizontalHeaderLabels(alphabet);
}

QString Table::getCommand(const QString &state, const QString &symbol) const {
    int row = -1;
    int col = -1;

    // Ищем индекс строки по названию состояния
    for (int i = 0; i < rowCount(); ++i) {
        if (verticalHeaderItem(i) && verticalHeaderItem(i)->text() == state) {
            row = i;
            break;
        }
    }

    // Ищем индекс столбца по символу алфавита
    for (int j = 0; j < columnCount(); ++j) {
        if (horizontalHeaderItem(j) && horizontalHeaderItem(j)->text() == symbol) {
            col = j;
            break;
        }
    }

    // Если координаты найдены и ячейка не пустая — возвращаем текст
    if (row != -1 && col != -1 && item(row, col) != nullptr) {
        return item(row, col)->text().trimmed();
    }

    return QString(); // Возвращаем пустую строку, если команды нет
}

void Table::highlightCell(int row, int col) {
    clearSelection();
    if (row >= 0 && row < rowCount() && col >= 0 && col < columnCount()) {
        setCurrentCell(row, col);
    }
}