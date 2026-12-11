# plants_vs_zombie
# PvZ Lane Defense

Replikasi mekanik **Zombie Wave dan Lane Defense** dari game *Plants vs. Zombies* dalam bentuk aplikasi console C++. Dibuat untuk Tugas Besar Struktur Data, Semester Ganjil 2026/2027, Telkom University.

## Deskripsi Proyek

Pemain mempertahankan rumah dari tiga wave zombie. Zombie muncul bertahap di tiga lane dan bergerak menuju rumah. Pemain menanam plant pada petak untuk menembak zombie. Zombie yang terhalang plant akan menyerang plant tersebut. Permainan berbasis giliran dan ditampilkan dalam teks.

Fitur grafis, animasi, audio, database, sistem ekonomi, dan fitur asli PvZ yang tidak berkaitan dengan mekanik wave dan lane defense tidak diimplementasikan.

## Fitur

1. **Tanam plant**: Peashooter atau Repeater pada lane 1-3, petak 2-5.
2. **Hapus plant**: dari petak yang berisi plant.
3. **Lihat board dan graph**: tampilan petak, plant (beserta HP), zombie, serta jalur Movement tiap lane.
4. **Mulai wave berikutnya**: tiga zombie wave dimasukkan ke Queue.
5. **Jalankan satu giliran**: spawn zombie, serangan plant, penghapusan zombie kalah, pergerakan atau serangan zombie, lalu pengecekan status.
6. **Lihat status**: HP rumah, nomor wave, jumlah zombie dalam Queue, dan zombie aktif.
7. **Kondisi menang/kalah**: kalah jika HP rumah 0 (diprioritaskan), menang jika wave 3 selesai.

## Aturan Permainan

| Komponen | Nilai |
|---|---|
| Board | 3 lane x 5 petak, 1 node rumah bersama |
| HP rumah | 3 |
| Petak 1 | tempat spawn zombie (tidak bisa ditanami) |
| Peashooter | damage 1, HP 2, jangkauan 2 petak |
| Repeater | damage 2, HP 2, jangkauan 4 |
| Zombie Normal | HP 3, damage 1 |
| Zombie Tank | HP 5, damage 1 (lebih tahan; bergerak satu petak per giliran seperti Normal) |
| Wave 1 | Normal, Normal, Normal |
| Wave 2 | Normal, Normal, Tank |
| Wave 3 | Normal, Tank, Tank |

Satu wave terdiri atas tiga zombie, satu per lane (lane 1, 2, 3). Satu zombie keluar dari Queue per giliran.

## Struktur Data

- **Queue (linked list, linear)**: menyimpan zombie yang belum muncul dengan prinsip FIFO. Operasi: `createQueue`, `isEmpty`, `size`, `enqueue`, `dequeue`, `front`, `clearQueue`.
- **Graph (multi list / adjacency list, nonlinear)**: node adalah 15 petak dan 1 rumah (ID 16); edge berarah berjenis `Movement` (petak ke petak berikutnya, petak 5 ke rumah) dan `AttackRange` (petak ke petak di sisi spawn, maksimal 4 petak). Total 15 edge Movement dan 30 edge AttackRange. Operasi: `addNode`, `findNode`, `addEdge`, `getMovementNeighbor`, `hasAttackRangeEdge`, `traverseLane`, `displayGraph`, `clearGraph`.
- **Array tetap**: zombie aktif di board (`Zombie[9]`, di praktiknya maksimal 3 aktif bersamaan).

Rumus ID petak: `1 + (lane - 1) * 5 + (column - 1)`.

## Struktur File

| File | Isi |
|---|---|
| `entity.h` & `entity.cpp` | Konstanta global, enum, struct entitas (`Zombie`, `Plant`, `Cell`), dan konstruktor data |
| `queue.h` & `queue.cpp` | ADT Queue (linked list) untuk antrean kemunculan zombie per wave |
| `graph.h` & `graph.cpp` | ADT Graph (multi-list) untuk peta petak, edge `Movement`, dan edge `AttackRange` |
| `pvz.h` & `pvz.cpp` | Header utama, state permainan (`GameManager`), serta logika turn dan wave |
| `main.cpp` | Antarmuka menu console dan fungsi utama (`main`) |

## Cara Menjalankan

Membutuhkan compiler C++ yang mendukung C++11 atau lebih baru (misalnya g++ atau MinGW).

```bash
git clone [https://github.com/salmatugas/plants_vs_zombie.git](https://github.com/salmatugas/plants_vs_zombie.git)
cd plants_vs_zombie
g++ -std=c++11 main.cpp entity.cpp queue.cpp graph.cpp pvz.cpp -o pvz
./pvz          # Windows: pvz.exe


## Contoh Penggunaan

```
=== PVZ LANE DEFENSE ===
1. Tanam plant
2. Hapus plant
3. Lihat board dan graph
4. Mulai wave berikutnya
5. Jalankan satu giliran
6. Lihat status
0. Keluar
Pilihan: 1
Jenis plant: 1=Peashooter, 2=Repeater
Pilih jenis: 1
Masukkan lane (1-3): 1
Masukkan petak (2-5): 2
[Berhasil] Peashooter ditanam di lane 1, petak 2.
```

Alur singkat: tanam beberapa plant (menu 1), mulai wave (menu 4), lalu jalankan giliran berulang kali (menu 5) sampai wave selesai. Ulangi untuk wave 2 dan 3.


## Anggota Kelompok

| Nama | NIM |
|---|---|
| Alfarizi Zalvian | 103052500091 |
| Farieza Sava Kosasih | 103052500061 |
| Salma Nail Rasyidah | 103052500045 |

Kelas BS1DS-49-REG-01 | Mata Kuliah CDK2AAB4 Struktur Data | Dosen: Ida Bagus Indrabudhi Kusuma | Asisten: Sandres Parulian Sitorus
