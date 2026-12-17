#include "mainwindow.h"
#include "command.h"
#include "ds.h"
#include "state.h"
#include "stringinput.h"
#include <QShortcut>
#include <QKeySequence>
#include <QApplication>
#include <qboxlayout.h>
#include <qlabel.h>
#include <qlogging.h>
#include <qobject.h>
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

    errorLabel = new QLabel(this);

    ///

    table = new Table(this);
    table->setupRulesGrid({{LAMBDA}});
    table->setEnabled(false);

    QPushButton *addState = new QPushButton("Добавить состояние", this);
    QPushButton *remState = new QPushButton("Удалить состояние", this);
    QPushButton *setState = new QPushButton("Задать начальное состояние", this);
    addState->setEnabled(false);
    remState->setEnabled(false);
    setState->setEnabled(false);
    connect(addState, &QPushButton::clicked, [this]() {
        table->addRow();
    });
    connect(remState, &QPushButton::clicked, [this]() {
        table->remRow();
    });
    connect(setState, &QPushButton::clicked, [this]() {
        QString huh = table->getSelectedState();
        if (huh.isEmpty()) return;
        state = startState = huh;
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
    
    stringInput = new StringInput(this);
    State::instance().setAlphabets({"", ""});
    
    setAlphsButton = new QPushButton("Задать алфавиты", this);
    connect(setAlphsButton, &QPushButton::clicked, [this, addState, remState, setState]() {
        AlphabetD = new AlphabetDialog(this);
        AlphabetD->exec();
    });

    QHBoxLayout* inputLayout = new QHBoxLayout();
    inputLayout->addWidget(stringInput);
    inputButton = new QPushButton("Задать строку", this);
    inputLayout->addWidget(inputButton);
    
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
    pauseBtn->setEnabled(false);
    stepBtn->setEnabled(false);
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
    connect(goBtn, &QPushButton::clicked, [this, timer, stepBtn, pauseBtn, goBtn, addState, remState, setState]() {
        int v = table->hasStop();
        if (v == 0) {
            timer->start(time);
            stepBtn->setEnabled(false);
            inputButton->setEnabled(false);
            setAlphsButton->setEnabled(false);
            pauseBtn->setEnabled(true);
            goBtn->setEnabled(false);
            table->setEnabled(false);
            addState->setEnabled(false);
            remState->setEnabled(false);
            setState->setEnabled(false);
            stringInput->setEnabled(false);
            errorLabel->setText("");
        }
        else if (v == 1) errorLabel->setText("Ой! Тут нет остановки...");
        else if (v == 2) errorLabel->setText("В таблице есть несколько ошибок...");
        else errorLabel->setText("Ой! Тут нет остановки и в таблице есть несколько ошибок...");
    });
    connect(pauseBtn, &QPushButton::clicked, timer, &QTimer::stop);
    connect(pauseBtn, &QPushButton::clicked, [this, stepBtn, goBtn, pauseBtn]() {
        stepBtn->setEnabled(true);
        goBtn->setEnabled(true);
        pauseBtn->setEnabled(false);
    });
    connect(stopBtn, &QPushButton::clicked, [this, timer, stepBtn, goBtn, pauseBtn, addState, remState, setState]() {
        timer->stop();
        state = startState;
        tape->setInitialTape(str);
        stepBtn->setEnabled(false);
        inputButton->setEnabled(true);
        setAlphsButton->setEnabled(true);
        goBtn->setEnabled(true);
        pauseBtn->setEnabled(false);
        table->setEnabled(true);
        addState->setEnabled(true);
        remState->setEnabled(true);
        setState->setEnabled(true);
        stringInput->setEnabled(true);
        errorLabel->setText("");
    });
    connect(fasterBtn, &QPushButton::clicked, [this, fasterBtn, timer]() {
        time -= 50;
        if (time == 50) fasterBtn->setEnabled(false);
        if (timer->isActive()) timer->setInterval(time);
    });
    connect(slowerBtn, &QPushButton::clicked, [this, fasterBtn, timer]() {
        time += 50;
        if (time >= 100) fasterBtn->setEnabled(true);
        if (timer->isActive()) timer->setInterval(time);
    });

    ///

    QVBoxLayout* vert = new QVBoxLayout(centralWidget);
    vert->addWidget(setAlphsButton);
    vert->addLayout(inputLayout);
    vert->addLayout(labels);
    vert->addWidget(errorLabel);
    vert->addWidget(tape);
    vert->addWidget(table);
    vert->addLayout(tableButtons);
    vert->addLayout(tapeBtns);

    connect(&State::instance(), &State::alphabetsChanged, [this, addState, remState, setState]() {
        baseLabel->setText(State::instance().alphabets().base);
        extraLabel->setText(State::instance().alphabets().extra);
        table->setEnabled(true);
        addState->setEnabled(true);
        remState->setEnabled(true);
        setState->setEnabled(true);
        int v = table->hasStop();
        if (v == 0) errorLabel->setText("");
        else if (v == 1) errorLabel->setText("Ой! Тут нет остановки...");
        else if (v == 2) errorLabel->setText("В таблице есть несколько ошибок...");
        else errorLabel->setText("Ой! Тут нет остановки и в таблице есть несколько ошибок...");
    });
    connect(inputButton, &QPushButton::clicked, [this]() {
        State::instance().setInputString(stringInput->text());
        str = stringInput->text();
        tape->setInitialTape(str);
    });
    connect(&State::instance(), &State::alphabetsChangedAdditively, [this]() {
        table->addSymbols(State::instance().newBase(), State::instance().newExtra());
    });
    connect(&State::instance(), &State::alphabetsChangedSubtractively, [this]() {
        alphs so = State::instance().alphabets();
        State::instance().setAlphabets({{}, {}});
        State::instance().setAlphabets(so);
        table->erase();
        table->addSymbols(State::instance().newBase(), State::instance().newExtra());
    });
}

bool MainWindow::step() {
    Command cmd(table->getCommand(state, tape->readCurrent()));
    if (!cmd.ok) return false;
    if (!cmd.c.isNull()) tape->writeCurrent(cmd.c);
    if (!cmd.state.isEmpty()) state = cmd.state;
    if (cmd.stop) {
        if (!tape->isFinishedOkay()) {
            errorLabel->setText("Ой! Программа завершилась, но на ленте остались разрывы/дополнительные символы...");
        }
        return false;
    }
    tape->moveHead(cmd.direction, time);
    Command temp(table->getCommand(state, tape->readCurrent()));
    if (!temp.ok) {
        errorLabel->setText("Упс! Я не могу выполнить эту команду...");
        return false;
    }
    return true;
}