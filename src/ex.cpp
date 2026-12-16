#include <QApplication>
#include <QTableWidget>
#include <QHeaderView>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    QStringList states = {"q1", "q2", "q3", "q0 (Стоп)"}; // Боковые поля (строки)
    QStringList alphabet = {"0", "1", "_ (Пусто)"};        // Верхние поля (столбцы)

    QTableWidget *table = new QTableWidget(states.size(), alphabet.size());
    table->setWindowTitle("Таблица переходов Машины Тьюринга");

    // 1. Устанавливаем неизменяемые заголовки сверху и сбоку
    table->setHorizontalHeaderLabels(alphabet);
    table->setVerticalHeaderLabels(states);

    // 2. Включаем удобный ввод с клавиатуры (как в Excel)
    table->setEditTriggers(QAbstractItemView::DoubleClicked |
                           QAbstractItemView::EditKeyPressed |
                           QAbstractItemView::AnyKeyPressed);

    // 3. Запрещаем пользователю перетаскивать строки и столбцы местами
    table->horizontalHeader()->setSectionsMovable(false);
    table->verticalHeader()->setSectionsMovable(false);

    // 4. Растягиваем столбцы и задаем ширину боковой колонки
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->verticalHeader()->setMinimumWidth(80);

    // Пример заполнения одной ячейки (состояние q1, символ '0')
    table->setItem(0, 0, new QTableWidgetItem("1 R q2"));

    table->resize(500, 250);
    table->show();

    return app.exec();
}
