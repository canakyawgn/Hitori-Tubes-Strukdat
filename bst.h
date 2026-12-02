#ifndef BST_H
#define BST_H
#include "mll.h"

struct BSTNode {
    ContainerInfo info;
    string shipCode; // Kosong apabila kontainer tidak sedang dimuat.
    bool loaded;
    BSTNode* left;
    BSTNode* right;
};

// I.S. Akar terdefinisi. F.S. Indeks dengan key unik ditambahkan.
bool insertBST(BSTNode*& root, const ContainerInfo& info, const string& shipCode, bool loaded);
// I.S. Akar terdefinisi. F.S. Node ditemukan atau nullptr.
BSTNode* searchBST(BSTNode* root, int number);
// I.S. Akar terdefinisi. F.S. Node target dihapus, termasuk kasus 0/1/2 anak.
bool deleteBST(BSTNode*& root, int number);
// I.S. Akar terdefinisi. F.S. Indeks dicetak menaik menurut key.
void inorderBST(const BSTNode* root);
// I.S. Akar terdefinisi. F.S. Indeks dicetak pre-order.
void preorderBST(const BSTNode* root);
// I.S. Akar terdefinisi. F.S. Indeks dicetak post-order.
void postorderBST(const BSTNode* root);
// I.S. Akar terdefinisi. F.S. Minimum key atau nullptr.
const BSTNode* minimumBST(const BSTNode* root);
// I.S. Akar terdefinisi. F.S. Maksimum key atau nullptr.
const BSTNode* maximumBST(const BSTNode* root);
// I.S. Akar terdefinisi. F.S. Tinggi pohon (kosong=0, satu node=1).
int heightBST(const BSTNode* root);
// I.S. Akar terdefinisi. F.S. Jumlah node dihitung.
int countBST(const BSTNode* root);
// I.S. Akar terdefinisi. F.S. Seluruh node BST dibebaskan.
void clearBST(BSTNode*& root);
#endif
