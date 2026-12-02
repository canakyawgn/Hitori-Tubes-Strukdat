#include "operations.h"
#include <iostream>
using std::cout;

bool loadContainer(ShipList& ships, BSTNode*& root, const string& shipCode, const ContainerInfo& info) {
    ShipNode* ship = findShip(ships, shipCode);
    if (ship == nullptr || info.number <= 0 || (info.sizeFeet != 20 && info.sizeFeet != 40)
        || info.weight < 0 || info.owner.empty() || info.cargo.empty()) return false;
    BSTNode* previous = searchBST(root, info.number);
    if (previous != nullptr && previous->loaded) return false;
    if (previous != nullptr && (previous->info.sizeFeet != info.sizeFeet ||
        previous->info.cargo != info.cargo || previous->info.weight != info.weight ||
        previous->info.owner != info.owner)) return false;
    int requiredTEU = info.sizeFeet == 40 ? 2 : 1;
    if (usedTEU(ship) + requiredTEU > ship->capacityTEU) return false;
    if (!insertContainerLast(ship, info)) return false;
    if (previous != nullptr) {
        previous->loaded = true;
        previous->shipCode = shipCode;
    } else {
        insertBST(root, info, shipCode, true);
    }
    return true;
}

bool unloadContainer(ShipList& ships, BSTNode* root, int number) {
    BSTNode* entry = searchBST(root, number);
    if (entry == nullptr || !entry->loaded) return false;
    ShipNode* ship = findShip(ships, entry->shipCode);
    if (ship == nullptr || !removeContainer(ship, number)) return false;
    entry->loaded = false;
    entry->shipCode = "";
    return true;
}

bool deleteShipWithSync(ShipList& ships, BSTNode* root, const string& code) {
    ShipNode* ship = findShip(ships, code);
    if (ship == nullptr) return false;
    ContainerNode* child = ship->firstContainer;
    while (child != nullptr) {
        BSTNode* entry = searchBST(root, child->info.number);
        if (entry != nullptr) {
            entry->loaded = false;
            entry->shipCode = "";
        }
        child = child->next;
    }
    return removeShip(ships, code);
}

bool deleteContainerWithSync(ShipList& ships, BSTNode*& root, int number) {
    BSTNode* entry = searchBST(root, number);
    if (entry == nullptr) return false;
    if (entry->loaded) {
        ShipNode* ship = findShip(ships, entry->shipCode);
        if (ship == nullptr || !removeContainer(ship, number)) return false;
    }
    return deleteBST(root, number);
}

void trackContainer(BSTNode* root, int number) {
    BSTNode* entry = searchBST(root, number);
    if (entry == nullptr) {
        cout << "Kontainer tidak ditemukan.\n";
    } else {
        cout << "Nomor : " << entry->info.number << "\n"
             << "Ukuran : " << entry->info.sizeFeet << " kaki\n"
             << "Muatan : " << entry->info.cargo << "\n"
             << "Berat  : " << entry->info.weight << " ton\n"
             << "Pemilik: " << entry->info.owner << "\n"
             << "Status : " << (entry->loaded ? "DIMUAT" : "DIBONGKAR") << "\n"
             << "Kapal  : " << (entry->loaded ? entry->shipCode : "Tidak ada") << "\n";
    }
}

void printStatistics(const ShipList& ships) {
    ShipNode* ship = ships.first;
    ShipNode* heaviest = nullptr;
    double maximumWeight = -1;
    string largestOwner = "";
    int mostContainers = 0;
    while (ship != nullptr) {
        double weight = totalWeight(ship);
        if (weight > maximumWeight) {
            maximumWeight = weight;
            heaviest = ship;
        }
        ContainerNode* child = ship->firstContainer;
        while (child != nullptr) {
            int count = countContainersByOwner(ships, child->info.owner);
            if (count > mostContainers) {
                mostContainers = count;
                largestOwner = child->info.owner;
            }
            child = child->next;
        }
        ship = ship->next;
    }
    if (heaviest == nullptr) cout << "Belum ada kapal.\n";
    else cout << "Kapal dengan berat muatan terbesar: " << heaviest->name
              << " (" << heaviest->code << ") = " << maximumWeight << " ton\n";
    if (mostContainers == 0) cout << "Belum ada kontainer aktif.\n";
    else cout << "Pemilik kontainer terbanyak: " << largestOwner << " = " << mostContainers << " kontainer\n";
}
