#include <iostream>
#include <fstream>
#include <string>
#include <cctype>
#include <windows.h>
#include <vector>

using namespace std;

void rus() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
}

string vvod() { // чтение кодировки UTF-8
    HANDLE h = GetStdHandle(STD_INPUT_HANDLE);
    wchar_t buf[4096];
    DWORD read = 0;
    ReadConsoleW(h, buf, 4096, &read, nullptr);
    while (read > 0 && (buf[read-1] == L'\n' || buf[read-1] == L'\r')) read--;
    buf[read] = L'\0';
    int len = WideCharToMultiByte(CP_UTF8, 0, buf, read, nullptr, 0, nullptr, nullptr);
    string result(len, 0);
    WideCharToMultiByte(CP_UTF8, 0, buf, read, &result[0], len, nullptr, nullptr);
    return result;
}

string trim(string s) {
    while (s[0] == ' ' || s[0] == '\t' || s[0] == '\n' || s[0] == '\r') {
    s.erase(0, 1);
    }
    while (s[s.length()-1] == ' ' || s[s.length()-1] == '\t' || s[s.length()-1] == '\n' || s[s.length()-1] == '\r') {
        s.pop_back();
    }
    return s;
}

bool raz(char c) {
    return (c == ' ' || c == ',' || c == '.' || c == '!' || c == '?' ||
            c == ';' || c == ':' || c == '\t' || c == '\n' || c == '\r' ||
            c == '(' || c == ')' || c == '"' || c == '-');
}

bool konspredl(char c) {
    return (c == '.' || c == '!' || c == '?');
}

struct dan {
    string text;
    string path;
    int words;
    int sents;
    int paras; //пункты
    int chars; //символы
};

bool zagryzka(dan &d, string p) {
    ifstream f(p);
    if (!f) {
        cout << "Не открывается: " << p << endl;
        return false;
    }
    d.path = p;
    string line;
    d.text.clear();
    while (getline(f, line)) d.text = d.text + line + "\n";
    return true;
}

string lower(string s) {
    for (int i = 0; i < s.length(); i++) {
        if (s[i] >= 'A' && s[i] <= 'Z') s[i] = s[i] + 32;
        if ((unsigned char)s[i] == 0xD0 && i+1 < s.length()) {
            unsigned char c = s[i+1];
            if (c >= 0x90 && c <= 0x9F) s[i+1] = c + 32;
            if (c >= 0xA0 && c <= 0xAF) s[i+1] = c - 32;
            i++;
        }
    }
    return s;
}

bool slovo_v_stroke(string str, string slovo) {
    slovo = lower(slovo);
    string x = "";
    for (char c : str) {
        if (raz(c)) {
            if (x != "" && lower(x) == slovo) return true;
            x.clear();
        } else {
            x = x + c;
        }
    }
    if (x != "" && lower(x) == slovo) return true;
    return false;
}

void anlz(dan &d) {
    d.chars = 0;
    d.paras = 0;
    d.words = 0;
    d.sents = 0;

    bool v_slove = false;
    bool v_predl = false;

    for (char c : d.text) {
        if (c != '\r' && c != '\n') d.chars++;

        if (c == '\n') d.paras++;

        if (raz(c)) {
            if (v_slove) { d.words++; v_slove = false; }
        } else {
            v_slove = true;
        }

        if (c == '.' || c == '!' || c == '?') {
            if (v_predl) { d.sents++; v_predl = false; }
        } else if (c != ' ' && c != '\t' && c != '\n' && c != '\r') {
            v_predl = true;
        }
    }

    if (d.text != "" && d.text[d.text.length()-1] != '\n') d.paras++;
    if (v_slove) {d.words++;}
    if (v_predl) {d.sents++;}
}

void poisk(dan &d, string sl, int maxn, int &cnt, vector<string>& res) {
    cnt = 0;
    res.clear();
    string tek = "";

    for (char c : d.text) {
        tek = tek + c;

        if (c == '.' || c == '!' || c == '?') {
            string chist = trim(tek);
            if (slovo_v_stroke(chist, sl)) {
                res.push_back(chist);
                cnt = cnt + 1;
                if (maxn > 0 && cnt >= maxn) break;
            }
            tek.clear();
        }
    }
}

int kol(dan &d, string s) {
    string slovo = lower(s);
    int a = 0;
    string x = "";

    for (char c : d.text) {
        if (raz(c)) {
            if (x != "" && lower(x) == slovo) a++;
            if (x != "") x.clear();
        } else {
            x = x + c;
        }
    }
    if (x != "" && lower(x) == slovo) a++;
    return a;
}

string stol() {
    return string(getenv("USERPROFILE")) + "\\Desktop\\";
}

int main() {
    rus();

    cout << "\nТекстовый анализатор" << endl;
    cout << "-------------------";

    dan d;
    d.text.clear();
    d.path.clear();
    d.words = d.sents = d.paras = d.chars = 0;

    cout << "\nВведите имя файла (например, text.txt): ";
    string name = vvod();

    string full = stol() + name;
    if (!zagryzka(d, full)) {
        cout << "\nФайл не найден на рабочем столе: " << full << endl;
        cout << "Введите полный путь: ";
        full = vvod();
        if (!zagryzka(d, full)) {
            cout << "Не открыть файл." << endl;
            cout << "Enter...";
            cin.get();
            return 1;
        }
    }

    anlz(d);

    cout << "\n--- Статистика ---" << endl;
    cout << "Файл: " << d.path << endl;
    cout << "Символов: " << d.chars << endl;
    cout << "Слов: " << d.words << endl;
    cout << "Предложений: " << d.sents << endl;
    cout << "Абзацев: " << d.paras << endl;
    cout << "-----------------" << endl;

    while (true) {
        string word, ch;
        int maxn;

        cout << "\n--- Поиск ---" << endl;
        cout << "Введите слово (или 'exit'): ";
        word = vvod();
        word = trim(word);

        if (word == "exit") break;
        if (word.empty()) {
            cout << "Слово не пустое" << endl;
            continue;
        }

        while (true) {
            cout << "\nСколько показать предложений?" << endl;
            cout << " 0  - все" << endl;
            cout << " -1 - только цифры (статистика)" << endl;
            cout << " N  - кол-во предложений" << endl;
            cout << "Выбор: ";
            ch = vvod();

            bool bad = false;
            for (char c : ch) {
                if (!isdigit(c) && c != '-') {
                    bad = true;
                    break;
                }
            }

            if (bad || ch.empty()) {
                cout << "Введите число." << endl;
                continue;
            }

            int val = stoi(ch);
            if (val < 0 && val != -1) {
                cout << "Можно 0, -1 или >0" << endl;
                continue;
            }

            maxn = val;
            break;
        }

        cout << "\nИщем \"" << word << "\"..." << endl;

        int total = kol(d, word);
        int found = 0;
        vector<string> arr;
        poisk(d, word, (maxn == -1) ? 0 : maxn, found, arr);

        cout << "\n--- Результат ---" << endl;
        cout << "Слово: " << word << endl;
        cout << "Всего: " << total << endl;
        cout << "Предложений: " << found << endl;

        if (maxn != -1 && found > 0) {
            cout << "\nПредложения:" << endl;
            for (int i = 0; i < found; i++) {
                cout << i+1 << ") " << arr[i] << endl;
            }
        } else if (found == 0) {
            cout << "\nНе найдено" << endl;
        }

        cout << "\nEnter...";
        cin.get();
        system("cls");

        cout << "\nТекстовый анализатор" << endl;
        cout << "-------------------" << endl;
        cout << "\n--- Статистика ---" << endl;
        cout << "Файл: " << d.path << endl;
        cout << "Символов: " << d.chars << endl;
        cout << "Слов: " << d.words << endl;
        cout << "Предложений: " << d.sents << endl;
        cout << "Абзацев: " << d.paras << endl;
        cout << "-----------------" << endl;
    }

    cout << "\nВыход. Enter..." << endl;
    cin.get();
    return 0;
}