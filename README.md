# HITORI — Bongkar Muat Kontainer Pelabuhan

Tugas Besar Struktur Data IF-49-REG11, Semester Ganjil 2026/2027.

**Topik 5**: Implementasi **Multi Linked List model MLL-00 (1-N)** dan **Binary Search Tree (BST)** menggunakan **C++** berbasis console.

## Struktur Data

- **Parent (MLL)**: kapal (`kode`, `nama`, `negara`, `kapasitas TEU`). Kapal baru dimasukkan dengan `insertFirst`.
- **Child (MLL)**: kontainer (`nomor`, `ukuran`, `muatan`, `berat`, `pemilik`). Kontainer aktif dimasukkan dengan `insertLast` pada kapal yang dipilih.
- **BST**: indeks **nomor kontainer** yang unik. Node menyimpan salinan data kontainer, kode kapal saat sedang dimuat, dan status `loaded`. Kontainer yang dibongkar tetap ada di BST (status dibongkar), sedangkan data kontainer yang dihapus permanen dihapus pula dari BST.
- **Key kembar**: ditolak. Satu nomor kontainer hanya memiliki satu record BST.
- In-order traversal BST menghasilkan daftar nomor kontainer **urut menaik** tanpa menggunakan algoritma sorting STL.
- Statistik pemilik terbanyak menghitung **kontainer yang masih dimuat**, bukan riwayat yang telah dibongkar.

## Cara kompilasi dan menjalankan

Perlu compiler yang mendukung **C++11** atau lebih baru (contoh: `g++`).

```bash
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp mll.cpp bst.cpp operations.cpp -o pelabuhan
./pelabuhan
```

Di Windows (MinGW):

```powershell
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp mll.cpp bst.cpp operations.cpp -o pelabuhan.exe
.\pelabuhan.exe
```

## Fitur menu

1. Tambah kapal
2. Muat kontainer (pengecekan TEU)
3. Bongkar kontainer (sinkronisasi BST)
4. Lacak kontainer (BST)
5. Statistik: kapal dengan berat muatan terbesar dan pemilik dengan jumlah kontainer aktif terbanyak
6. Tampilkan semua kapal beserta child
7. Tampilkan kontainer dan parent-nya
8. Hapus kapal beserta relasi dan perbarui status indeks
9. Hapus data kontainer permanen (MLL dan BST)
10. Traversal in-order, pre-order, post-order (in-order = urut menaik)
11. Minimum, maksimum, tinggi, jumlah node BST
12. Cari kapal
13. Cek relasi kapal–kontainer, jumlah child, jumlah parent

## Contoh demo

1. Tambah kapal `KP001`, nama `Ocean Star`, negara `Indonesia`, kapasitas `3` TEU.
2. Muat kontainer `50` (20 kaki, elektronik, 10 ton, PT Maju).
3. Muat kontainer `30` (40 kaki, mesin, 20 ton, PT Maju).
4. Coba muat kontainer `70` (20 kaki) → **ditolak**, karena 3/3 TEU sudah terpakai.
5. Cari `30` di BST → status DIMUAT pada KP001.
6. Jalankan menu 10 → key `30, 50` muncul urut menaik.
7. Bongkar `30` → status berubah DIBONGKAR tetapi masih bisa dicari.
8. Lihat statistik, info BST, kemudian hapus data kontainer permanen.

## Struktur berkas

```text
main.cpp        # input, menu interaktif, entry point
mll.h/.cpp      # ADT MLL-00, operasi parent & child
bst.h/.cpp      # ADT BST, insert/search/delete/traversal/statistik pohon
operations.h/.cpp # fungsionalitas khusus dan sinkronisasi MLL-BST
```

## Ketentuan teknis

Program tidak memakai `vector`, `map`, `list`, atau `sort`, tidak memakai global variable, tidak menggunakan `break`/`return` dalam perulangan, dan setiap subprogram utama memiliki catatan I.S./F.S. di file header / kode.

## Anggota kelompok

- **Nama kelompok:** Bocchi the Coder! (sesuaikan jika berbeda)
- **Anggota:** (isi nama & NIM sendiri)

## Catatan pengembangan

Ini versi awal yang dapat dikembangkan dan diuji lebih lanjut sebelum presentasi. Data hanya berada di memori saat program berjalan. Program tidak melakukan input tanggal, database, maupun penyimpanan permanen. Silakan lakukan pengujian manual dan review kode bersama asisten praktikum.
