#ifndef MLL_H
#define MLL_H
#include "struktur.h"
#include "ui.h"

inline Kurir* cariKurir(const string& id) {
    for (Kurir* k = headKurir; k; k = k->next)
        if (sama(k->id, id)) return k;
    return nullptr;
}

inline void tambahKurir(const string& id, const string& nama,
                        const string& wilayah, const string& status) {
    Kurir* baru = new Kurir{besar(id), nama, wilayah, status, nullptr, nullptr};
    if (!headKurir) { headKurir = baru; return; }
    Kurir* t = headKurir;
    while (t->next) t = t->next;
    t->next = baru;
}

inline void hapusNodeKurir(Kurir* target) {
    if (headKurir == target) headKurir = target->next;
    else {
        Kurir* p = headKurir;
        while (p && p->next != target) p = p->next;
        if (p) p->next = target->next;
    }
    delete target;
}

inline int jumlahKurir() {
    int n = 0;
    for (Kurir* k = headKurir; k; k = k->next) n++;
    return n;
}

inline int jumlahPaket(const Kurir* k) {
    int n = 0;
    for (Paket* p = k->firstChild; p; p = p->next) n++;
    return n;
}

inline float totalBerat(const Kurir* k) {
    float t = 0;
    for (Paket* p = k->firstChild; p; p = p->next) t += p->berat;
    return t;
}

inline Paket* tambahPaket(Kurir* k, const NodeAntrean& d) {
    Paket* baru = new Paket{d.resi, d.penerima, d.alamat, d.wilayah,
                            ST_DIPROSES, d.berat, nullptr};
    if (!k->firstChild) k->firstChild = baru;
    else {
        Paket* t = k->firstChild;
        while (t->next) t = t->next;
        t->next = baru;
    }
    return baru;
}

inline void hapusPaket(Kurir* k, const string& resi) {
    Paket* prev = nullptr;
    for (Paket* p = k->firstChild; p; prev = p, p = p->next) {
        if (p->resi == resi) {
            if (prev) prev->next = p->next;
            else k->firstChild = p->next;
            delete p;
            return;
        }
    }
}

inline void tampilDaftarKurir() {
    if (!headKurir) { cout << "Belum ada data kurir.\n"; return; }
    cout << left << setw(8) << "ID" << setw(16) << "NAMA" << setw(16) << "WILAYAH"
         << setw(11) << "STATUS" << "PAKET\n";
    garis();
    for (Kurir* k = headKurir; k; k = k->next)
        cout << left << setw(8) << k->id << setw(16) << k->nama << setw(16) << k->wilayah
             << setw(11) << k->status << jumlahPaket(k) << "\n";
    garis();
    cout << "TOTAL KURIR: " << jumlahKurir() << "\n";
}

inline void tampilDetailKurir() {
    if (!headKurir) { cout << "Belum ada data kurir.\n"; return; }
    for (Kurir* k = headKurir; k; k = k->next) {
        cout << "[" << k->id << "] " << k->nama << " | " << k->wilayah << " | " << k->status
             << " | " << jumlahPaket(k) << " paket | total " << totalBerat(k) << " kg\n";
        if (!k->firstChild) cout << "      (tidak ada paket)\n";
        for (Paket* p = k->firstChild; p; p = p->next)
            cout << "      - " << p->resi << " | " << p->penerima << " | " << p->alamat
                 << " | " << p->berat << " kg | " << p->status << "\n";
        garis();
    }
}
#endif