#ifndef STACK_H
#define STACK_H
#include "struktur.h"
#include "ui.h"

inline void pushRiwayat(const string& resi, const string& lama, const string& baru,
                        const string& catatan) {
    NodeRiwayat* n = new NodeRiwayat{resi, lama, baru, waktuSekarang(), catatan, riwayat.top};
    riwayat.top = n;
    riwayat.jumlah++;
}

inline NodeRiwayat* peekRiwayat() { return riwayat.top; }

inline NodeRiwayat* cariRiwayat(const string& resi, const string& statusBaru = "") {
    for (NodeRiwayat* n = riwayat.top; n; n = n->next)
        if (n->resi == resi && (statusBaru.empty() || n->statusBaru == statusBaru)) return n;
    return nullptr;
}

inline void tampilRiwayat() {
    if (!riwayat.top) { cout << "Riwayat masih kosong.\n"; return; }
    cout << "(urut dari TOP = perubahan paling baru)\n";
    cout << left << setw(5) << "NO" << setw(9) << "RESI" << setw(11) << "LAMA"
         << setw(11) << "BARU" << setw(18) << "WAKTU" << "CATATAN\n";
    garis();
    int no = 1;
    for (NodeRiwayat* n = riwayat.top; n; n = n->next, no++)
        cout << left << setw(5) << no << setw(9) << n->resi << setw(11) << n->statusLama
             << setw(11) << n->statusBaru << setw(18) << n->waktu << n->catatan << "\n";
    garis();
    cout << "TOTAL RIWAYAT: " << riwayat.jumlah << "\n";
}

inline void bebaskanRiwayat() {
    while (riwayat.top) {
        NodeRiwayat* t = riwayat.top;
        riwayat.top = t->next;
        delete t;
    }
    riwayat.jumlah = 0;
}
#endif
