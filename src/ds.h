#pragma once

#include <QString>
#include <QSet>
#include <qchar.h>
#include <qobject.h>

struct alphs {
    QString base, extra;
};

const char LAMBDA = '_';

QString getUnique(const QString& str);