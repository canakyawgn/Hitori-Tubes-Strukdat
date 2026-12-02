#include "mll.h"
#include <iostream>
using std::cout;

void initShips(ShipList& ships) { ships.first = nullptr; }

ShipNode* findShip(const ShipList& ships, const string& code) {
    ShipNode* current = ships.first;
    while (current != nullptr && current->code != code) {
        current = current->next;
    }
    return current;
}

bool insertShipFirst(ShipList& ships, const string& code, const string& name,
                     const string& country, int capacityTEU) {
    if (code.empty() || name.empty() || capacityTEU <= 0 || findShip(ships, code) != nullptr) {
        return false;
    }
    ShipNode* node = new ShipNode{code, name, country, capacityTEU, nullptr, ships.first};
    ships.first = node;
    return true;
}

bool insertContainerLast(ShipNode* ship, const ContainerInfo& info) {
    if (ship == nullptr) return false;
    ContainerNode* current = ship->firstContainer;
    bool duplicate = false;
    while (current != nullptr) {
        if (current->info.number == info.number) duplicate = true;
        current = current->next;
    }
    if (duplicate) return false;
    ContainerNode* node = new ContainerNode{info, nullptr};
    if (ship->firstContainer == nullptr) {
        ship->firstContainer = node;
    } else {
        current = ship->firstContainer;
        while (current->next != nullptr) {
            current = current->next;
        }
        current->next = node;
    }
    return true;
}

ContainerNode* findContainer(const ShipList& ships, int number, ShipNode*& ship) {
    ship = nullptr;
    ShipNode* currentShip = ships.first;
    ContainerNode* found = nullptr;
    while (currentShip != nullptr && found == nullptr) {
        ContainerNode* current = currentShip->firstContainer;
        while (current != nullptr && found == nullptr) {
            if (current->info.number == number) {
                found = current;
                ship = currentShip;
            } else {
                current = current->next;
            }
        }
        if (found == nullptr) currentShip = currentShip->next;
    }
    return found;
}

bool removeContainer(ShipNode* ship, int number) {
    if (ship == nullptr) return false;
    ContainerNode* current = ship->firstContainer;
    ContainerNode* previous = nullptr;
    while (current != nullptr && current->info.number != number) {
        previous = current;
        current = current->next;
    }
    if (current == nullptr) return false;
    if (previous == nullptr) ship->firstContainer = current->next;
    else previous->next = current->next;
    delete current;
    return true;
}

bool removeShip(ShipList& ships, const string& code) {
    ShipNode* current = ships.first;
    ShipNode* previous = nullptr;
    while (current != nullptr && current->code != code) {
        previous = current;
        current = current->next;
    }
    if (current == nullptr) return false;
    if (previous == nullptr) ships.first = current->next;
    else previous->next = current->next;
    ContainerNode* child = current->firstContainer;
    while (child != nullptr) {
        ContainerNode* next = child->next;
        delete child;
        child = next;
    }
    delete current;
    return true;
}

int countContainers(const ShipNode* ship) {
    int count = 0;
    const ContainerNode* current = ship == nullptr ? nullptr : ship->firstContainer;
    while (current != nullptr) {
        ++count;
        current = current->next;
    }
    return count;
}

int countShipsForContainer(const ShipList& ships, int number) {
    ShipNode* parent = nullptr;
    return findContainer(ships, number, parent) == nullptr ? 0 : 1;
}

int usedTEU(const ShipNode* ship) {
    int result = 0;
    const ContainerNode* current = ship == nullptr ? nullptr : ship->firstContainer;
    while (current != nullptr) {
        result += current->info.sizeFeet == 40 ? 2 : 1;
        current = current->next;
    }
    return result;
}

double totalWeight(const ShipNode* ship) {
    double result = 0;
    const ContainerNode* current = ship == nullptr ? nullptr : ship->firstContainer;
    while (current != nullptr) {
        result += current->info.weight;
        current = current->next;
    }
    return result;
}

void printShips(const ShipList& ships) {
    if (ships.first == nullptr) cout << "Belum ada kapal.\n";
    ShipNode* ship = ships.first;
    while (ship != nullptr) {
        cout << "\nKapal " << ship->code << " - " << ship->name << " (" << ship->country
             << ") | TEU " << usedTEU(ship) << "/" << ship->capacityTEU << "\n";
        ContainerNode* child = ship->firstContainer;
        if (child == nullptr) cout << "  (Tidak ada kontainer)\n";
        while (child != nullptr) {
            cout << "  - #" << child->info.number << " | " << child->info.sizeFeet
                 << " kaki | " << child->info.weight << " ton | " << child->info.owner << "\n";
            child = child->next;
        }
        ship = ship->next;
    }
}

void printContainersAndShips(const ShipList& ships) {
    bool any = false;
    ShipNode* ship = ships.first;
    while (ship != nullptr) {
        ContainerNode* child = ship->firstContainer;
        while (child != nullptr) {
            cout << "#" << child->info.number << " -> " << ship->code << " (" << ship->name << ")\n";
            any = true;
            child = child->next;
        }
        ship = ship->next;
    }
    if (!any) cout << "Belum ada kontainer yang dimuat.\n";
}

int countContainersByOwner(const ShipList& ships, const string& owner) {
    int count = 0;
    ShipNode* ship = ships.first;
    while (ship != nullptr) {
        ContainerNode* child = ship->firstContainer;
        while (child != nullptr) {
            if (child->info.owner == owner) ++count;
            child = child->next;
        }
        ship = ship->next;
    }
    return count;
}

void clearShips(ShipList& ships) {
    while (ships.first != nullptr) {
        removeShip(ships, ships.first->code);
    }
}
