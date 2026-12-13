#ifndef UI_H
#define UI_H
#include <iostream>
#include <iomanip>
#include <string>
#include <ctime>
#include <cctype>
#include <cstdlib>
using namespace std;

inline void garis(char c = '-', int n = 70) { cout << string(n, c) << "\n"; }

inline void judul(const string& t) {
    cout << "\n";
    garis('=');
    cout << "  " << t << "\n";
    garis('=');
}

inline void jeda() {
    cout << "\nTekan Enter untuk lanjut...";
    string s;
    getline(cin, s);
}

inline string besar(string s) {
    for (char& c : s) c = toupper((unsigned char)c);
    return s;
}

inline string trim(const string& s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}

inline bool sama(const string& a, const string& b) { return besar(a) == besar(b); }

inline string bacaTeks(const string& label, bool bolehKosong = false) {
    while (true) {
        cout << label << ": ";
        string s;
        if (!getline(cin, s)) { cout << "\nInput ditutup. Program berhenti.\n"; exit(0); }
        s = trim(s);
        if (!s.empty() || bolehKosong) return s;
        cout << "Input tidak boleh kosong.\n";
    }
}

inline int bacaInt(const string& label, int mn, int mx) {
    while (true) {
        string s = bacaTeks(label);
        try {
            size_t pos;
            int v = stoi(s, &pos);
            if (pos == s.size() && v >= mn && v <= mx) return v;
        } catch (...) {}
        cout << "Input tidak valid, masukkan angka " << mn << " - " << mx << ".\n";
    }
}

inline float bacaFloat(const string& label) {
    while (true) {
        string s = bacaTeks(label);
        try {
            size_t pos;
            float v = stof(s, &pos);
            if (pos == s.size() && v > 0) return v;
        } catch (...) {}
        cout << "Input tidak valid, masukkan angka lebih dari 0.\n";
    }
}

inline bool bacaYN(const string& label) {
    while (true) {
        string s = besar(bacaTeks(label + " [y/n]"));
        if (s == "Y") return true;
        if (s == "N") return false;
        cout << "Ketik y atau n.\n";
    }
}

inline string waktuSekarang() {
    time_t t = time(nullptr);
    char buf[32];
    strftime(buf, sizeof buf, "%d-%m-%Y %H:%M", localtime(&t));
    return buf;
}
#endif
