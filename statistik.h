#ifndef STATISTIK_H
#define STATISTIK_H
#include "struktur.h"
#include "mll.h"

inline void tampilStatistik() {
    judul("STATISTIK SISTEM");

    int diterima = 0;
    for (NodeRiwayat* n = riwayat.top; n; n = n->next)
        if (n->statusBaru == ST_DITERIMA) diterima++;

    int nKurir = jumlahKurir();
    int cDiproses = 0, cDikirim = 0, totalPaket = 0;
    float totalBeratSemua = 0;

    int maxN = 0, minN = 0;
    float maxB = 0, minB = 0;
    bool awalKurir = true, awalPaket = true;

    cout << "A. Beban per kurir\n";
    if (!headKurir) cout << "   (belum ada kurir)\n";
    else {
        cout << left << setw(8) << "ID" << setw(16) << "NAMA" << setw(8) << "PAKET"
             << setw(14) << "TOTAL BERAT" << "RATA-RATA BERAT\n";
        garis();
    }
    for (Kurir* k = headKurir; k; k = k->next) {
        int n = jumlahPaket(k);
        float tb = totalBerat(k);
        cout << left << setw(8) << k->id << setw(16) << k->nama << setw(8) << n
             << setw(14) << tb << (n ? tb / n : 0.0f) << " kg\n";

        if (awalKurir || n > maxN) maxN = n;
        if (awalKurir || n < minN) minN = n;
        awalKurir = false;

        for (Paket* p = k->firstChild; p; p = p->next) {
            totalPaket++;
            totalBeratSemua += p->berat;
            if (p->status == ST_DIPROSES) cDiproses++;
            else if (p->status == ST_DIKIRIM) cDikirim++;
            if (awalPaket || p->berat > maxB) maxB = p->berat;
            if (awalPaket || p->berat < minB) minB = p->berat;
            awalPaket = false;
        }
    }

    cout << "\nB. Min & Max\n";
    if (headKurir) {
        cout << "   Kurir paket terbanyak (" << maxN << " paket):\n";
        for (Kurir* k = headKurir; k; k = k->next)
            if (jumlahPaket(k) == maxN) cout << "      - " << k->id << " " << k->nama << "\n";
        cout << "   Kurir paket tersedikit (" << minN << " paket):\n";
        for (Kurir* k = headKurir; k; k = k->next)
            if (jumlahPaket(k) == minN) cout << "      - " << k->id << " " << k->nama << "\n";
    }
    if (totalPaket > 0) {
        cout << "   Paket terberat (" << maxB << " kg):\n";
        for (Kurir* k = headKurir; k; k = k->next)
            for (Paket* p = k->firstChild; p; p = p->next)
                if (p->berat == maxB) cout << "      - " << p->resi << " (kurir " << k->id << ")\n";
        cout << "   Paket teringan (" << minB << " kg):\n";
        for (Kurir* k = headKurir; k; k = k->next)
            for (Paket* p = k->firstChild; p; p = p->next)
                if (p->berat == minB) cout << "      - " << p->resi << " (kurir " << k->id << ")\n";
        cout << "   Rata-rata berat semua paket aktif : " << totalBeratSemua / totalPaket << " kg\n";
    } else cout << "   (belum ada paket yang ditugaskan)\n";

    cout << "\nC. Jumlah paket per status\n";
    cout << "   " << ST_MENUNGGU << " (antrean) : " << antrean.jumlah << "\n";
    cout << "   " << ST_DIPROSES << "            : " << cDiproses << "\n";
    cout << "   " << ST_DIKIRIM  << "             : " << cDikirim << "\n";
    cout << "   " << ST_DITERIMA << "            : " << diterima << "\n";
    cout << "\nTotal kurir: " << nKurir << " | Total paket aktif: " << totalPaket
         << " | Total riwayat: " << riwayat.jumlah << "\n";
}
#endif