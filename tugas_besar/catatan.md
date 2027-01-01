# Catatan Singkat Tugas Besar: Rental Kendaraan

Nama / NPM: ⁠angga kurniawan / 2510010218
Tema: Rental Kendaraan
Berkas: `rental_kendaraan.cpp`, `kendaraan.txt` (belum dibuat, Pertemuan 16)
Tautan GitHub (folder tugas_besar): https://github.com/aanggakurniawan955-web/pt-2510010218/tugas_besar
Tautan video demo (YouTube, tidak publik): ...
Nomor kartu tantangan: 7

## 1. Apa yang dikerjakan program

Pemilik rental kecil sering lupa kendaraan mana yang sedang disewa dan berapa pendapatannya. Program ini dipakai petugas rental untuk mendata kendaraan, menyewakan, menerima pengembalian, dan merekap pendapatan. Menu yang sudah ada: tambah kendaraan, daftar kendaraan, sewa, kembalikan, rekap pendapatan.

## 2. Cara kerja singkat

- Data: `struct Kendaraan` dengan ruang `plat`, `jenis`, `tarif`, `disewa`, `pendapatan`, disimpan di `daftar[MAKS]`, jumlah terpakai `jumlah`.
- Alur: menu berulang sampai pilihan 0. Saat ini data hilang setelah program ditutup karena `muatDaftar` dan `simpanDaftar` masih stub.
- Fungsi inti (Pertemuan 15): `tambahKendaraan`, `daftarKendaraan`, `sewaKendaraan`, `kembalikanKendaraan`, `rekapPendapatan`.
- Fitur tambahan (Pertemuan 16): urutkan kendaraan berdasarkan tarif (belum dikerjakan).

## 3. Yang berubah dari Pertemuan 15 ke Pertemuan 16

Belum ada perubahan.

## 4. Uji yang dilakukan dan hasilnya

| Uji | Masukan | Hasil yang diharapkan | Hasil sebenarnya |
|---|---|---|---|
| Jalan normal | tambah motor tarif 75000, sewa 2 hari | biaya Rp150000 | sesuai |
| Salah tipe | `abc` pada Lama sewa | ditolak, ditanya ulang | sesuai |
| Batas | sewa kendaraan yang sedang disewa | muncul pesan | sesuai |
| Berkas | tutup lalu buka lagi | data masih ada | belum bisa diuji (masih stub) |

## 5. Yang belum selesai atau masih salah

Penyimpanan berkas, fitur tambahan, berkas data berisi minimal 5 catatan, dan video demo.

## 6. Deklarasi penggunaan AI
saya tidak pakai AI