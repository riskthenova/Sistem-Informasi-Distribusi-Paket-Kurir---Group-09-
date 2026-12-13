#ifndef QUEUE_H
#define QUEUE_H
#include "struktur.h"
#include "ui.h"

inline void enqueue(const string& resi, const string& penerima, const string& alamat,
                    const string& wilayah, float berat) {
    NodeAntrean* baru = new NodeAntrean{resi, penerima, alamat, wilayah, berat, nullptr};
    if (!antrean.tail) antrean.head = antrean.tail = baru;
    else { antrean.tail->next = baru; antrean.tail = baru; }
    antrean.jumlah++;
}

inline bool dequeue(NodeAntrean& tempData) {
    if (!antrean.head) return false;
    NodeAntrean* h = antrean.head;
    tempData = *h;
    tempData.next = nullptr;
    antrean.head = h->next;
    if (!antrean.head) antrean.tail = nullptr;
    delete h;
    antrean.jumlah--;
    return true;
}

inline NodeAntrean* peek() { return antrean.head; }

inline int posisiAntrean(const string& resi) {
    int i = 1;
    for (NodeAntrean* n = antrean.head; n; n = n->next, i++)
        if (n->resi == resi) return i;
    return 0;
}

inline void pindahKeBelakang() {
    NodeAntrean t{};
    if (dequeue(t)) enqueue(t.resi, t.penerima, t.alamat, t.wilayah, t.berat);
}

inline void tampilAntrean() {
    if (!antrean.head) { cout << "Antrean kosong.\n"; return; }
    cout << left << setw(5) << "NO" << setw(10) << "RESI" << setw(14) << "PENERIMA"
         << setw(14) << "WILAYAH" << "BERAT\n";
    garis();
    int no = 1;
    for (NodeAntrean* n = antrean.head; n; n = n->next, no++) {
        cout << left << setw(5) << no << setw(10) << n->resi << setw(14) << n->penerima
             << setw(14) << n->wilayah << n->berat << " kg";
        if (n == antrean.head) cout << "   <- HEAD (paling depan)";
        if (n == antrean.tail) cout << "   <- TAIL (paling belakang)";
        cout << "\n";
    }
    garis();
    cout << "TOTAL ANTREAN: " << antrean.jumlah << "\n";
}

inline void bebaskanAntrean() {
    NodeAntrean t{};
    while (dequeue(t)) {}
}
#endif
