#include <iostream>
#include <iomanip>
#include <cstring>
#include <cstdlib>
using namespace std;

// ---------- Konstanta program ----------
const int MAKS_ROTI = 10;                          // jumlah maksimal produk
const int JUMLAH_AWAL = 8;                         // jumlah produk awal
const int MAKS_TRANSAKSI = 50;                     // jumlah transaksi maksimal
const int MAKS_ITEM = 10;                          // item maksimal per transaksi
const int MAKS_BARIS = MAKS_TRANSAKSI * MAKS_ITEM; // kapasitas seluruh riwayat
const int PANJANG_NAMA = 30;                       // panjang maksimal nama produk
const int MAKS_STOK = 999;                         // stok maksimal per produk
const int MAKS_HARGA = 100000;                     // harga maksimal produk

// ---------- Prototipe fungsi ----------
int bacaAngka(const char pesan[], int minimum, int maksimum);
void bacaNama(const char pesan[], char tujuan[]);
void isiDataAwal(char nama[][PANJANG_NAMA], int harga[], int stok[],
                 int terjual[], int &jumlahRoti);
void tampilDaftarRoti(const char nama[][PANJANG_NAMA], const int harga[],
                      const int stok[], int jumlahRoti);
int  hitungSubtotal(int harga, int jumlah);
int  hitungTotalTerjual(const int terjual[], int jumlahRoti);
long long hitungTotalPendapatan(const int rSubtotal[], int jumlahBaris);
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

// ---------- Program utama ----------
int main() {
    // Data produk disimpan dalam array sejajar dengan indeks yang sama.
    char nama[MAKS_ROTI][PANJANG_NAMA];
    int harga[MAKS_ROTI], stok[MAKS_ROTI], terjual[MAKS_ROTI];
    int jumlahRoti = 0;
    // Satu baris riwayat mewakili satu jenis produk dalam sebuah transaksi.
    char rNama[MAKS_BARIS][PANJANG_NAMA];
    int rNomor[MAKS_BARIS], rJumlah[MAKS_BARIS], rSubtotal[MAKS_BARIS];
    int jumlahBaris = 0, jumlahTransaksi = 0;
    int pilihan;

    isiDataAwal(nama, harga, stok, terjual, jumlahRoti);
    do {
        cout << "\n==================================================\n"
             << "                    TOKO ROTI\n"
             << "                  SISTEM KASIR\n"
             << "==================================================\n"
             << "1. Lihat Katalog Produk\n"
             << "2. Mulai Transaksi Penjualan\n"
             << "3. Tambah Produk Baru\n"
             << "4. Ubah Data Produk\n"
             << "5. Tambah Stok Produk\n"
             << "6. Laporan Penjualan\n"
             << "7. Riwayat Transaksi\n"
             << "0. Keluar dari Aplikasi\n"
             << "--------------------------------------------------\n";
        pilihan = bacaAngka("Pilih menu (0-7): ", 0, 7);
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
            case 0: cout << "Terima kasih. Aplikasi kasir ditutup.\n"; break;
        }
    } while (pilihan != 0);
    return 0;
}

// ---------- Fungsi untuk membaca dan memvalidasi masukan ----------
int bacaAngka(const char pesan[], int minimum, int maksimum) {
    int nilai;
    while (true) {
        cout << pesan;
        if (cin >> nilai && nilai >= minimum && nilai <= maksimum
            && cin.peek() == '\n') {
            cin.ignore(10000, '\n');       // Membersihkan sisa karakter sampai akhir baris.
            return nilai;
        }
        if (cin.eof()) {                    // input habis (Ctrl+D): hentikan
            cout << "\nMasukan berakhir. Aplikasi akan ditutup.\n";
            exit(0);
        }
        cin.clear();                        // Mengembalikan kondisi input agar bisa digunakan kembali.
        cin.ignore(10000, '\n');           // Membuang masukan yang tidak valid.
        cout << "Masukan tidak valid. Silakan masukkan angka antara " << minimum
             << " dan " << maksimum << ".\n";
    }
}

void bacaNama(const char pesan[], char tujuan[]) {
    bool kosong;
    do {
        cout << pesan;
        cin.getline(tujuan, PANJANG_NAMA);
        if (cin.eof() && tujuan[0] == '\0') {   // Menutup aplikasi ketika tidak ada masukan lagi.
            cout << "\nMasukan berakhir. Aplikasi akan ditutup.\n";
            exit(0);
        }
        if (cin.fail()) {                   // Menangani nama yang melebihi kapasitas array.
            cin.clear();
            cin.ignore(10000, '\n');
            tujuan[0] = '\0';
        }
        kosong = true;                      // Memeriksa apakah nama hanya berisi spasi atau tab.
        for (int i = 0; tujuan[i] != '\0'; i++)
            if (tujuan[i] != ' ' && tujuan[i] != '\t')
                kosong = false;
        if (kosong)
            cout << "Nama produk tidak boleh kosong dan maksimal "
                 << PANJANG_NAMA - 1 << " karakter.\n";
    } while (kosong);
}

void isiDataAwal(char nama[][PANJANG_NAMA], int harga[], int stok[],
                 int terjual[], int &jumlahRoti) {
    const char namaAwal[JUMLAH_AWAL][PANJANG_NAMA] = {
        "Roti Tawar", "Roti Cokelat", "Roti Keju", "Roti Sosis",
        "Roti Pisang", "Donat Gula", "Croissant", "Roti Abon"};
    const int hargaAwal[JUMLAH_AWAL] = {15000, 6000, 7000, 8000,
                                        6000, 4000, 12000, 9000};
    const int stokAwal[JUMLAH_AWAL] = {20, 25, 25, 20, 15, 30, 10, 15};

    for (int i = 0; i < JUMLAH_AWAL; i++) {
        strcpy(nama[i], namaAwal[i]);
        harga[i] = hargaAwal[i];
        stok[i] = stokAwal[i];
        terjual[i] = 0;
    }
    jumlahRoti = JUMLAH_AWAL;
}

void tampilDaftarRoti(const char nama[][PANJANG_NAMA], const int harga[],
                      const int stok[], int jumlahRoti) {
    cout << "\n====================== KATALOG PRODUK ======================\n"
         << left << setw(4) << "No" << setw(PANJANG_NAMA) << "Nama Produk"
         << setw(14) << "Harga (Rp)" << "Stok Tersedia\n";
    for (int i = 0; i < jumlahRoti; i++)
        cout << left << setw(4) << i + 1 << setw(PANJANG_NAMA) << nama[i]
             << setw(14) << harga[i] << stok[i] << "\n";
}

int hitungSubtotal(int harga, int jumlah) {
    return harga * jumlah;
}

int hitungTotalTerjual(const int terjual[], int jumlahRoti) {
    int total = 0;
    for (int i = 0; i < jumlahRoti; i++)
        total += terjual[i];
    return total;
}
// long long: penjumlahan banyak transaksi bisa melebihi batas int.
long long hitungTotalPendapatan(const int rSubtotal[], int jumlahBaris) {
    long long total = 0;
    for (int b = 0; b < jumlahBaris; b++)
        total += rSubtotal[b];
    return total;
}

void tambahRoti(char nama[][PANJANG_NAMA], int harga[], int stok[],
                int terjual[], int &jumlahRoti) {
    if (jumlahRoti >= MAKS_ROTI) {
        cout << "Katalog sudah mencapai kapasitas maksimal (" << MAKS_ROTI
             << " produk).\n";
        return;
    }
    cout << "\n--- TAMBAH PRODUK BARU ---\n";
    bacaNama("Nama produk: ", nama[jumlahRoti]);
    harga[jumlahRoti] = bacaAngka("Harga jual (Rp): ", 1, MAKS_HARGA);
    stok[jumlahRoti] = bacaAngka("Jumlah stok awal: ", 0, MAKS_STOK);
    terjual[jumlahRoti] = 0;
    jumlahRoti++;
    cout << "Produk berhasil ditambahkan ke katalog.\n";
}
void ubahRoti(char nama[][PANJANG_NAMA], int harga[], const int stok[],
              int jumlahRoti) {
    tampilDaftarRoti(nama, harga, stok, jumlahRoti);
    cout << "\n--- UBAH DATA PRODUK ---\n";
    int no = bacaAngka("Nomor produk yang ingin diubah (0 = batal): ", 0, jumlahRoti);
    if (no == 0) return;
    int i = no - 1;
    bacaNama("Nama produk baru: ", nama[i]);
    harga[i] = bacaAngka("Harga jual baru (Rp): ", 1, MAKS_HARGA);
    cout << "Data produk berhasil diperbarui.\n";
}

void tambahStok(const char nama[][PANJANG_NAMA], const int harga[],
                int stok[], int jumlahRoti) {
    tampilDaftarRoti(nama, harga, stok, jumlahRoti);
    cout << "\n--- TAMBAH STOK PRODUK ---\n";
    int no = bacaAngka("Nomor produk yang akan ditambah stoknya (0 = batal): ",
                       0, jumlahRoti);
    if (no == 0) return;
    int i = no - 1;
    int ruang = MAKS_STOK - stok[i];
    if (ruang <= 0) {
        cout << "Stok " << nama[i] << " sudah mencapai batas maksimal ("
             << MAKS_STOK << ").\n";
        return;
    }
    stok[i] += bacaAngka("Jumlah stok yang akan ditambahkan: ", 1, ruang);
    cout << "Stok berhasil diperbarui. Stok " << nama[i]
         << " saat ini: " << stok[i] << ".\n";
}

void prosesTransaksi(const char nama[][PANJANG_NAMA], const int harga[],
                     int stok[], int terjual[], int jumlahRoti,
                     int rNomor[], char rNama[][PANJANG_NAMA], int rJumlah[],
                     int rSubtotal[], int &jumlahBaris, int &jumlahTransaksi) {
    if (jumlahTransaksi >= MAKS_TRANSAKSI) {
        cout << "Kapasitas transaksi sudah tercapai (maksimal "
             << MAKS_TRANSAKSI << " transaksi).\n";
        return;
    }
    int nomorBaru = jumlahTransaksi + 1;
    int barisAwal = jumlahBaris;        // Menyimpan posisi awal item untuk transaksi ini.
    int total = 0;

    cout << "\n================ TRANSAKSI PENJUALAN #"
         << nomorBaru << " ================\n";
    tampilDaftarRoti(nama, harga, stok, jumlahRoti);
    while (jumlahBaris - barisAwal < MAKS_ITEM) {
        int no = bacaAngka("\nPilih nomor produk (0 = selesaikan transaksi): ",
                           0, jumlahRoti);
        if (no == 0) break;
        total += catatPembelian(nama, harga, stok, terjual, no - 1, nomorBaru,
                                rNomor, rNama, rJumlah, rSubtotal, jumlahBaris);
    }
    if (jumlahBaris == barisAwal) {
        cout << "Transaksi tidak disimpan karena belum ada produk yang dipilih.\n";
        return;
    }
    if (jumlahBaris - barisAwal == MAKS_ITEM)
        cout << "Batas maksimal " << MAKS_ITEM
             << " item dalam satu transaksi telah tercapai.\n";
    jumlahTransaksi++;
    cetakStruk(nomorBaru, rNama, rJumlah, rSubtotal, barisAwal, jumlahBaris, total);
}

int catatPembelian(const char nama[][PANJANG_NAMA], const int harga[],
                    int stok[], int terjual[], int indeks, int nomor,
                    int rNomor[], char rNama[][PANJANG_NAMA], int rJumlah[],
                    int rSubtotal[], int &jumlahBaris) {
    if (jumlahBaris >= MAKS_BARIS) {
        cout << "Kapasitas riwayat penjualan sudah penuh (maksimal "
             << MAKS_BARIS << " item).\n";
        return 0;
    }
    if (stok[indeks] <= 0) {
        cout << "Maaf, stok " << nama[indeks] << " sedang habis.\n";
        return 0;
    }
    int jumlah = bacaAngka("Jumlah yang dibeli: ", 1, stok[indeks]);
    int subtotal = hitungSubtotal(harga[indeks], jumlah);

    rNomor[jumlahBaris] = nomor;
    strcpy(rNama[jumlahBaris], nama[indeks]);
    rJumlah[jumlahBaris] = jumlah;
    rSubtotal[jumlahBaris] = subtotal;
    stok[indeks] -= jumlah;
    terjual[indeks] += jumlah;
    jumlahBaris++;
    cout << "Produk ditambahkan: " << jumlah << " x " << nama[indeks]
         << " | Subtotal: Rp " << subtotal << "\n";
    return subtotal;
}

void cetakStruk(int nomor, const char rNama[][PANJANG_NAMA],
                const int rJumlah[], const int rSubtotal[],
                int barisAwal, int barisAkhir, int total) {
    cout << "\n==========================================================\n"
         << "                         TOKO ROTI\n"
         << "                     STRUK PEMBELIAN\n"
         << "==========================================================\n"
         << "Nomor Transaksi : " << nomor << "\n"
         << "----------------------------------------------------------\n"
         << left << setw(PANJANG_NAMA) << "Nama Produk" << setw(8) << "Jumlah"
         << "Subtotal (Rp)\n"
         << "----------------------------------------------------------\n";
    for (int b = barisAwal; b < barisAkhir; b++)
        cout << left << setw(PANJANG_NAMA) << rNama[b] << setw(8) << rJumlah[b]
             << rSubtotal[b] << "\n";
    cout << "----------------------------------------------------------\n"
         << "TOTAL PEMBAYARAN: Rp " << total << "\n"
         << "==========================================================\n"
         << "          Terima kasih telah berbelanja!\n"
         << "==========================================================\n";
}

void tampilRekap(const char nama[][PANJANG_NAMA], const int terjual[],
                 int jumlahRoti, const int rSubtotal[], int jumlahBaris,
                 int jumlahTransaksi) {
    int totalTerjual = hitungTotalTerjual(terjual, jumlahRoti);
    long long totalPendapatan = hitungTotalPendapatan(rSubtotal, jumlahBaris);

    cout << "\n====================== LAPORAN PENJUALAN ======================\n"
         << left << setw(PANJANG_NAMA) << "Nama Produk" << "Jumlah Terjual\n";
    for (int i = 0; i < jumlahRoti; i++)
        cout << left << setw(PANJANG_NAMA) << nama[i] << terjual[i] << "\n";
    cout << "---------------------------------\n"
         << "Jumlah transaksi     : " << jumlahTransaksi << "\n"
         << "Total produk terjual  : " << totalTerjual << "\n"
         << "Total pendapatan      : Rp " << totalPendapatan << "\n"
         << "===============================================================\n";
}

void tampilRiwayat(const int rNomor[], const char rNama[][PANJANG_NAMA],
                   const int rJumlah[], const int rSubtotal[], int jumlahBaris) {
    cout << "\n======================= RIWAYAT PENJUALAN =======================\n";
    if (jumlahBaris == 0) {
        cout << "Belum ada transaksi yang tercatat.\n";
        return;
    }
    cout << left << setw(10) << "No. Trx" << setw(PANJANG_NAMA) << "Nama Produk"
         << setw(8) << "Jumlah" << "Subtotal (Rp)\n";
    cout << "-----------------------------------------------------------------\n";
    int total = 0;  // Menyimpan total sementara untuk transaksi yang sedang ditampilkan.
    for (int b = 0; b < jumlahBaris; b++) {
        if (b > 0 && rNomor[b] != rNomor[b - 1]) {
            cout << "Total transaksi " << rNomor[b - 1] << ": Rp " << total << "\n";
            cout << "-----------------------------------------------------------------\n";
            total = 0;
        }
        cout << left << setw(10) << rNomor[b] << setw(PANJANG_NAMA) << rNama[b]
             << setw(8) << rJumlah[b] << rSubtotal[b] << "\n";
        total += rSubtotal[b];
    }
    cout << "Total transaksi " << rNomor[jumlahBaris - 1] << ": Rp " << total << "\n"
         << "=================================================================\n";
}