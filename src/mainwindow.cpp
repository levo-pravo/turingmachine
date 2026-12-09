#include "mainwindow.h"
#include "state.h"
#include "stringinput.h"
#include <QShortcut>
#include <QKeySequence>
#include <QApplication>
#include <qboxlayout.h>
#include <qlabel.h>
#include <qlogging.h>
#include <qpushbutton.h>
#include <QVBoxLayout>
#include <qwidget.h>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle("Эмулятор машины Тьюринга");
    resize(600, 400);
    
    QShortcut *quitShortcut = new QShortcut(QKeySequence::Quit, this);
    connect(quitShortcut, &QShortcut::activated, qApp, &QApplication::quit);

    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    ///
    
    stringInput = new StringInput(this);
    State::instance().setAlphabets({"ab", ""});
    
    setAlphsButton = new QPushButton("Задать алфавиты", this);
    connect(setAlphsButton, &QPushButton::clicked, [this]() {
        AlphabetD = new AlphabetDialog(this);
        AlphabetD->exec();
    });

    QHBoxLayout* inputLayout = new QHBoxLayout();
    inputLayout->addWidget(stringInput);
    inputButton = new QPushButton("Задать строку", this);
    inputLayout->addWidget(inputButton);
    
    ///

    table = new Table(this);
    table->setupRulesGrid({"0", "1", "_"});

    QPushButton *addState = new QPushButton("Добавить состояние", this);
    QPushButton *remState = new QPushButton("Удалить состояние", this);
    connect(addState, &QPushButton::clicked, [this]() {
        table->addRow();
    });
    connect(remState, &QPushButton::clicked, [this]() {
        table->remRow();
    });
    QHBoxLayout *tableButtons = new QHBoxLayout();
    tableButtons->addStretch();
    tableButtons->addWidget(addState);
    tableButtons->addStretch();
    tableButtons->addWidget(remState);
    tableButtons->addStretch();

    ///
    
    baseLabel = new QLabel(State::instance().alphabets().base, this);
    extraLabel = new QLabel(State::instance().alphabets().extra, this);
    QHBoxLayout *labels = new QHBoxLayout();
    labels->addStretch();
    labels->addWidget(new QLabel("Алфавит строки:", this));
    labels->addWidget(baseLabel);
    labels->addStretch();
    labels->addWidget(new QLabel("Дополнительный алфавит:", this));
    labels->addWidget(extraLabel);
    labels->addStretch();

    ///

    QVBoxLayout* vert = new QVBoxLayout(centralWidget);
    vert->addWidget(setAlphsButton);
    vert->addLayout(inputLayout);
    vert->addLayout(labels);
    vert->addWidget(table);
    vert->addLayout(tableButtons);

    connect(&State::instance(), &State::alphabetsChanged, [this]() {
        baseLabel->setText(State::instance().alphabets().base);
        extraLabel->setText(State::instance().alphabets().extra);
    });
    connect(inputButton, &QPushButton::clicked, [this]() {
        State::instance().setInputString(stringInput->text());
    });
}