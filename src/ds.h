#pragma once

#include <QString>
#include <QSet>
#include <qchar.h>
#include <qobject.h>

struct alphs {
    QString base, extra;
};

const char16_t LAMBDA('_'); // 0x03BB, 0x039B
const QString smile = ":)";

QString getUnique(const QString& str);