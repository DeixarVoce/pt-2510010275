# Rancangan Top-Down — Sistem Kasir Toko Roti

## 1. Masalah dan Pengguna

**Masalah:** Pencatatan penjualan secara manual membutuhkan waktu dan salah perhitungan. Stok produk dan laporan penjualan juga susah dipantau.

**Tujuan:** Membuat program kasir sederhana untuk membantu mencatat pembelian, menghitung pembayaran, mengelola produk dan stok, melihat laporan dan riwayat penjualan.

**Pengguna:** Kasir toko roti.

**Aktivitas program:**
1. Melihat daftar produk, harga, dan stok.
2. Melakukan transaksi penjualan dan mencetak struk.
3. Menambahkan produk baru.
4. Mengubah nama dan harga produk.
5. Menambahkan stok produk.
6. Melihat laporan penjualan.
7. Melihat riwayat transaksi.
8. Keluar dari program.

## 2. Data

Data produk dan riwayat disimpan pakai larik (array). Array produk menggunakan indeks yang sama untuk menghubungkan nama, harga, stok, dan jumlah terjual.

**Konstanta:**

| Konstanta | Nilai | Kegunaan |
|---|---:|---|
| `MAKS_ROTI` | 10 | Kapasitas produk |
| `JUMLAH_AWAL` | 8 | Jumlah produk awal |
| `MAKS_TRANSAKSI` | 50 | Kapasitas transaksi |
| `MAKS_ITEM` | 10 | Maksimal item per transaksi |
| `MAKS_BARIS` | 500 | Kapasitas seluruh riwayat |
| `PANJANG_NAMA` | 30 | Kapasitas karakter nama |
| `MAKS_STOK` | 999 | Batas stok produk |
| `MAKS_HARGA` | 100000 | Batas harga produk (Rp) |

**Array dan variabel utama:**

| Nama | Kegunaan |
|---|---|
| `nama` | Menyimpan nama produk |
| `harga` | Menyimpan harga produk |
| `stok` | Menyimpan stok tersedia |
| `terjual` | Menyimpan jumlah produk terjual |
| `rNomor` | Menyimpan nomor transaksi |
| `rNama` | Menyimpan nama produk dalam riwayat |
| `rJumlah` | Menyimpan jumlah pembelian |
| `rSubtotal` | Menyimpan subtotal pembelian |
| `jumlahRoti` | Menyimpan jumlah produk terdaftar |
| `jumlahBaris` | Menghitung baris riwayat yang terisi |
| `jumlahTransaksi` | Menghitung transaksi yang berhasil |

Seluruh array dan variabel utama dideklarasikan di dalam `main()` dan dikirim ke fungsi melalui parameter. Program tidak menggunakan variabel global. Data hanya tersimpan selama program berjalan.

## 3. Diagram Hierarki

```text
main()
├── isiDataAwal()
├── bacaAngka()
├── tampilDaftarRoti()
├── tambahRoti()
│   ├── bacaNama()
│   └── bacaAngka()
├── ubahRoti()
│   ├── tampilDaftarRoti()
│   ├── bacaAngka()
│   └── bacaNama()
├── tambahStok()
│   ├── tampilDaftarRoti()
│   └── bacaAngka()
├── prosesTransaksi()
│   ├── tampilDaftarRoti()
│   ├── bacaAngka()
│   ├── catatPembelian()
│   │   ├── bacaAngka()
│   │   └── hitungSubtotal()
│   └── cetakStruk()
├── tampilRekap()
│   ├── hitungTotalTerjual()
│   └── hitungTotalPendapatan()
└── tampilRiwayat()
```

## 4. Tabel Fungsi

| Nama fungsi | Tugas | Nilai kembali |
|---|---|---|
| `main()` | Mengatur menu dan jalannya program | `int` |
| `bacaAngka()` | Membaca dan memvalidasi input angka | `int` |
| `bacaNama()` | Membaca dan memvalidasi nama | `void` |
| `isiDataAwal()` | Mengisi data awal produk | `void` |
| `tampilDaftarRoti()` | Menampilkan katalog produk | `void` |
| `hitungSubtotal()` | Menghitung harga × jumlah | `int` |
| `tambahStok()` | Menambahkan stok produk | `void` |
| `ubahRoti()` | Mengubah nama dan harga produk | `void` |
| `tambahRoti()` | Menambahkan produk baru | `void` |
| `cetakStruk()` | Menampilkan rincian dan total pembayaran | `void` |
| `hitungTotalTerjual()` | Menghitung seluruh produk terjual | `int` |
| `hitungTotalPendapatan()` | Menghitung total pendapatan | `long long` |
| `tampilRekap()` | Menampilkan laporan penjualan | `void` |
| `tampilRiwayat()` | Menampilkan riwayat pembelian | `void` |
| `catatPembelian()` | Mencatat pembelian dan memperbarui stok | `int` |
| `prosesTransaksi()` | Mengatur proses transaksi penjualan | `void` |

Fungsi menggunakan parameter `const` pada array yang hanya dibaca agar datanya tidak berubah secara tidak sengaja.

## 5. Rencana Tahapan

**Tahap 1 — Kerangka program**

Membuat konstanta, prototipe fungsi, menu utama, dan fungsi sementara (stub). Program sudah dapat dijalankan dengan menu berulang.

Commit: `Pertemuan 11: kerangka toko roti`

**Tahap 2 — Fungsi dasar**

Menyelesaikan fungsi input, data awal, tampilan produk, perhitungan subtotal, penambahan stok, perubahan produk, dan penambahan produk.

**Tahap 3 — Transaksi dan laporan**

Menyelesaikan fungsi struk, perhitungan penjualan, laporan, riwayat, pencatatan pembelian, dan proses transaksi.

Setiap fungsi di-compile dan diuji sebelum melanjutkan ke fungsi berikutnya.

Commit: `Pertemuan 11: toko roti selesai`

## 6. Rencana Pengujian

| No. | Skenario | Hasil yang diharapkan |
|---|---|---|
| 1 | Menguji input salah, penambahan produk, perubahan data, dan penambahan stok. | Input tidak valid ditolak, data produk berubah sesuai pilihan, dan kapasitas produk tidak melebihi 10. |
| 2 | Melakukan transaksi kosong dengan langsung memilih 0. | Transaksi dibatalkan, tidak masuk ke riwayat, dan nomor transaksi tidak bertambah. |
| 3 | Membeli 2 Roti Tawar dan 3 Roti Cokelat, kemudian melakukan transaksi kedua dengan 1 Donat Gula. | Struk pertama Rp48.000, struk kedua Rp4.000, dan stok berkurang sesuai pembelian. |
| 4 | Memeriksa laporan, riwayat, dan batas kapasitas transaksi. | Laporan menunjukkan 2 transaksi, 6 produk terjual, dan pendapatan Rp52.000. Riwayat menampilkan seluruh pembelian. Program juga menolak transaksi melebihi batas kapasitas yang ditentukan. |

