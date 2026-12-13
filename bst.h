#ifndef BST_H
#define BST_H
#include "struktur.h"
#include "ui.h"

inline NodeBST* sisipBST(NodeBST* r, Paket* p, Kurir* k) {
    if (!r) return new NodeBST{p->resi, p, k, nullptr, nullptr};
    if (p->resi < r->resi) r->kiri = sisipBST(r->kiri, p, k);
    else                   r->kanan = sisipBST(r->kanan, p, k);
    return r;
}

inline NodeBST* cariBST(NodeBST* r, const string& resi) {
    while (r) {
        if (resi == r->resi) return r;
        r = (resi < r->resi) ? r->kiri : r->kanan;
    }
    return nullptr;
}

inline NodeBST* nodeTerkecil(NodeBST* r) {
    while (r->kiri) r = r->kiri;
    return r;
}

inline NodeBST* hapusBST(NodeBST* r, const string& resi) {
    if (!r) return nullptr;
    if (resi < r->resi)      r->kiri  = hapusBST(r->kiri, resi);
    else if (resi > r->resi) r->kanan = hapusBST(r->kanan, resi);
    else {
        if (!r->kiri)  { NodeBST* t = r->kanan; delete r; return t; }
        if (!r->kanan) { NodeBST* t = r->kiri;  delete r; return t; }
        NodeBST* s = nodeTerkecil(r->kanan);
        string kunci = s->resi;
        r->resi = s->resi; r->paket = s->paket; r->kurir = s->kurir;
        r->kanan = hapusBST(r->kanan, kunci);
    }
    return r;
}

inline void cetakNode(const NodeBST* n) { cout << n->resi << "[" << n->kurir->id << "]  "; }

inline void inorder(const NodeBST* r) {
    if (!r) return;
    inorder(r->kiri); cetakNode(r); inorder(r->kanan);
}

inline void preorder(const NodeBST* r) {
    if (!r) return;
    cetakNode(r); preorder(r->kiri); preorder(r->kanan);
}

inline void postorder(const NodeBST* r) {
    if (!r) return;
    postorder(r->kiri); postorder(r->kanan); cetakNode(r);
}

inline void bebaskanBST(NodeBST* r) {
    if (!r) return;
    bebaskanBST(r->kiri);
    bebaskanBST(r->kanan);
    delete r;
}
#endif