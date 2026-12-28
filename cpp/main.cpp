#include "registry.h"
#include "storage.h"
#include <iostream>
#include <cstring>
#include <string>
using namespace std;

// делит строку на слова. Возвращает количество слов.
int splitWords(const char* s, char words[][64], int maxWords) {
    int count = 0;
    int i = 0;
    while (s[i] && count < maxWords) {
        while (s[i] == ' ') i++;
        if (!s[i]) break;

        int k = 0;
        while (s[i] && s[i] != ' ' && k < 63) {
            words[count][k++] = s[i++];
        }
        words[count][k] = 0;
        count++;
    }
    return count;
}

void printHelp() {
    cout << "=== Команды ===\n";
    cout << "Массив   (M): MPUSH <имя> v | MPUSHAT <имя> i v | MDEL <имя> i | MSET <имя> i v\n";
    cout << "              MGET <имя> i | MLEN <имя> | MPRINT <имя>\n";
    cout << "Список   (F): FPUSH <имя> v | FADDH <имя> v | FDEL <имя> v | FDELH <имя> | FDELT <имя>\n";
    cout << "              FGET <имя> v | FLEN <имя> | FPRINT <имя>\n";
    cout << "Список   (L): LPUSH <имя> v | LADDH <имя> v | LDEL <имя> v | LDELH <имя> | LDELT <имя>\n";
    cout << "              LADDAH <имя> v | LADDBF <имя> v | LDELBEFORE <имя> v | LDELAFTER <имя> v\n";
    cout << "              LGET <имя> v | LLEN <имя> | LPRINT <имя> | LPRINTB <имя>\n";
    cout << "Стек     (S): SPUSH <имя> v | SPOP <имя> | SPEEK <имя> | SLEN <имя> | SPRINT <имя>\n";
    cout << "Очередь  (Q): QPUSH <имя> v | QPOP <имя> | QPEEK <имя> | QLEN <имя> | QPRINT <имя>\n";
    cout << "Хеш-таб  (H): HPUT <имя> k v | HGET <имя> k | HDEL <имя> k | HLEN <имя> | HPRINT <имя>\n";
    cout << "Дерево   (T): TINSERT <имя> v | TGET <имя> v | TCHECK <имя>\n";
    cout << "              TPRE <имя> | TIN <имя> | TPOST <имя> | TPRINT <имя>\n";
    cout << "Общие       : PRINT | SAVE | LOAD | HELP | EXIT\n";
}

// обработка одной команды
// возвращение true, если данные изменились (нужно сохранить в файл)
bool processCommand(const char* line, Registry& reg, const char* filename) {
    char w[8][64];
    int n = splitWords(line, w, 8);
    if (n == 0) return false;

    const char* cmd = w[0];
    bool changed = false;

    // M : массив
    if (strcmp(cmd, "MPUSH") == 0 && n >= 3) {
        Entry* e = regGetOrCreate(reg, w[1], 'M');
        if (e) { e->arr.addAtEnd(std::string(w[2])); changed = true; }
    }
    else if (strcmp(cmd, "MPUSHAT") == 0 && n >= 4) {
        Entry* e = regGetOrCreate(reg, w[1], 'M');
        if (e) { e->arr.addAtIndex(stoi(w[2]), std::string(w[3])); changed = true; }
    }
    else if (strcmp(cmd, "MDEL") == 0 && n >= 3) {
        Entry* e = regFind(reg, w[1]);
        if (e && e->type == 'M') { e->arr.removeAt(stoi(w[2])); changed = true; }
        else cout << "ERROR: array '" << w[1] << "' not found\n";
    }
    else if (strcmp(cmd, "MSET") == 0 && n >= 4) {
        Entry* e = regFind(reg, w[1]);
        if (e && e->type == 'M') { e->arr.replace(stoi(w[2]), std::string(w[3])); changed = true; }
        else cout << "ERROR: array '" << w[1] << "' not found\n";
    }
    else if (strcmp(cmd, "MGET") == 0 && n >= 3) {
        Entry* e = regFind(reg, w[1]);
        if (e && e->type == 'M')
            cout << "M[" << w[2] << "] = " << e->arr.get(stoi(w[2])) << "\n";
        else cout << "ERROR: array '" << w[1] << "' not found\n";
    }
    else if (strcmp(cmd, "MLEN") == 0 && n >= 2) {
        Entry* e = regFind(reg, w[1]);
        if (e && e->type == 'M') cout << "len = " << e->arr.getSize() << "\n";
        else cout << "ERROR: array '" << w[1] << "' not found\n";
    }
    else if (strcmp(cmd, "MPRINT") == 0 && n >= 2) {
        Entry* e = regFind(reg, w[1]);
        if (e && e->type == 'M') { cout << "M_" << e->name << " : "; e->arr.print(cout); }
        else cout << "ERROR: array '" << w[1] << "' not found\n";
    }

    // F : односвязный
    else if (strcmp(cmd, "FPUSH") == 0 && n >= 3) {
        Entry* e = regGetOrCreate(reg, w[1], 'F');
        if (e) { e->fl.addTail(std::string(w[2])); changed = true; }
    }
    else if (strcmp(cmd, "FADDH") == 0 && n >= 3) {
        Entry* e = regGetOrCreate(reg, w[1], 'F');
        if (e) { e->fl.addHead(std::string(w[2])); changed = true; }
    }
    else if (strcmp(cmd, "FADDAH") == 0 && n >= 3) {
        Entry* e = regGetOrCreate(reg, w[1], 'F');
        if (e) { e->fl.addAfterHead(std::string(w[2])); changed = true; }
    }
    else if (strcmp(cmd, "FADDBT") == 0 && n >= 3) {
        Entry* e = regGetOrCreate(reg, w[1], 'F');
        if (e) { e->fl.addBeforeTail(std::string(w[2])); changed = true; }
    }
    else if (strcmp(cmd, "FDEL") == 0 && n >= 3) {
        Entry* e = regFind(reg, w[1]);
        if (e && e->type == 'F') { e->fl.removeByValue(std::string(w[2])); changed = true; }
        else cout << "ERROR: forward list '" << w[1] << "' not found\n";
    }
    else if (strcmp(cmd, "FDELH") == 0 && n >= 2) {
        Entry* e = regFind(reg, w[1]);
        if (e && e->type == 'F') { e->fl.removeHead(); changed = true; }
        else cout << "ERROR: forward list '" << w[1] << "' not found\n";
    }
    else if (strcmp(cmd, "FDELT") == 0 && n >= 2) {
        Entry* e = regFind(reg, w[1]);
        if (e && e->type == 'F') { e->fl.removeTail(); changed = true; }
        else cout << "ERROR: forward list '" << w[1] << "' not found\n";
    }
    else if (strcmp(cmd, "FGET") == 0 && n >= 3) {
        Entry* e = regFind(reg, w[1]);
        if (e && e->type == 'F')
            cout << "index = " << e->fl.searchByValue(std::string(w[2])) << "\n";
        else cout << "ERROR: forward list '" << w[1] << "' not found\n";
    }
    else if (strcmp(cmd, "FLEN") == 0 && n >= 2) {
        Entry* e = regFind(reg, w[1]);
        if (e && e->type == 'F') cout << "len = " << e->fl.getSize() << "\n";
        else cout << "ERROR: forward list '" << w[1] << "' not found\n";
    }
    else if (strcmp(cmd, "FPRINT") == 0 && n >= 2) {
        Entry* e = regFind(reg, w[1]);
        if (e && e->type == 'F') { cout << "F_" << e->name << " : "; e->fl.printWithIndices(cout); }
        else cout << "ERROR: forward list '" << w[1] << "' not found\n";
    }

    // L : двусвязный
    else if (strcmp(cmd, "LPUSH") == 0 && n >= 3) {
        Entry* e = regGetOrCreate(reg, w[1], 'L');
        if (e) { e->dl.addTail(std::string(w[2])); changed = true; }
    }
    else if (strcmp(cmd, "LADDH") == 0 && n >= 3) {
        Entry* e = regGetOrCreate(reg, w[1], 'L');
        if (e) { e->dl.addHead(std::string(w[2])); changed = true; }
    }
    else if (strcmp(cmd, "LADDAH") == 0 && n >= 3) {
        Entry* e = regGetOrCreate(reg, w[1], 'L');
        if (e) { e->dl.addAfterHead(std::string(w[2])); changed = true; }
    }
    else if (strcmp(cmd, "LADDBF") == 0 && n >= 3) {
        Entry* e = regGetOrCreate(reg, w[1], 'L');
        if (e) { e->dl.addBeforeTail(std::string(w[2])); changed = true; }
    }
    else if (strcmp(cmd, "LDEL") == 0 && n >= 3) {
        Entry* e = regFind(reg, w[1]);
        if (e && e->type == 'L') { e->dl.removeByValue(std::string(w[2])); changed = true; }
        else cout << "ERROR: doubly list '" << w[1] << "' not found\n";
    }
    else if (strcmp(cmd, "LDELH") == 0 && n >= 2) {
        Entry* e = regFind(reg, w[1]);
        if (e && e->type == 'L') { e->dl.removeHead(); changed = true; }
        else cout << "ERROR: doubly list '" << w[1] << "' not found\n";
    }
    else if (strcmp(cmd, "LDELT") == 0 && n >= 2) {
        Entry* e = regFind(reg, w[1]);
        if (e && e->type == 'L') { e->dl.removeTail(); changed = true; }
        else cout << "ERROR: doubly list '" << w[1] << "' not found\n";
    }
    else if (strcmp(cmd, "LDELBEFORE") == 0 && n >= 3) {
        Entry* e = regFind(reg, w[1]);
        if (e && e->type == 'L') { e->dl.removeBeforeValue(std::string(w[2])); changed = true; }
        else cout << "ERROR: doubly list '" << w[1] << "' not found\n";
    }
    else if (strcmp(cmd, "LDELAFTER") == 0 && n >= 3) {
        Entry* e = regFind(reg, w[1]);
        if (e && e->type == 'L') { e->dl.removeAfterValue(std::string(w[2])); changed = true; }
        else cout << "ERROR: doubly list '" << w[1] << "' not found\n";
    }
    else if (strcmp(cmd, "LGET") == 0 && n >= 3) {
        Entry* e = regFind(reg, w[1]);
        if (e && e->type == 'L')
            cout << "index = " << e->dl.searchByValue(std::string(w[2])) << "\n";
        else cout << "ERROR: doubly list '" << w[1] << "' not found\n";
    }
    else if (strcmp(cmd, "LLEN") == 0 && n >= 2) {
        Entry* e = regFind(reg, w[1]);
        if (e && e->type == 'L') cout << "len = " << e->dl.getSize() << "\n";
        else cout << "ERROR: doubly list '" << w[1] << "' not found\n";
    }
    else if (strcmp(cmd, "LPRINT") == 0 && n >= 2) {
        Entry* e = regFind(reg, w[1]);
        if (e && e->type == 'L') { cout << "L_" << e->name << " : "; e->dl.printForward(cout); }
        else cout << "ERROR: doubly list '" << w[1] << "' not found\n";
    }
    else if (strcmp(cmd, "LPRINTB") == 0 && n >= 2) {
        Entry* e = regFind(reg, w[1]);
        if (e && e->type == 'L') { cout << "L_" << e->name << " : "; e->dl.printBackward(cout); }
        else cout << "ERROR: doubly list '" << w[1] << "' not found\n";
    }

    // S : стек
    else if (strcmp(cmd, "SPUSH") == 0 && n >= 3) {
        Entry* e = regGetOrCreate(reg, w[1], 'S');
        if (e) { e->st.push(std::string(w[2])); changed = true; }
    }
    else if (strcmp(cmd, "SPOP") == 0 && n >= 2) {
        Entry* e = regFind(reg, w[1]);
        if (e && e->type == 'S') { e->st.pop(); changed = true; }
        else cout << "ERROR: stack '" << w[1] << "' not found\n";
    }
    else if (strcmp(cmd, "SPEEK") == 0 && n >= 2) {
        Entry* e = regFind(reg, w[1]);
        if (e && e->type == 'S') cout << "top = " << e->st.peek() << "\n";
        else cout << "ERROR: stack '" << w[1] << "' not found\n";
    }
    else if (strcmp(cmd, "SLEN") == 0 && n >= 2) {
        Entry* e = regFind(reg, w[1]);
        if (e && e->type == 'S') cout << "len = " << e->st.getSize() << "\n";
        else cout << "ERROR: stack '" << w[1] << "' not found\n";
    }
    else if (strcmp(cmd, "SPRINT") == 0 && n >= 2) {
        Entry* e = regFind(reg, w[1]);
        if (e && e->type == 'S') { cout << "S_" << e->name << " : "; e->st.print(cout); }
        else cout << "ERROR: stack '" << w[1] << "' not found\n";
    }

    // Q : очередь
    else if (strcmp(cmd, "QPUSH") == 0 && n >= 3) {
        Entry* e = regGetOrCreate(reg, w[1], 'Q');
        if (e) { e->q.push(std::string(w[2])); changed = true; }
    }
    else if (strcmp(cmd, "QPOP") == 0 && n >= 2) {
        Entry* e = regFind(reg, w[1]);
        if (e && e->type == 'Q') { e->q.pop(); changed = true; }
        else cout << "ERROR: queue '" << w[1] << "' not found\n";
    }
    else if (strcmp(cmd, "QPEEK") == 0 && n >= 2) {
        Entry* e = regFind(reg, w[1]);
        if (e && e->type == 'Q') cout << "front = " << e->q.getFront() << "\n";
        else cout << "ERROR: queue '" << w[1] << "' not found\n";
    }
    else if (strcmp(cmd, "QLEN") == 0 && n >= 2) {
        Entry* e = regFind(reg, w[1]);
        if (e && e->type == 'Q') cout << "len = " << e->q.getSize() << "\n";
        else cout << "ERROR: queue '" << w[1] << "' not found\n";
    }
    else if (strcmp(cmd, "QPRINT") == 0 && n >= 2) {
        Entry* e = regFind(reg, w[1]);
        if (e && e->type == 'Q') { cout << "Q_" << e->name << " : "; e->q.print(cout); }
        else cout << "ERROR: queue '" << w[1] << "' not found\n";
    }

    // H : хеш-таблица
    else if (strcmp(cmd, "HPUT") == 0 && n >= 4) {
        Entry* e = regGetOrCreate(reg, w[1], 'H');
        if (e) { e->ht.insert(std::string(w[2]), std::string(w[3])); changed = true; }
    }
    else if (strcmp(cmd, "HGET") == 0 && n >= 3) {
        Entry* e = regFind(reg, w[1]);
        if (e && e->type == 'H')
            cout << "H[" << w[2] << "] = " << e->ht.get(std::string(w[2])) << "\n";
        else cout << "ERROR: hash table '" << w[1] << "' not found\n";
    }
    else if (strcmp(cmd, "HDEL") == 0 && n >= 3) {
        Entry* e = regFind(reg, w[1]);
        if (e && e->type == 'H') { e->ht.remove(std::string(w[2])); changed = true; }
        else cout << "ERROR: hash table '" << w[1] << "' not found\n";
    }
    else if (strcmp(cmd, "HLEN") == 0 && n >= 2) {
        Entry* e = regFind(reg, w[1]);
        if (e && e->type == 'H') cout << "len = " << e->ht.getSize() << "\n";
        else cout << "ERROR: hash table '" << w[1] << "' not found\n";
    }
    else if (strcmp(cmd, "HPRINT") == 0 && n >= 2) {
        Entry* e = regFind(reg, w[1]);
        if (e && e->type == 'H') {
            cout << "H_" << e->name << " : size=" << e->ht.getSize()
                 << " collisions=" << e->ht.getCollisions() << "\n";
        }
        else cout << "ERROR: hash table '" << w[1] << "' not found\n";
    }

    // T : полное бинарное дерево
    else if (strcmp(cmd, "TINSERT") == 0 && n >= 2) {
        const char* name = (n >= 3) ? w[1] : "mytree";
        const char* val  = (n >= 3) ? w[2] : w[1];
        Entry* e = regGetOrCreate(reg, name, 'T');
        if (e) { e->tr.insert(std::string(val)); changed = true; }
    }
    else if ((strcmp(cmd, "TGET") == 0 || strcmp(cmd, "ISMEMBER") == 0) && n >= 2) {
        const char* name = (n >= 3) ? w[1] : "mytree";
        const char* val  = (n >= 3) ? w[2] : w[1];
        Entry* e = regFind(reg, name);
        if (e && e->type == 'T') {
            bool found = e->tr.search(std::string(val));
            cout << (found ? "TRUE" : "FALSE") << "\n";
        }
        else cout << "ERROR: tree '" << name << "' not found\n";
    }
    else if (strcmp(cmd, "TCHECK") == 0 && n >= 1) {
        const char* name = (n >= 2) ? w[1] : "mytree";
        Entry* e = regFind(reg, name);
        if (e && e->type == 'T')
            cout << (e->tr.isComplete() ? "TRUE" : "FALSE") << "\n";
        else cout << "ERROR: tree '" << name << "' not found\n";
    }
    else if (strcmp(cmd, "TPRE") == 0 && n >= 1) {
        const char* name = (n >= 2) ? w[1] : "mytree";
        Entry* e = regFind(reg, name);
        if (e && e->type == 'T') { e->tr.printPre(); }
        else cout << "ERROR: tree '" << name << "' not found\n";
    }
    else if (strcmp(cmd, "TIN") == 0 && n >= 1) {
        const char* name = (n >= 2) ? w[1] : "mytree";
        Entry* e = regFind(reg, name);
        if (e && e->type == 'T') { e->tr.printIn(); }
        else cout << "ERROR: tree '" << name << "' not found\n";
    }
    else if (strcmp(cmd, "TPOST") == 0 && n >= 1) {
        const char* name = (n >= 2) ? w[1] : "mytree";
        Entry* e = regFind(reg, name);
        if (e && e->type == 'T') { e->tr.printPost(); }
        else cout << "ERROR: tree '" << name << "' not found\n";
    }
    else if (strcmp(cmd, "TPRINT") == 0 && n >= 1) {
        const char* name = (n >= 2) ? w[1] : "mytree";
        Entry* e = regFind(reg, name);
        if (e && e->type == 'T') { e->tr.print(); }
        else cout << "ERROR: tree '" << name << "' not found\n";
    }

    // Общие
    else if (strcmp(cmd, "PRINT") == 0) {
        Entry* e = reg.head;
        while (e) {
            if (e->type == 'M') { cout << "M_" << e->name << " : "; e->arr.print(cout); }
            else if (e->type == 'F') { cout << "F_" << e->name << " : "; e->fl.printWithIndices(cout); }
            else if (e->type == 'L') { cout << "L_" << e->name << " : "; e->dl.printForward(cout); }
            else if (e->type == 'S') { cout << "S_" << e->name << " : "; e->st.print(cout); }
            else if (e->type == 'Q') { cout << "Q_" << e->name << " : "; e->q.print(cout); }
            else if (e->type == 'H') {
                cout << "H_" << e->name << " : size=" << e->ht.getSize()
                     << " collisions=" << e->ht.getCollisions() << "\n";
            }
            else if (e->type == 'T') { cout << "T_" << e->name << " : "; e->tr.print(); }
            e = e->next;
        }
    }
    else if (strcmp(cmd, "SAVE") == 0) {
        saveRegistry(filename, reg);
        cout << "saved\n";
    }
    else if (strcmp(cmd, "LOAD") == 0) {
        regFree(reg);
        regInit(reg);
        loadRegistry(filename, reg);
        cout << "loaded\n";
    }
    else if (strcmp(cmd, "HELP") == 0) {
        printHelp();
    }
    else {
        cout << "ERROR: unknown command '" << cmd << "'\n";
    }

    return changed;
}

int main(int argc, char* argv[]) {
    std::string filename = "data.bin";
    std::string query = "";

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--file") == 0 && i + 1 < argc) {
            filename = argv[++i];
        } else if (strcmp(argv[i], "--query") == 0 && i + 1 < argc) {
            query = argv[++i];
        }
    }

    Registry reg;
    regInit(reg);
    loadRegistry(filename.c_str(), reg);

    if (!query.empty()) {
        processCommand(query.c_str(), reg, filename.c_str());
        saveRegistry(filename.c_str(), reg);
        regFree(reg);
        return 0;
    }

    std::cout << "Введите HELP для списка команд, EXIT для выхода\n";
    char line[512];
    while (true) {
        std::cout << "> ";
        if (!std::cin.getline(line, sizeof(line))) break;
        if (line[0] == 0) continue;

        if (strcmp(line, "EXIT") == 0 || strcmp(line, "exit") == 0) {
            saveRegistry(filename.c_str(), reg);
            break;
        }

        bool changed = processCommand(line, reg, filename.c_str());
        if (changed) saveRegistry(filename.c_str(), reg);
    }

    regFree(reg);
    return 0;
}