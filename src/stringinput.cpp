#include "stringinput.h"
#include "state.h"
#include <QDebug>
#include <QLineEdit>
#include <QRegularExpression>
#include <QRegularExpressionValidator>
#include <QVBoxLayout>

StringInput::StringInput(QWidget *parent) : QWidget(parent) {
    lineEdit = new QLineEdit(this);
    
    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(lineEdit);

    auto *validator = new QRegularExpressionValidator(this);
    lineEdit->setValidator(validator);

    auto updateValidator = [this, validator]() {
        const QString &base = State::instance().alphabets().base;

        if (base.isEmpty()) {
            qDebug() << "hi!";
            validator->setRegularExpression(QRegularExpression("^$"));
            return;
        }

        QString escaped = base;
        escaped.replace("\\", "\\\\")
               .replace("]", "\\]")
               .replace("-", "\\-")
               .replace("^", "\\^");

        validator->setRegularExpression(QRegularExpression(QString("^[%1]*$").arg(escaped)));
    };

    connect(&State::instance(), &State::alphabetsChangedAdditively, this, [updateValidator]() {
        updateValidator();
    });
    connect(&State::instance(), &State::baseChangedSubtractively, this, [this, updateValidator]() {
        lineEdit->setText("");
        updateValidator();
    });

    updateValidator();
}

QString StringInput::text() {
    return lineEdit->text();
}