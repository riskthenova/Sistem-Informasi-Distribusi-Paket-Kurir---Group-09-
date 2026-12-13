#ifndef STRUKTUR_H
#define STRUKTUR_H
#include <string>
using namespace std;

const string ST_MENUNGGU = "Menunggu";
const string ST_DIPROSES = "Diproses";
const string ST_DIKIRIM  = "Dikirim";
const string ST_DITERIMA = "Diterima";
const string K_AKTIF    = "Aktif";
const string K_NONAKTIF = "Nonaktif";

struct Paket {
    string resi;
    string penerima;
    string alamat;
    string wilayah;
    string status;
    float  berat;
    Paket* next;
};

struct Kurir {
    string id;
    string nama;
    string wilayah;
    string status;
    Kurir* next;
    Paket* firstChild;
};

struct NodeBST {
    string   resi;
    Paket*   paket;
    Kurir*   kurir;
    NodeBST* kiri;
    NodeBST* kanan;
};

struct NodeAntrean {
    string resi, penerima, alamat, wilayah;
    float  berat;
    NodeAntrean* next;
};
struct Antrean {
    NodeAntrean* head;
    NodeAntrean* tail;
    int jumlah;
};

struct NodeRiwayat {
    string resi, statusLama, statusBaru, waktu, catatan;
    NodeRiwayat* next;
};
struct Riwayat {
    NodeRiwayat* top;
    int jumlah;
};

inline Kurir*    headKurir = nullptr;
inline Antrean   antrean   = {nullptr, nullptr, 0};
inline NodeBST*  rootBST   = nullptr;
inline Riwayat   riwayat   = {nullptr, 0};
#endif
