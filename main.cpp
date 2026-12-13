#include "struktur.h"
#include "ui.h"
#include "mll.h"
#include "queue.h"
#include "bst.h"
#include "stack.h"
#include "statistik.h"

bool resiSudahAda(const string& resi) {
    return posisiAntrean(resi) > 0 || cariBST(rootBST, resi) || cariRiwayat(resi);
}

void pesanTidakAktif(const string& resi) {
    int pos = posisiAntrean(resi);
    if (pos > 0)
        cout << "Paket " << resi << " masih di antrean (posisi " << pos
             << "), belum ditugaskan ke kurir.\n";
    else if (cariRiwayat(resi, ST_DITERIMA))
        cout << "Paket " << resi << " sudah diterima (lihat menu Riwayat Status).\n";
    else
        cout << "Nomor resi " << resi << " tidak ditemukan.\n";
}

void tugaskan(Kurir* k) {
    NodeAntrean temp{};
    if (!dequeue(temp)) return;
    Paket* p = tambahPaket(k, temp);
    rootBST = sisipBST(rootBST, p, k);
    pushRiwayat(p->resi, ST_MENUNGGU, ST_DIPROSES, "Ditugaskan ke " + k->id);
}

void muatDataContoh() {
    tambahKurir("K01", "Budi", "Semarang", K_AKTIF);
    tambahKurir("K02", "Sari", "Semarang", K_AKTIF);
    tambahKurir("K03", "Andi", "Demak",    K_AKTIF);
    tambahKurir("K04", "Rina", "Semarang", K_NONAKTIF);
    enqueue("RS005", "Ani",  "Jl. Pandanaran 5",  "Semarang", 2.5f);
    enqueue("RS002", "Dedi", "Jl. Pemuda 10",     "Semarang", 1.2f);
    enqueue("RS008", "Tono", "Jl. Kudus 3",       "Demak",    4.0f);
    enqueue("RS001", "Wati", "Jl. Setiabudi 7",   "Semarang", 0.8f);
    enqueue("RS004", "Joko", "Jl. Pantura 9",     "Demak",    3.3f);
    enqueue("RS007", "Lina", "Jl. Gajah Mada 2",  "Semarang", 5.1f);
    tugaskan(cariKurir("K01"));
    tugaskan(cariKurir("K02"));
    tugaskan(cariKurir("K03"));
}

void daftarKurir() {
    judul("PENDAFTARAN KURIR (MLL)");
    string id = besar(bacaTeks("ID Kurir"));
    if (cariKurir(id)) { cout << "ID " << id << " sudah dipakai kurir lain.\n"; return; }
    string nama = bacaTeks("Nama");
    string wil  = bacaTeks("Wilayah");
    int s = bacaInt("Status (1=Aktif, 2=Nonaktif)", 1, 2);
    tambahKurir(id, nama, wil, s == 1 ? K_AKTIF : K_NONAKTIF);
    cout << "Kurir " << id << " berhasil didaftarkan.\n";
}

void updateKurir() {
    judul("UPDATE DATA KURIR (MLL)");
    Kurir* k = cariKurir(bacaTeks("ID Kurir yang Ingin Diupdate"));
    if (!k) { cout << "Kurir tidak ditemukan.\n"; return; }
    cout << "Data saat ini: " << k->nama << " | " << k->wilayah << " | " << k->status << "\n";
    cout << "(kosongkan jika tidak ingin mengubah)\n";

    string nama = bacaTeks("Nama baru", true);
    if (!nama.empty()) k->nama = nama;

    string wil = bacaTeks("Wilayah baru", true);
    if (!wil.empty()) {
        if (k->firstChild) cout << "Wilayah tidak diubah: kurir masih membawa paket.\n";
        else k->wilayah = wil;
    }

    string st = bacaTeks("Status baru (1=Aktif, 2=Nonaktif)", true);
    if (st == "1") k->status = K_AKTIF;
    else if (st == "2") k->status = K_NONAKTIF;
    else if (!st.empty()) cout << "Status tidak diubah (pilihan tidak valid).\n";
    cout << "Data kurir diperbarui.\n";
}

void pecatKurir() {
    judul("PECAT KURIR (MLL)");
    Kurir* k = cariKurir(bacaTeks("ID Kurir yang Ingin Dihapus"));
    if (!k) { cout << "Kurir tidak ditemukan.\n"; return; }
    if (k->firstChild) {
        cout << "Gagal: kurir masih membawa " << jumlahPaket(k)
             << " paket. Alihkan dulu lewat menu Pengalihan Paket.\n";
        return;
    }
    if (!bacaYN("Konfirmasi hapus kurir " + k->id + " (" + k->nama + ")")) {
        cout << "Dibatalkan.\n";
        return;
    }
    hapusNodeKurir(k);
    cout << "Kurir berhasil dihapus.\n";
}

void cariKurirMenu() {
    judul("CARI KURIR (MLL)");
    Kurir* k = cariKurir(bacaTeks("ID Kurir yang Ingin Dicari"));
    if (!k) { cout << "Kurir tidak ditemukan.\n"; return; }
    cout << "ID      : " << k->id << "\nNama    : " << k->nama << "\nWilayah : " << k->wilayah
         << "\nStatus  : " << k->status << "\nPaket   : " << jumlahPaket(k)
         << " (total " << totalBerat(k) << " kg)\n";
}

void kelolaKurir() {
    int p;
    do {
        judul("LIHAT & KELOLA DATA KURIR (MLL)");
        tampilDaftarKurir();
        cout << "\n1. Update Data Kurir (MLL)\n2. Pecat Kurir (MLL)\n"
                "3. Detail Seluruh Kurir & Paket (MLL)\n0. Kembali\n";
        p = bacaInt("Pilih", 0, 3);
        switch (p) {
            case 1: updateKurir(); break;
            case 2: pecatKurir(); break;
            case 3: judul("DETAIL KURIR & PAKET (MLL)"); tampilDetailKurir(); break;
        }
        if (p != 0) jeda();
    } while (p != 0);
}

void menuKurir() {
    int p;
    do {
        judul("MENU KURIR");
        cout << "1. Pendaftaran Kurir (MLL)\n2. Lihat & Kelola Data Kurir (MLL)\n"
                "3. Cari Kurir (MLL)\n0. Kembali\n";
        p = bacaInt("Pilih", 0, 3);
        switch (p) {
            case 1: daftarKurir(); jeda(); break;
            case 2: kelolaKurir(); break;
            case 3: cariKurirMenu(); jeda(); break;
        }
    } while (p != 0);
}

void inputPaket() {
    judul("INPUT PAKET MASUK (QUEUE: ENQUEUE)");
    string resi = besar(bacaTeks("Nomor Resi"));
    if (resiSudahAda(resi)) { cout << "Nomor resi sudah pernah dipakai.\n"; return; }
    string penerima = bacaTeks("Penerima");
    string alamat   = bacaTeks("Alamat");
    float  berat    = bacaFloat("Berat (kg)");
    string wilayah  = bacaTeks("Tujuan Wilayah");
    enqueue(resi, penerima, alamat, wilayah, berat);
    cout << "Paket masuk antrean (status " << ST_MENUNGGU << ", posisi " << antrean.jumlah << ").\n";
}

void penugasanKurir() {
    judul("PENUGASAN KURIR (QUEUE: DEQUEUE, MLL, BST)");
    NodeAntrean* h = peek();
    if (!h) { cout << "Antrean kosong.\n"; return; }
    string resi = h->resi, wil = h->wilayah;
    cout << "Paket paling depan: " << resi << " | " << h->penerima << " | " << h->alamat
         << " | " << wil << " | " << h->berat << " kg\n\n";

    int n = 0;
    cout << left << setw(8) << "ID" << setw(16) << "NAMA" << setw(16) << "WILAYAH"
         << "TOTAL PAKET AKTIF\n";
    garis();
    for (Kurir* k = headKurir; k; k = k->next)
        if (k->status == K_AKTIF && sama(k->wilayah, wil)) {
            cout << left << setw(8) << k->id << setw(16) << k->nama << setw(16) << k->wilayah
                 << jumlahPaket(k) << "\n";
            n++;
        }
    if (n == 0) {
        cout << "(tidak ada kurir aktif di wilayah " << wil << ")\n";
        if (antrean.jumlah > 1 && bacaYN("Pindahkan paket ini ke belakang antrean")) {
            pindahKeBelakang();
            cout << "Paket dipindah ke belakang antrean.\n";
        }
        return;
    }

    while (true) {
        string id = besar(bacaTeks("ID Kurir yang Ditugaskan (0 = batal)"));
        if (id == "0") return;
        Kurir* k = cariKurir(id);
        if (k && k->status == K_AKTIF && sama(k->wilayah, wil)) {
            if (!bacaYN("Konfirmasi penugasan")) { cout << "Dibatalkan.\n"; return; }
            tugaskan(k);
            cout << "Paket " << resi << " ditugaskan ke " << k->id << " (" << k->nama
                 << "), status " << ST_DIPROSES << ".\n";
            return;
        }
        cout << "ID tidak ada di daftar kurir di atas.\n";
    }
}

void updateStatus() {
    judul("UPDATE STATUS PAKET (STACK: PUSH)");
    string resi = besar(bacaTeks("Nomor Resi Paket"));
    NodeBST* n = cariBST(rootBST, resi);
    if (!n) { pesanTidakAktif(resi); return; }
    Paket* p = n->paket;
    Kurir* k = n->kurir;

    string lama = p->status;
    string baru = (lama == ST_DIPROSES) ? ST_DIKIRIM : ST_DITERIMA;
    cout << "Status saat ini : " << lama << "\nStatus baru     : " << baru << "\n";
    string cat = bacaTeks("Catatan (boleh kosong)", true);
    if (cat.empty()) cat = "-";
    if (!bacaYN("Konfirmasi update status")) { cout << "Dibatalkan.\n"; return; }

    pushRiwayat(resi, lama, baru, cat);
    if (baru == ST_DITERIMA) {
        hapusPaket(k, resi);
        rootBST = hapusBST(rootBST, resi);
        cout << "Paket diterima. Node dihapus dari daftar kurir " << k->id << " dan BST.\n";
    } else {
        p->status = baru;
        cout << "Status paket diperbarui menjadi " << baru << ".\n";
    }
}

void lacakPaket() {
    judul("LACAK PAKET (BST)");
    string resi = besar(bacaTeks("Nomor Resi yang Dicari"));
    NodeBST* n = cariBST(rootBST, resi);
    if (n) {
        Paket* p = n->paket;
        cout << "Resi     : " << p->resi << "\nPenerima : " << p->penerima
             << "\nAlamat   : " << p->alamat << "\nWilayah  : " << p->wilayah
             << "\nBerat    : " << p->berat << " kg\nStatus   : " << p->status
             << "\nKurir    : " << n->kurir->id << " - " << n->kurir->nama << "\n";
    } else pesanTidakAktif(resi);

    if (!rootBST) { cout << "BST kosong (belum ada paket yang ditugaskan).\n"; return; }
    int t = bacaInt("\nTraversal BST (1=Inorder, 2=Preorder, 3=Postorder, 0=Tidak)", 0, 3);
    if (t == 0) return;
    cout << (t == 1 ? "Inorder   : " : t == 2 ? "Preorder  : " : "Postorder : ");
    if (t == 1) inorder(rootBST);
    else if (t == 2) preorder(rootBST);
    else postorder(rootBST);
    cout << "\n(format: resi[ID kurir])\n";
}

void pengalihanPaket() {
    judul("PENGALIHAN PAKET (MLL)");
    int n = 0;
    cout << "Kurir asal (yang masih punya paket aktif):\n";
    cout << left << setw(8) << "ID" << setw(16) << "NAMA" << setw(16) << "WILAYAH"
         << "TOTAL PAKET\n";
    garis();
    for (Kurir* k = headKurir; k; k = k->next)
        if (k->firstChild) {
            cout << left << setw(8) << k->id << setw(16) << k->nama << setw(16) << k->wilayah
                 << jumlahPaket(k) << "\n";
            n++;
        }
    if (n == 0) { cout << "(tidak ada kurir yang membawa paket)\n"; return; }

    Kurir* asal = cariKurir(bacaTeks("ID Kurir Asal"));
    if (!asal || !asal->firstChild) { cout << "Kurir asal tidak valid atau tidak punya paket.\n"; return; }

    n = 0;
    cout << "\nKurir tujuan (aktif, wilayah sama, bukan kurir asal):\n";
    cout << left << setw(8) << "ID" << setw(16) << "NAMA" << setw(16) << "WILAYAH"
         << "TOTAL PAKET\n";
    garis();
    for (Kurir* k = headKurir; k; k = k->next)
        if (k != asal && k->status == K_AKTIF && sama(k->wilayah, asal->wilayah)) {
            cout << left << setw(8) << k->id << setw(16) << k->nama << setw(16) << k->wilayah
                 << jumlahPaket(k) << "\n";
            n++;
        }
    if (n == 0) { cout << "(tidak ada kurir pengganti yang cocok)\n"; return; }

    Kurir* tujuan = cariKurir(bacaTeks("ID Kurir Tujuan"));
    if (!tujuan || tujuan == asal || tujuan->status != K_AKTIF || !sama(tujuan->wilayah, asal->wilayah)) {
        cout << "Kurir tujuan tidak valid.\n";
        return;
    }
    if (!bacaYN("Konfirmasi pengalihan " + asal->id + " -> " + tujuan->id)) {
        cout << "Dibatalkan.\n";
        return;
    }

    if (!tujuan->firstChild) tujuan->firstChild = asal->firstChild;
    else {
        Paket* ujung = tujuan->firstChild;
        while (ujung->next) ujung = ujung->next;
        ujung->next = asal->firstChild;
    }
    int pindah = 0;
    for (Paket* p = asal->firstChild; p; p = p->next) {
        NodeBST* nb = cariBST(rootBST, p->resi);
        if (nb) nb->kurir = tujuan;
        pindah++;
    }
    asal->firstChild = nullptr;
    cout << pindah << " paket berhasil dialihkan dari " << asal->id << " ke " << tujuan->id << ".\n";
}

void kelolaAntreanRiwayat() {
    int p;
    do {
        judul("LIHAT & KELOLA ANTREAN DAN RIWAYAT PAKET");
        cout << "ANTREAN PAKET (Queue)\n";
        tampilAntrean();
        cout << "\nRIWAYAT STATUS (Stack)\n";
        tampilRiwayat();
        cout << "\n1. Penugasan Kurir (Queue: Dequeue, MLL, BST)\n"
                "2. Update Status Paket (Stack: Push)\n0. Kembali\n";
        p = bacaInt("Pilih", 0, 2);
        switch (p) {
            case 1: penugasanKurir(); break;
            case 2: updateStatus(); break;
        }
        if (p != 0) jeda();
    } while (p != 0);
}

void menuPaket() {
    int p;
    do {
        judul("MENU PAKET");
        cout << "1. Input Paket Masuk (Queue: Enqueue)\n"
                "2. Lihat & Kelola Antrean dan Riwayat Paket (Queue & Stack)\n"
                "3. Lacak Paket (BST)\n4. Pengalihan Paket (MLL)\n0. Kembali\n";
        p = bacaInt("Pilih", 0, 4);
        switch (p) {
            case 1: inputPaket(); jeda(); break;
            case 2: kelolaAntreanRiwayat(); break;
            case 3: lacakPaket(); jeda(); break;
            case 4: pengalihanPaket(); jeda(); break;
        }
    } while (p != 0);
}

int main() {
    cout << fixed << setprecision(1);

    if (bacaYN("Muat data contoh untuk demo")) {
        muatDataContoh();
        cout << "Data contoh dimuat (4 kurir, 6 paket).\n";
    }

    int p;
    do {
        judul("SISTEM DISTRIBUSI PAKET KURIR");
        cout << "1. Kurir\n2. Paket\n3. Statistik\n0. Keluar\n";
        p = bacaInt("Pilih", 0, 3);
        if (p == 1) menuKurir();
        else if (p == 2) menuPaket();
        else if (p == 3) { tampilStatistik(); jeda(); }
    } while (p != 0);

    for (Kurir* k = headKurir; k;) {
        for (Paket* c = k->firstChild; c;) { Paket* t = c; c = c->next; delete t; }
        Kurir* t = k; k = k->next; delete t;
    }
    headKurir = nullptr;
    bebaskanBST(rootBST);
    bebaskanAntrean();
    bebaskanRiwayat();
    cout << "Terima kasih. Program selesai.\n";
    
    return 0;
}