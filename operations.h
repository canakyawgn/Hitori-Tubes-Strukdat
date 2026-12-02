#ifndef OPERATIONS_H
#define OPERATIONS_H
#include "mll.h"
#include "bst.h"

// I.S. MLL/BST terdefinisi. F.S. Kontainer berhasil dimuat jika valid.
bool loadContainer(ShipList& ships, BSTNode*& root, const string& shipCode, const ContainerInfo& info);
// I.S. MLL/BST terdefinisi. F.S. Relasi dilepas dan status BST menjadi dibongkar.
bool unloadContainer(ShipList& ships, BSTNode* root, int number);
// I.S. MLL/BST terdefinisi. F.S. Kapal beserta relasi dihapus; indeks kontainer tetap ada.
bool deleteShipWithSync(ShipList& ships, BSTNode* root, const string& code);
// I.S. MLL/BST terdefinisi. F.S. Data kontainer dihapus permanen dari MLL dan BST.
bool deleteContainerWithSync(ShipList& ships, BSTNode*& root, int number);
// I.S. BST terdefinisi. F.S. Hasil pelacakan dicetak.
void trackContainer(BSTNode* root, int number);
// I.S. MLL terdefinisi. F.S. Statistik muatan ditampilkan.
void printStatistics(const ShipList& ships);
#endif
