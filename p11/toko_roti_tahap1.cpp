// Pertemuan 11 - Sistem Kasir Toko Roti
// Metode: Perancangan Top-Down dan Penyempurnaan Bertahap
#include <iostream>
#include <iomanip>
#include <cstring>
#include <cstdlib>
using namespace std;

// ---------- Konstanta ----------
const int MAKS_ROTI = 10;                       // kapasitas jenis roti
const int JUMLAH_AWAL = 8;                      // jenis roti saat program mulai
const int MAKS_TRANSAKSI = 50;                  // kapasitas riwayat transaksi
const int MAKS_ITEM = 10;                       // maks baris pembelian per transaksi
const int MAKS_BARIS = MAKS_TRANSAKSI * MAKS_ITEM;  // kapasitas baris riwayat
const int PANJANG_NAMA = 30;

// ---------- Prototipe fungsi ----------
int  bacaAngka(const char pesan[], int minimum, int maksimum);
void bacaNama(const char pesan[], char tujuan[]);
void isiDataAwal(char nama[][PANJANG_NAMA], int harga[], int stok[],
                 int terjual[], int &jumlahRoti);
void tampilDaftarRoti(const char nama[][PANJANG_NAMA], const int harga[],
                      const int stok[], int jumlahRoti);
int  hitungSubtotal(int harga, int jumlah);
int  hitungTotalTerjual(const int terjual[], int jumlahRoti);
int  hitungTotalPendapatan(const int rSubtotal[], int jumlahBaris);
void tambahRoti(char nama[][PANJANG_NAMA], int harga[], int stok[],
                int terjual[], int &jumlahRoti);
void ubahRoti(char nama[][PANJANG_NAMA], int harga[], const int stok[],
              int jumlahRoti);
void tambahStok(const char nama[][PANJANG_NAMA], const int harga[],
                int stok[], int jumlahRoti);
void prosesTransaksi(const char nama[][PANJANG_NAMA], const int harga[],
                     int stok[], int terjual[], int jumlahRoti,
                     int rNomor[], char rNama[][PANJANG_NAMA], int rJumlah[],
                     int rSubtotal[], int &jumlahBaris, int &jumlahTransaksi);
int  catatPembelian(const char nama[][PANJANG_NAMA], const int harga[],
                    int stok[], int terjual[], int indeks, int nomor,
                    int rNomor[], char rNama[][PANJANG_NAMA], int rJumlah[],
                    int rSubtotal[], int &jumlahBaris);
void cetakStruk(int nomor, const char rNama[][PANJANG_NAMA],
                const int rJumlah[], const int rSubtotal[],
                int barisAwal, int barisAkhir, int total);
void tampilRekap(const char nama[][PANJANG_NAMA], const int terjual[],
                 int jumlahRoti, const int rSubtotal[], int jumlahBaris,
                 int jumlahTransaksi);
void tampilRiwayat(const int rNomor[], const char rNama[][PANJANG_NAMA],
                   const int rJumlah[], const int rSubtotal[], int jumlahBaris);

// ---------- main: lengkap sejak Tahap 1, tidak diubah lagi ----------
int main() {
    // Data roti (larik sejajar: indeks sama = roti sama)
    char nama[MAKS_ROTI][PANJANG_NAMA];
    int harga[MAKS_ROTI], stok[MAKS_ROTI], terjual[MAKS_ROTI];
    int jumlahRoti = 0;
    // Riwayat (satu baris = satu jenis roti dalam satu transaksi)
    char rNama[MAKS_BARIS][PANJANG_NAMA];
    int rNomor[MAKS_BARIS], rJumlah[MAKS_BARIS], rSubtotal[MAKS_BARIS];
    int jumlahBaris = 0, jumlahTransaksi = 0;
    int pilihan;

    isiDataAwal(nama, harga, stok, terjual, jumlahRoti);
    do {
        cout << "\n===== KASIR TOKO ROTI =====\n"
             << "1. Lihat daftar roti\n2. Transaksi penjualan\n"
             << "3. Tambah roti baru\n4. Ubah nama/harga roti\n"
             << "5. Tambah stok roti\n6. Rekap penjualan\n"
             << "7. Riwayat transaksi\n0. Keluar\n";
        pilihan = bacaAngka("Pilih menu: ", 0, 7);
        switch (pilihan) {
            case 1: tampilDaftarRoti(nama, harga, stok, jumlahRoti); break;
            case 2: prosesTransaksi(nama, harga, stok, terjual, jumlahRoti,
                                    rNomor, rNama, rJumlah, rSubtotal,
                                    jumlahBaris, jumlahTransaksi); break;
            case 3: tambahRoti(nama, harga, stok, terjual, jumlahRoti); break;
            case 4: ubahRoti(nama, harga, stok, jumlahRoti); break;
            case 5: tambahStok(nama, harga, stok, jumlahRoti); break;
            case 6: tampilRekap(nama, terjual, jumlahRoti, rSubtotal,
                                jumlahBaris, jumlahTransaksi); break;
            case 7: tampilRiwayat(rNomor, rNama, rJumlah, rSubtotal,
                                  jumlahBaris); break;
            case 0: cout << "Terima kasih. Program selesai.\n"; break;
        }
    } while (pilihan != 0);
    return 0;
}

// ---------- STUB (Tahap 1): belum melakukan pekerjaan sebenarnya ----------
// Pembacaan sementara: belum ada validasi rentang (dirinci di Tahap 2).
// Tidak mencetak penanda agar menu tetap bersih.
int bacaAngka(const char pesan[], int minimum, int maksimum) {
    int nilai = 0;
    cout << pesan;
    cin >> nilai;
    return nilai;
}
void bacaNama(const char pesan[], char tujuan[]) {
    cout << "[belum dirinci] bacaNama\n";
    tujuan[0] = '\0';
}
void isiDataAwal(char nama[][PANJANG_NAMA], int harga[], int stok[],
                 int terjual[], int &jumlahRoti) {
    cout << "[belum dirinci] isiDataAwal\n";
}
void tampilDaftarRoti(const char nama[][PANJANG_NAMA], const int harga[],
                      const int stok[], int jumlahRoti) {
    cout << "[belum dirinci] tampilDaftarRoti\n";
}
int hitungSubtotal(int harga, int jumlah) {
    cout << "[belum dirinci] hitungSubtotal\n";
    return 0;
}
int hitungTotalTerjual(const int terjual[], int jumlahRoti) {
    cout << "[belum dirinci] hitungTotalTerjual\n";
    return 0;
}
int hitungTotalPendapatan(const int rSubtotal[], int jumlahBaris) {
    cout << "[belum dirinci] hitungTotalPendapatan\n";
    return 0;
}
void tambahRoti(char nama[][PANJANG_NAMA], int harga[], int stok[],
                int terjual[], int &jumlahRoti) {
    cout << "[belum dirinci] tambahRoti\n";
}
void ubahRoti(char nama[][PANJANG_NAMA], int harga[], const int stok[],
              int jumlahRoti) {
    cout << "[belum dirinci] ubahRoti\n";
}
void tambahStok(const char nama[][PANJANG_NAMA], const int harga[],
                int stok[], int jumlahRoti) {
    cout << "[belum dirinci] tambahStok\n";
}
void prosesTransaksi(const char nama[][PANJANG_NAMA], const int harga[],
                     int stok[], int terjual[], int jumlahRoti,
                     int rNomor[], char rNama[][PANJANG_NAMA], int rJumlah[],
                     int rSubtotal[], int &jumlahBaris, int &jumlahTransaksi) {
    cout << "[belum dirinci] prosesTransaksi\n";
}
int catatPembelian(const char nama[][PANJANG_NAMA], const int harga[],
                    int stok[], int terjual[], int indeks, int nomor,
                    int rNomor[], char rNama[][PANJANG_NAMA], int rJumlah[],
                    int rSubtotal[], int &jumlahBaris) {
    cout << "[belum dirinci] catatPembelian\n";
    return 0;
}
void cetakStruk(int nomor, const char rNama[][PANJANG_NAMA],
                const int rJumlah[], const int rSubtotal[],
                int barisAwal, int barisAkhir, int total) {
    cout << "[belum dirinci] cetakStruk\n";
}
void tampilRekap(const char nama[][PANJANG_NAMA], const int terjual[],
                 int jumlahRoti, const int rSubtotal[], int jumlahBaris,
                 int jumlahTransaksi) {
    cout << "[belum dirinci] tampilRekap\n";
}
void tampilRiwayat(const int rNomor[], const char rNama[][PANJANG_NAMA],
                   const int rJumlah[], const int rSubtotal[], int jumlahBaris) {
    cout << "[belum dirinci] tampilRiwayat\n";
}