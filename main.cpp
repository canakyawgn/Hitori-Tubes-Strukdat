#include "operations.h"
#include <iostream>
#include <string>
using std::cin;
using std::cout;
using std::getline;
using std::string;

// I.S. Standard input siap. F.S. Mengembalikan bilangan bulat dari pengguna.
int readInt(const string& prompt) {
    int value = 0;
    bool valid = false;
    while (!valid) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(10000, '\n');
            valid = true;
        } else {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Masukkan angka bulat yang valid.\n";
        }
    }
    return value;
}

// I.S. Standard input siap. F.S. Mengembalikan bilangan desimal dari pengguna.
double readDouble(const string& prompt) {
    double value = 0;
    bool valid = false;
    while (!valid) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(10000, '\n');
            valid = true;
        } else {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Masukkan angka yang valid.\n";
        }
    }
    return value;
}

// I.S. Standard input siap. F.S. Mengembalikan teks (boleh mengandung spasi).
string readText(const string& prompt) {
    string result;
    cout << prompt;
    getline(cin, result);
    return result;
}

// I.S. MLL/BST terdefinisi. F.S. Menu ditampilkan dan aksi pilihan dijalankan.
void runMenu(ShipList& ships, BSTNode*& index) {
    int option = -1;
    while (option != 0) {
        cout << "\n=== HITORI | BONGKAR MUAT KONTAINER ===\n"
             << " 1. Tambah kapal\n"
             << " 2. Muat kontainer\n"
             << " 3. Bongkar kontainer\n"
             << " 4. Lacak kontainer (BST)\n"
             << " 5. Statistik muatan\n"
             << " 6. Tampilkan kapal dan child\n"
             << " 7. Tampilkan kontainer dan parent\n"
             << " 8. Hapus kapal beserta relasinya\n"
             << " 9. Hapus data kontainer permanen\n"
             << "10. Traversal BST\n"
             << "11. Info BST (min/max/tinggi/jumlah)\n"
             << "12. Cari kapal\n"
             << "13. Cek relasi dan jumlah child/parent\n"
             << " 0. Keluar\n";
        option = readInt("Pilihan: ");
        if (option == 1) {
            string code = readText("Kode kapal: ");
            string name = readText("Nama kapal: ");
            string country = readText("Negara asal: ");
            int capacity = readInt("Kapasitas TEU: ");
            cout << (insertShipFirst(ships, code, name, country, capacity) ? "Kapal ditambahkan.\n" : "Gagal: kode duplikat atau data tidak valid.\n");
        } else if (option == 2) {
            string shipCode = readText("Kode kapal tujuan: ");
            int number = readInt("Nomor kontainer: ");
            BSTNode* stored = searchBST(index, number);
            ContainerInfo info;
            if (stored != nullptr) {
                info = stored->info;
                cout << "Data kontainer sudah terdaftar. Menggunakan data sebelumnya.\n";
            } else {
                info.number = number;
                info.sizeFeet = readInt("Ukuran (20/40 kaki): ");
                info.cargo = readText("Isi muatan: ");
                info.weight = readDouble("Berat (ton): ");
                info.owner = readText("Pemilik: ");
            }
            bool success = loadContainer(ships, index, shipCode, info);
            cout << (success ? "Kontainer berhasil dimuat.\n" : "Gagal: kapal/kapasitas/data tidak valid atau kontainer masih dimuat.\n");
            ShipNode* ship = findShip(ships, shipCode);
            if (success && ship != nullptr) cout << "TEU terpakai: " << usedTEU(ship) << "/" << ship->capacityTEU << "\n";
        } else if (option == 3) {
            int number = readInt("Nomor kontainer yang dibongkar: ");
            cout << (unloadContainer(ships, index, number) ? "Kontainer dibongkar; status BST diperbarui.\n" : "Gagal: kontainer tidak sedang dimuat.\n");
        } else if (option == 4) {
            trackContainer(index, readInt("Nomor kontainer: "));
        } else if (option == 5) {
            printStatistics(ships);
        } else if (option == 6) {
            printShips(ships);
        } else if (option == 7) {
            printContainersAndShips(ships);
        } else if (option == 8) {
            string code = readText("Kode kapal yang dihapus: ");
            cout << (deleteShipWithSync(ships, index, code) ? "Kapal dihapus; semua indeks child tetap tercatat sebagai dibongkar.\n" : "Kapal tidak ditemukan.\n");
        } else if (option == 9) {
            int number = readInt("Nomor kontainer yang dihapus permanen: ");
            cout << (deleteContainerWithSync(ships, index, number) ? "Kontainer dihapus dari MLL dan BST.\n" : "Kontainer tidak ditemukan.\n");
        } else if (option == 10) {
            cout << "In-order (urut menaik):\n";
            inorderBST(index);
            cout << "Pre-order:\n";
            preorderBST(index);
            cout << "Post-order:\n";
            postorderBST(index);
        } else if (option == 11) {
            const BSTNode* minNode = minimumBST(index);
            const BSTNode* maxNode = maximumBST(index);
            cout << "Jumlah: " << countBST(index) << " | Tinggi: " << heightBST(index) << "\n";
            if (minNode != nullptr && maxNode != nullptr) cout << "Min: " << minNode->info.number << " | Max: " << maxNode->info.number << "\n";
            else cout << "BST kosong.\n";
        } else if (option == 12) {
            ShipNode* ship = findShip(ships, readText("Kode kapal: "));
            if (ship == nullptr) cout << "Kapal tidak ditemukan.\n";
            else cout << ship->name << " | kontainer: " << countContainers(ship)
                      << " | sisa TEU: " << ship->capacityTEU - usedTEU(ship) << "\n";
        } else if (option == 13) {
            string code = readText("Kode kapal: ");
            int number = readInt("Nomor kontainer: ");
            ShipNode* ship = findShip(ships, code);
            ShipNode* realParent = nullptr;
            ContainerNode* found = findContainer(ships, number, realParent);
            cout << "Berelasi? " << (ship != nullptr && realParent == ship && found != nullptr ? "Ya" : "Tidak") << "\n"
                 << "Jumlah child kapal: " << countContainers(ship) << "\n"
                 << "Jumlah parent kontainer: " << countShipsForContainer(ships, number) << "\n";
        } else if (option != 0) {
            cout << "Pilihan tidak tersedia.\n";
        }
    }
}

int main() {
    ShipList ships;
    initShips(ships);
    BSTNode* index = nullptr;
    runMenu(ships, index);
    clearShips(ships);
    clearBST(index);
    cout << "Program selesai.\n";
    return 0;
}
