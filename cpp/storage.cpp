#include "storage.h"
#include "binary_storage.h"
#include <fstream>
#include <cstring>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

static const char* prefixOf(char t) {
    if (t == 'M') return "M_";
    if (t == 'F') return "F_";
    if (t == 'L') return "L_";
    if (t == 'S') return "S_";
    if (t == 'Q') return "Q_";
    if (t == 'H') return "H_";
    return "T_";
}

static bool isBinary(const char* filename) {
    std::string name(filename);
    return name.size() >= 4 && name.substr(name.size()-4)==".bin";
}
void saveRegistry(const char* filename, Registry& r) {
    if (isBinary(filename)) {
        if (!saveBinary(filename,r)) cout << "ERROR: cannot save binary file\n";
        return;
    }
    ofstream f(filename);
    if (!f) { cout << "ERROR: cannot save\n"; return; }

    Entry* cur = r.head;
    while (cur) {
        f << prefixOf(cur->type) << cur->name << " : ";

        bool first = true;
        if (cur->type == 'M') {
            for (const auto& s : cur->arr.values()) {
                if (!first) f << ",";
                f << s;
                first = false;
            }
        }
        else if (cur->type == 'F') {
            for (const auto& s : cur->fl.values()) {
                if (!first) f << ",";
                f << s;
                first = false;
            }
        }
        else if (cur->type == 'L') {
            for (const auto& s : cur->dl.values()) {
                if (!first) f << ",";
                f << s;
                first = false;
            }
        }
        else if (cur->type == 'S') {
            // Stack::values() возвращает сверху вниз.
            // Сохраняем снизу вверх, чтобы при push восстановился тот же стек.
            auto vals = cur->st.values();
            for (auto it = vals.rbegin(); it != vals.rend(); ++it) {
                if (!first) f << ",";
                f << *it;
                first = false;
            }
        }
        else if (cur->type == 'Q') {
            for (const auto& s : cur->q.values()) {
                if (!first) f << ",";
                f << s;
                first = false;
            }
        }
        else if (cur->type == 'T') {
            for (const auto& s : cur->tr.getElements()) {
                if (!first) f << ",";
                f << s;
                first = false;
            }
        }
        else if (cur->type == 'H') {
            for (const auto& item : cur->ht.items()) {
                if (!first) f << ",";
                f << item.first << "=" << item.second;
                first = false;
            }
        }

        f << "\n";
        cur = cur->next;
    }
    f.close();
}

static int splitByComma(const char* s, char items[][64], int maxItems) {
    int count = 0;
    int pos = 0;
    int len = (int)strlen(s);

    while (pos <= len && count < maxItems) {
        int k = 0;
        while (pos < len && s[pos] != ',' && k < 63) {
            items[count][k++] = s[pos++];
        }
        items[count][k] = 0;
        count++;
        if (pos < len && s[pos] == ',') pos++;
        else break;
    }
    return count;
}

void loadRegistry(const char* filename, Registry& r) {
    if (isBinary(filename)) {
        loadBinary(filename,r);
        return;
    }
    ifstream f(filename);
    if (!f) return;

    char line[4096];
    while (f.getline(line, sizeof(line))) {
        if (strlen(line) == 0) continue;

        int colon = -1;
        for (int i = 0; line[i]; i++) {
            if (line[i] == ':') { colon = i; break; }
        }
        if (colon < 0) continue;

        char left[128];
        int k = 0;
        for (int i = 0; i < colon && line[i] != ' '; i++) {
            if (k < 127) left[k++] = line[i];
        }
        left[k] = 0;
        if (k < 3 || left[1] != '_') continue;

        char type = left[0];
        const char* name = left + 2;

        Entry* e = regCreate(r, name, type);

        char items[1000][64];
        int n = splitByComma(line + colon + 1, items, 1000);

        for (int i = 0; i < n; i++) {
            char* s = items[i];
            while (*s == ' ') s++;
            if (*s == 0) continue;

            std::string v(s);

            if (type == 'M') e->arr.addAtEnd(v);
            else if (type == 'F') e->fl.addTail(v);
            else if (type == 'L') e->dl.addTail(v);
            else if (type == 'S') e->st.push(v);
            else if (type == 'Q') e->q.push(v);
            else if (type == 'T') e->tr.insert(v);
            else if (type == 'H') {
                auto pos = v.find('=');
                if (pos != std::string::npos) e->ht.insert(v.substr(0, pos), v.substr(pos + 1));
            }
        }
    }
    f.close();
}