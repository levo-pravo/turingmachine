#pragma once
#include <QObject>
#include <QString>
#include <qchar.h>
#include <qcontainerfwd.h>
#include <qlist.h>
#include <qobject.h>
#include <qset.h>
#include <qtmetamacros.h>
#include "ds.h"

class State : public QObject {
    Q_OBJECT

public:
    static State& instance() { //тут static для вызова без создания объекта
        static State instance; //тут, чтобы создалось только раз
        return instance; //instance - ссылка на этот когда-то созданный объект
    }

    //запрет на копирование
    State(const State&) = delete;
    State& operator=(const State&) = delete;

    const alphs& alphabets() const { return A; }
    const QSet<QChar>& newBase() const { return addedBase; }
    const QSet<QChar>& newExtra() const { return addedExtra; }
    const QString& inputSring() const { return str; }
    void setAlphabets(alphs as) {
        if (A.base == as.base && A.extra == as.extra) return;

        QSet<QChar> oldBase(A.base.begin(), A.base.end());
        QSet<QChar> newBase(as.base.begin(), as.base.end());
        QSet<QChar> oldExtra(A.extra.begin(), A.extra.end());
        QSet<QChar> newExtra(as.extra.begin(), as.extra.end());
        
        A.base = as.base;
        A.extra = as.extra;
        addedBase = newBase - oldBase;
        addedExtra = newExtra - oldExtra;
        emit alphabetsChanged();

        bool baseExpanded = newBase.contains(oldBase);
        bool extraExpanded = newExtra.contains(oldExtra);

        if (baseExpanded && extraExpanded) emit alphabetsChangedAdditively();
        else emit alphabetsChangedSubtractively();

        if (!baseExpanded && oldBase != newBase) emit baseChangedSubtractively();
    }
    void setInputString(const QString& nstr) {
        str = nstr;
        emit inputStringChanged();
    }

signals:
    void alphabetsChanged();
    void alphabetsChangedAdditively();
    void alphabetsChangedSubtractively();
    void baseChangedSubtractively();
    void inputStringChanged();

private:
    explicit State(QObject* parent = nullptr) : QObject(parent) {}
    alphs A;
    QString str;
    QSet<QChar> addedBase;
    QSet<QChar> addedExtra;
    QSet<QString> states;
};
