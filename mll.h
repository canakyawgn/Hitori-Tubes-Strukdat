#ifndef MLL_H
#define MLL_H
#include <string>
using std::string;

struct ContainerInfo {
    int number;
    int sizeFeet;
    string cargo;
    double weight;
    string owner;
};

struct ContainerNode {
    ContainerInfo info;
    ContainerNode* next;
};

struct ShipNode {
    string code;
    string name;
    string country;
    int capacityTEU;
    ContainerNode* firstContainer;
    ShipNode* next;
};

struct ShipList {
    ShipNode* first;
};

// I.S. List kapal belum diinisialisasi. F.S. List kapal kosong.
void initShips(ShipList& ships);
// I.S. List kapal terdefinisi. F.S. Mengembalikan pointer kapal sesuai kode atau nullptr.
ShipNode* findShip(const ShipList& ships, const string& code);
// I.S. List kapal tersedia. F.S. Kapal baru ditambahkan di awal jika kode unik dan kapasitas valid.
bool insertShipFirst(ShipList& ships, const string& code, const string& name,
                     const string& country, int capacityTEU);
// I.S. Kapal valid. F.S. Kontainer dimasukkan di akhir child-list kapal.
bool insertContainerLast(ShipNode* ship, const ContainerInfo& info);
// I.S. List kapal tersedia. F.S. Pointer child berdasarkan nomor atau nullptr.
ContainerNode* findContainer(const ShipList& ships, int number, ShipNode*& ship);
// I.S. Kapal dan nomor kontainer tersedia. F.S. Child dilepas dan memorinya dibebaskan.
bool removeContainer(ShipNode* ship, int number);
// I.S. List kapal tersedia. F.S. Kapal dan seluruh child dihapus dari memori.
bool removeShip(ShipList& ships, const string& code);
// I.S. Kapal valid. F.S. Jumlah child dihitung.
int countContainers(const ShipNode* ship);
// I.S. List kapal tersedia. F.S. Jumlah relasi child dihitung (0 atau 1).
int countShipsForContainer(const ShipList& ships, int number);
// I.S. Kapal valid. F.S. Total TEU yang sedang terpakai dihitung.
int usedTEU(const ShipNode* ship);
// I.S. Kapal valid. F.S. Berat total kontainer yang dimuat dihitung.
double totalWeight(const ShipNode* ship);
// I.S. List kapal tersedia. F.S. Semua kapal dan child-nya ditampilkan.
void printShips(const ShipList& ships);
// I.S. List kapal tersedia. F.S. Semua kontainer dan parent-nya ditampilkan.
void printContainersAndShips(const ShipList& ships);
// I.S. List kapal tersedia. F.S. Jumlah kontainer aktif pemilik dihitung.
int countContainersByOwner(const ShipList& ships, const string& owner);
// I.S. List kapal tersedia. F.S. Seluruh node MLL dibebaskan.
void clearShips(ShipList& ships);
#endif
