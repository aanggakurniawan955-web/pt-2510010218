# Rancangan Top-Down: Rental Kendaraan

Nama / NPM: ... / ...
Tema: Rental Kendaraan

## 1. Masalah dan pengguna

Pemilik rental kecil sering lupa kendaraan mana yang sedang disewa dan berapa pendapatannya. Program ini dipakai petugas rental untuk mendata kendaraan, menyewakan, menerima pengembalian, dan merekap pendapatan. Program selesai jika menu utama berjalan dan (Pertemuan 16) data tersimpan di berkas.

## 2. Data yang disimpan

Satu `struct Kendaraan` per catatan, disimpan dalam larik `daftar[MAKS]` (MAKS = 100) dengan `jumlah` terpakai.

| Ruang struct | Tipe | Isi | Berubah selama program? |
|---|---|---|---|
| `plat` | `string` | nomor plat tanpa spasi, unik | tidak |
| `jenis` | `string` | jenis kendaraan | tidak |
| `tarif` | `int` | tarif per hari (Rp) | tidak |
| `disewa` | `bool` | status sedang disewa | ya |
| `pendapatan` | `long long` | total uang sewa kendaraan ini | ya |

Format satu baris di `kendaraan.txt` (ruang berspasi paling akhir): `plat tarif disewa pendapatan jenis`
Contoh: `DA1234AB 75000 0 150000 Motor Matic`

## 3. Bagan hierarki

```
main
 |- bacaBulat            (pembantu, dipakai menu dan fungsi input)
 |- tambahKendaraan
 |    |- cariPlat
 |    |- bacaBulat
 |    |- bacaTeks
 |    |- bacaKata
 |    |    |- bacaTeks
 |- daftarKendaraan
 |- sewaKendaraan
 |    |- cariPlat
 |    |- bacaBulat
 |    |- bacaKata
 |    |    |- bacaTeks
 |- kembalikanKendaraan
 |    |- cariPlat
 |    |- bacaKata
 |    |    |- bacaTeks
 |- rekapPendapatan
 |- muatDaftar           (Pertemuan 16)
 |- simpanDaftar         (Pertemuan 16)
```

## 4. Tabel fungsi

| Fungsi | Tugas | Parameter (const?) | Mengembalikan | Tahap |
|---|---|---|---|---|
| `main` | Menu berulang; tiap pilihan memanggil satu fungsi | - | `int` (0) | 1 |
| `bacaBulat` | Membaca bilangan bulat dalam rentang sampai sah | nilai | `int` | 1 |
| `bacaTeks` | Membaca teks yang tidak kosong | nilai | `string` | 2 |
| `bacaKata` | Membaca teks tanpa spasi | nilai | `string` | 2 |
| `cariPlat` | Mencari indeks kendaraan berdasarkan plat, -1 bila tidak ada | `const` larik | `int` | 2 |
| `tambahKendaraan` | Menambah kendaraan baru | larik, `jumlah` referensi | `void` | 2 |
| `daftarKendaraan` | Menampilkan semua kendaraan dan statusnya | `const` larik | `void` | 2 |
| `sewaKendaraan` | Menyewakan kendaraan dan menghitung biaya | larik (diubah) | `void` | 2 |
| `kembalikanKendaraan` | Menandai kendaraan sudah kembali | larik (diubah) | `void` | 2 |
| `rekapPendapatan` | Menjumlahkan pendapatan semua kendaraan | `const` larik | `void` | 2 |
| `muatDaftar` | Memuat data dari berkas | larik (diubah) | `int` | 3 |
| `simpanDaftar` | Menyimpan data ke berkas | `const` larik | `bool` | 3 |

## 5. Rencana tahap

1. Tahap 1 (Pertemuan 15, kerangka): `main` bermenu lengkap, semua fungsi stub.
2. Tahap 2 (Pertemuan 15, fitur inti): `tambahKendaraan`, `daftarKendaraan`, `sewaKendaraan`, `kembalikanKendaraan`, `rekapPendapatan` beserta fungsi pembantunya.
3. Tahap 3 (Pertemuan 16): `muatDaftar`, `simpanDaftar`, dan fitur tambahan: urutkan kendaraan berdasarkan tarif (ditambahkan ke bagan dan tabel saat dikerjakan).

## 6. Uji yang direncanakan

- Jalan normal: tambah motor tarif 75000, sewa 2 hari: biaya Rp150000.
- Masukan salah tipe: ketik `abc` pada Lama sewa: ditolak dan ditanya ulang.
- Batas: sewa kendaraan yang sedang disewa atau daftar kosong: muncul pesan; data ke-101 ditolak karena larik penuh.
- Berkas (Pertemuan 16): tutup program lalu buka lagi, data masih ada.
