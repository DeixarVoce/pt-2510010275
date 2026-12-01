# P11 Perancangan Top-Down dan Penyempurnaan Bertahap

Folder kode Pertemuan 11 Pemrograman Terstruktur. Studi kasus yang digunakan adalah **Sistem Kasir Toko Roti**, yaitu program sederhana untuk membantu kasir mengelola produk, stok, transaksi penjualan, serta laporan dan riwayat pembelian.

Program dirancang menggunakan metode Top-Down dan dikembangkan secara bertahap, mulai dari kerangka awal hingga seluruh fungsi selesai dirinci dan diuji.

## Isi

| Berkas | Kegunaan |
|---|---|
| `rancangan.md` | Berisi rancangan program: masalah dan pengguna, data, diagram hierarki, tabel fungsi, rencana tahapan, dan rencana pengujian |
| `toko_roti_tahap1.cpp` | Kerangka awal program dengan `main()` lengkap dan fungsi-fungsi yang masih berupa stub |
| `toko_roti.cpp` | Program final Sistem Kasir Toko Roti dengan seluruh fungsi yang sudah dirinci |
| `README.md` | Penjelasan proyek dan deklarasi penggunaan AI |

Program menggunakan array dengan kapasitas tetap. Terdapat maksimal 10 jenis produk, 50 transaksi, dan 10 item pembelian dalam satu transaksi. Data hanya tersimpan selama program berjalan dan kembali ke data awal setelah aplikasi ditutup.

## Cara Menjalankan Program

Kompilasi menggunakan perintah:

```bash
g++ -std=c++20 -Wall -Wextra -Wpedantic -g toko_roti.cpp -o toko_roti
```

Jalankan program:

```bash
./toko_roti
```

## Yang Dikumpulkan Mahasiswa

Folder `p11` di repository `pt-NPM` berisi `rancangan.md` dan satu berkas `.cpp` program studi kasus, yaitu `toko_roti.cpp`. Berkas `toko_roti_tahap1.cpp` disimpan sebagai dokumentasi kerangka awal pengerjaan.

Lihat Modul Pertemuan 11 bagian E.

## Deklarasi AI

### Alat AI yang Digunakan

ChatGPT.

### Untuk Apa AI Digunakan

AI digunakan sebagai alat bantu untuk:
- Menjelaskan pesan error dan warning saat proses kompilasi.
- Memeriksa logika fungsi yang telah ditulis.
- Membantu memahami penggunaan array, parameter, konstanta, dan tipe data.
- Membandingkan pilihan tipe data, seperti `int` dan `long long`.
- Memberikan masukan untuk memperjelas tampilan menu, pesan program, dan dokumentasi.

### Prompt yang Digunakan

- "Jelaskan penyebab error yang muncul saat saya melakukan compile."
- "Periksa fungsi yang saya tulis dan jelaskan apakah logikanya sudah benar."
- "Apa perbedaan penggunaan `int` dan `long long` untuk menghitung pendapatan?"
- "Berikan masukan agar tampilan menu dan struk lebih mudah dipahami."

### Umpan Balik AI

Saran dari AI diperiksa kembali dengan materi praktikum dan kode program. Program dikompilasi menggunakan `-Wall`, `-Wextra`, dan `-Wpedantic`, kemudian diuji melalui beberapa skenario untuk memastikan fungsi program berjalan sesuai harapan.

Saya menentukan studi kasus, menyusun rancangan, menulis fungsi, dan melakukan pengujian program. AI digunakan sebagai alat bantu dalam proses memahami dan memeriksa hasil pengerjaan.