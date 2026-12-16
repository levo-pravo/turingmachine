#include "mainwindow.h"
#include "command.h"
#include "state.h"
#include "stringinput.h"
#include <QShortcut>
#include <QKeySequence>
#include <QApplication>
#include <qboxlayout.h>
#include <qlabel.h>
#include <qlogging.h>
#include <qobjectdefs.h>
#include <qpushbutton.h>
#include <QVBoxLayout>
#include <qtimer.h>
#include <qwidget.h>
#include <QTimer>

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
    table->setupRulesGrid({"a", "b", {LAMBDA}});

    QPushButton *addState = new QPushButton("Добавить состояние", this);
    QPushButton *remState = new QPushButton("Удалить состояние", this);
    QPushButton *setState = new QPushButton("Задать начальное состояние", this);
    connect(addState, &QPushButton::clicked, [this]() {
        table->addRow();
    });
    connect(remState, &QPushButton::clicked, [this]() {
        table->remRow();
    });
    connect(setState, &QPushButton::clicked, [this]() {
        state = startState = table->getSelectedState();
    });
    QHBoxLayout *tableButtons = new QHBoxLayout();
    tableButtons->addStretch();
    tableButtons->addWidget(addState);
    tableButtons->addStretch();
    tableButtons->addWidget(remState);
    tableButtons->addStretch();
    tableButtons->addWidget(setState);
    tableButtons->addStretch();

    state = startState = "q0";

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

    tape = new Tape(this);
    QPushButton *goBtn = new QPushButton("Запустить", this);
    QPushButton *pauseBtn = new QPushButton("Приостановить", this);
    QPushButton *stepBtn = new QPushButton("Сделать шаг", this);
    QPushButton *stopBtn = new QPushButton("Сбросить", this);
    QPushButton *fasterBtn = new QPushButton("^ Vшага", this);
    QPushButton *slowerBtn = new QPushButton("v Vшага", this);
    QHBoxLayout *tapeBtns = new QHBoxLayout();
    tapeBtns->addWidget(goBtn);
    tapeBtns->addWidget(pauseBtn);
    tapeBtns->addWidget(stepBtn);
    tapeBtns->addWidget(stopBtn);
    tapeBtns->addWidget(fasterBtn);
    tapeBtns->addWidget(slowerBtn);
    QTimer *timer = new QTimer(this);
    connect(timer, &QTimer::timeout, [this, timer]() {
        if (!step()) timer->stop();
    });
    connect(stepBtn, &QPushButton::clicked, [this]() {
        step();
    });
    connect(goBtn, &QPushButton::clicked, [this, timer, stepBtn]() {
        timer->start(300);
        stepBtn->setEnabled(false);
    });
    connect(pauseBtn, &QPushButton::clicked, timer, &QTimer::stop);
    connect(pauseBtn, &QPushButton::clicked, [this, stepBtn]() {
        stepBtn->setEnabled(true);
    });
    connect(stopBtn, &QPushButton::clicked, [this, timer, stepBtn]() {
        timer->stop();
        state = startState;
        tape->setInitialTape(stringInput->text());
        stepBtn->setEnabled(true);
    });

    ///

    QVBoxLayout* vert = new QVBoxLayout(centralWidget);
    vert->addWidget(setAlphsButton);
    vert->addLayout(inputLayout);
    vert->addLayout(labels);
    vert->addWidget(tape);
    vert->addWidget(table);
    vert->addLayout(tableButtons);
    vert->addLayout(tapeBtns);

    connect(&State::instance(), &State::alphabetsChanged, [this]() {
        baseLabel->setText(State::instance().alphabets().base);
        extraLabel->setText(State::instance().alphabets().extra);
    });
    connect(inputButton, &QPushButton::clicked, [this]() {
        State::instance().setInputString(stringInput->text());
        tape->setInitialTape(stringInput->text());
    });
    connect(&State::instance(), &State::alphabetsChangedAdditively, [this]() {
        table->addSymbols(State::instance().newBase(), State::instance().newExtra());
    });
    connect(&State::instance(), &State::alphabetsChangedSubtractively, [this]() {
        table->erase();
    });
}

bool MainWindow::step() {
    Command cmd(table->getCommand(state, tape->readCurrent()));
    if (!cmd.ok) return false;
    if (!cmd.c.isNull()) tape->writeCurrent(cmd.c);
    if (!cmd.state.isEmpty()) state = cmd.state;
    tape->moveHead(cmd.direction);
    return true;
}