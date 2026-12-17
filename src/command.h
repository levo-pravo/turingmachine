#pragma once
#include "ds.h"
#include "state.h"
#include <qbytearrayview.h>
#include <qchar.h>
#include <qobject.h>

class Command {
public:
    explicit Command(QString att) {
        ok = true;
        if (att.isEmpty()) {ok = false; return;}
        int spaces = 0;
        for (QChar x : att) if (x == ' ') ++spaces;
        if (spaces > 2) {ok = false; return;}
        if (att.back() == ' ') {ok = false; return;}
        c = att[0];
        if (c == ' ') {ok = false; return;}
        if (c == 'L' || c == 'R') {
            direction = (c == 'L' ? -1 : 1);
            c = QChar();
            if (att.size() > 1 && att[1] != ' ') {ok = false; return;}
            state = "";
            for (int i = 2; i < (int)att.size(); ++i) state.append(att[i]);
            if (!state.isEmpty() && state[0] != 'q') {ok = false; return;}
            if (state.contains(' ')) {ok = false; return;}
        } else if (c == 'q') {
            c = QChar();
            direction = 0;
            state = att;
            if (state.contains(' ')) {ok = false; return;}
        } else if (c == '!') {
            if (att.size() > 1) {ok = false; return;}
            stop = true;
            c = QChar();
            return;
        } else {
            if (!State::instance().alphabets().base.contains(c) && !State::instance().alphabets().extra.contains(c) && !(c == LAMBDA)) {ok = false; return;}
            if (att.size() <3) {ok = false; return;}
            if (att[1] != ' ') {ok = false; return;}
            QChar y = att[2];
            if (y != 'q' && y != 'L' && y != 'R' && y != '!') {ok = false; return;}
            if (y == 'q') {
                direction = 0;
                state = "";
                for (int i = 2; i < (int)att.size(); ++i) state.append(att[i]);
                if (!state.isEmpty() && state[0] != 'q') {ok = false; return;}
                if (state.contains(' ')) {ok = false; return;}
                return;
            }
            if (y == '!') {
                if (att.size() > 3) {ok = false; return;}
                stop = true;
                return;
            }
            direction = (y == 'L' ? -1 : 1);
            if (att.size() > 3 && att[3] != ' ') {ok = false; return;}
            state = "";
            for (int i = 4; i < (int)att.size(); ++i) state.append(att[i]);
            if (!state.isEmpty() && state[0] != 'q') {ok = false; return;}
            if (state.contains(' ')) {ok = false; return;}
        }
    }

    bool ok;
    QChar c;
    short direction;
    QString state;
    bool stop = false;
};