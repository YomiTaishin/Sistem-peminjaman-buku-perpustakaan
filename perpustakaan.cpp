
#include <iostream>
using namespace std;

int main()
{

    // DEKLARASI VARIABEL
    const int MAX_BUKU = 50;
    const int MAX_TRANSAKSI = 200;
    const int TARIF_DENDA = 1000;

    // ARRAY 1D DATA BUKU
    char kode[MAX_BUKU * 20];
    char judul[MAX_BUKU * 100];
    char penulis[MAX_BUKU * 60];

    int stok[MAX_BUKU];
    int totalDipinjam[MAX_BUKU] = {};

    // ARRAY 2D RIWAYAT TRANSAKSI
    int riwayatPinjam[MAX_TRANSAKSI][MAX_BUKU] = {};
    int riwayatKembali[MAX_TRANSAKSI][MAX_BUKU] = {};

    // ARRAY 1D DATA PEMINJAM
    char namaPeminjam[MAX_TRANSAKSI * 60];
    long long totalDenda[MAX_TRANSAKSI] = {};

    int jumlahBuku;
    int jumlahTransaksi = 0;
    int pilihan;

    cout << "============================================\n";
    cout << "   SISTEM PENGELOLAAN PEMINJAMAN BUKU\n";
    cout << "            PERPUSTAKAAN KAMPUS\n";
    cout << "============================================\n";

    // INPUT JUMLAH BUKU
    bool validJumlah = false;
    while (!validJumlah)
    {
        cout << "\nMasukkan jumlah jenis buku (minimal 10): ";

        if (cin >> jumlahBuku)
        {
            if (jumlahBuku >= 10 && jumlahBuku <= MAX_BUKU)
            {
                cin.ignore(1000, '\n');
                validJumlah = true;
            }
            else
            {
                cout << "Masukkan angka 10 sampai 50!\n";
            }
        }
        else
        {
            cin.clear();
            cout << "Input harus berupa angka!\n";
        }
        if (!validJumlah)
        {
            cin.ignore(1000, '\n');
        }
    }
    // INPUT DATA BUKU
    for (int i = 0; i < jumlahBuku; i++)
    {
        bool kodeSama;
        cout << "\n====================================\n";
        cout << "          INPUT DATA BUKU\n";
        cout << "====================================\n";
        cout << "Data buku ke-" << i + 1 << endl;
        do
        {
            cout << "Kode Buku  : ";
            cin.getline(&kode[i * 20], 20);
            // MENGUBAH KODE MENJADI HURUF BESAR
            for (int j = 0; kode[i * 20 + j] != '\0'; j++)
            {

                if (kode[i * 20 + j] >= 'a' &&
                    kode[i * 20 + j] <= 'z')
                {
                    kode[i * 20 + j] -= 32;
                }
            }
            kodeSama = false;
            if (kode[i * 20] == '\0')
            {
                cout << "Kode tidak boleh kosong!\n";
                kodeSama = true;
            }
            // MEMERIKSA KODE GANDA
            for (int j = 0; j < i; j++)
            {
                int k = 0;
                while (k < 20 &&
                       kode[i * 20 + k] == kode[j * 20 + k] &&
                       kode[i * 20 + k] != '\0')
                {
                    k++;
                }
                if (k < 20 &&
                    kode[i * 20 + k] == '\0' &&
                    kode[j * 20 + k] == '\0')
                {
                    cout << "Kode sudah digunakan!\n";
                    kodeSama = true;
                }
            }
        } while (kodeSama);
        do
        {
            cout << "Judul Buku : ";
            cin.getline(&judul[i * 100], 100);

            if (judul[i * 100] == '\0')
            {
                cout << "Judul tidak boleh kosong!\n";
            }
        } while (judul[i * 100] == '\0');
        do
        {
            cout << "Penulis    : ";
            cin.getline(&penulis[i * 60], 60);

            if (penulis[i * 60] == '\0')
            {
                cout << "Penulis tidak boleh kosong!\n";
            }

        } while (penulis[i * 60] == '\0');
        bool validStok = false;
        while (!validStok)
        {
            cout << "Jumlah Stok: ";

            if (cin >> stok[i])
            {
                if (stok[i] >= 0)
                {
                    cin.ignore(1000, '\n');
                    validStok = true;
                }
                else
                {
                    cout << "Stok tidak boleh negatif!\n";
                }
            }
            else
            {
                cin.clear();
                cout << "Masukkan angka yang benar!\n";
            }
            if (!validStok)
            {
                cin.ignore(1000, '\n');
            }
        }
    }
    cout << "\nSemua data buku berhasil disimpan!\n";
    // MENU UTAMA
    do
    {
        cout << "\n============================================\n";
        cout << "             MENU PERPUSTAKAAN\n";
        cout << "============================================\n";
        cout << "1. Tampilkan Daftar Buku\n";
        cout << "2. Peminjaman Buku\n";
        cout << "3. Pengembalian Buku\n";
        cout << "4. Laporan Transaksi\n";
        cout << "5. Jumlah Buku yang Dipinjam\n";
        cout << "6. Buku Paling Populer\n";
        cout << "0. Keluar Program\n";
        cout << "============================================\n";
        // VALIDASI MENU
        bool validMenu = false;
        while (!validMenu)
        {
            cout << "Pilih Menu: ";
            if (cin >> pilihan)
            {
                if (pilihan >= 0 && pilihan <= 6)
                {
                    cin.ignore(1000, '\n');
                    validMenu = true;
                }
                else
                {
                    cout << "Pilihan menu tidak tersedia!\n";
                }
            }
            else
            {
                cin.clear();
                cout << "Masukkan angka!\n";
            }
            if (!validMenu)
            {
                cin.ignore(1000, '\n');
            }
        }
        // MENU 1: MENAMPILKAN DAFTAR BUKU
        if (pilihan == 1)
        {
            cout << "\n========== DAFTAR BUKU ==========\n";
            for (int i = 0; i < jumlahBuku; i++)
            {
                cout << "\nKode Buku      : " << &kode[i * 20];
                cout << "\nJudul Buku     : " << &judul[i * 100];
                cout << "\nPenulis        : " << &penulis[i * 60];
                cout << "\nStok Tersedia  : " << stok[i];
                cout << "\nTotal Dipinjam : " << totalDipinjam[i];
                cout << "\n------------------------------------\n";
            }
        }
        // MENU 2: PEMINJAMAN BUKU
        else if (pilihan == 2)
        {
            if (jumlahTransaksi >= MAX_TRANSAKSI)
            {
                cout << "\nKapasitas transaksi sudah penuh!\n";
            }
            else
            {
                cout << "\n========== PEMINJAMAN BUKU ==========\n";
                for (int i = 0; i < jumlahBuku; i++)
                {
                    cout << i + 1 << ". "
                         << &kode[i * 20] << " - "
                         << &judul[i * 100]
                         << " | Stok: " << stok[i] << endl;
                }
                do
                {
                    cout << "\nNama Peminjam: ";
                    cin.getline(&namaPeminjam[jumlahTransaksi * 60], 60);
                    if (namaPeminjam[jumlahTransaksi * 60] == '\0')
                    {
                        cout << "Nama tidak boleh kosong!\n";
                    }
                } while (namaPeminjam[jumlahTransaksi * 60] == '\0');
                int jumlahJenis;
                bool validJenis = false;
                while (!validJenis)
                {
                    cout << "Jumlah jenis buku yang dipinjam: ";
                    if (cin >> jumlahJenis)
                    {
                        if (jumlahJenis >= 1 &&
                            jumlahJenis <= jumlahBuku)
                        {
                            cin.ignore(1000, '\n');
                            validJenis = true;
                        }
                        else
                        {
                            cout << "Jumlah jenis buku tidak valid!\n";
                        }
                    }
                    else
                    {
                        cin.clear();
                        cout << "Masukkan angka!\n";
                    }
                    if (!validJenis)
                    {
                        cin.ignore(1000, '\n');
                    }
                }
                bool berhasil = false;
                for (int i = 0; i < jumlahJenis; i++)
                {
                    char cariKode[20];
                    int indeksBuku = -1;
                    cout << "\nBuku ke-" << i + 1 << endl;
                    cout << "Masukkan Kode Buku: ";
                    cin.getline(cariKode, 20);
                    // MENGUBAH KODE MENJADI HURUF BESAR
                    for (int j = 0; cariKode[j] != '\0'; j++)
                    {
                        if (cariKode[j] >= 'a' &&
                            cariKode[j] <= 'z')
                        {
                            cariKode[j] -= 32;
                        }
                    }
                    // MENCARI KODE BUKU
                    for (int j = 0;
                         j < jumlahBuku && indeksBuku == -1;
                         j++)
                    {
                        int k = 0;
                        while (k < 20 &&
                               kode[j * 20 + k] == cariKode[k] &&
                               kode[j * 20 + k] != '\0')
                        {
                            k++;
                        }
                        if (k < 20 &&
                            kode[j * 20 + k] == '\0' &&
                            cariKode[k] == '\0')
                        {
                            indeksBuku = j;
                        }
                    }
                    if (indeksBuku == -1)
                    {
                        cout << "Kode buku tidak ditemukan!\n";
                    }
                    else if (stok[indeksBuku] <= 0)
                    {
                        cout << "Stok buku sedang habis!\n";
                    }
                    else
                    {
                        int jumlah;
                        bool validJumlahPinjam = false;
                        while (!validJumlahPinjam)
                        {
                            cout << "Jumlah yang dipinjam: ";
                            if (cin >> jumlah)
                            {
                                if (jumlah >= 1 &&
                                    jumlah <= stok[indeksBuku])
                                {
                                    cin.ignore(1000, '\n');
                                    validJumlahPinjam = true;
                                }
                                else
                                {
                                    cout << "Jumlah melebihi stok!\n";
                                }
                            }
                            else
                            {
                                cin.clear();
                                cout << "Masukkan angka!\n";
                            }
                            if (!validJumlahPinjam)
                            {
                                cin.ignore(1000, '\n');
                            }
                        }
                        // MENGURANGI STOK
                        stok[indeksBuku] -= jumlah;
                        // ARRAY 2D RIWAYAT PEMINJAMAN
                        riwayatPinjam[jumlahTransaksi][indeksBuku] += jumlah;
                        // MENGHITUNG TOTAL PEMINJAMAN
                        totalDipinjam[indeksBuku] += jumlah;
                        berhasil = true;
                        cout << "Peminjaman berhasil!\n";
                    }
                }
                if (berhasil)
                {
                    totalDenda[jumlahTransaksi] = 0;
                    cout << "\nTransaksi berhasil disimpan!\n";
                    cout << "ID Transaksi: "
                         << jumlahTransaksi + 1 << endl;
                    jumlahTransaksi++;
                }
                else
                {
                    cout << "\nTidak ada buku yang berhasil dipinjam.\n";
                }
            }
        }
        // MENU 3: PENGEMBALIAN BUKU
        else if (pilihan == 3)
        {
            if (jumlahTransaksi == 0)
            {
                cout << "\nBelum ada transaksi peminjaman!\n";
            }
            else
            {
                cout << "\n========== PENGEMBALIAN BUKU ==========\n";
                bool adaPinjaman = false;
                // MENAMPILKAN TRANSAKSI YANG BELUM SELESAI
                for (int i = 0; i < jumlahTransaksi; i++)
                {
                    int sisaPinjaman = 0;

                    for (int j = 0; j < jumlahBuku; j++)
                    {
                        sisaPinjaman +=
                            riwayatPinjam[i][j] -
                            riwayatKembali[i][j];
                    }
                    if (sisaPinjaman > 0)
                    {
                        cout << "ID Transaksi: " << i + 1;
                        cout << " | Peminjam: "
                             << &namaPeminjam[i * 60];

                        cout << " | Belum Kembali: "
                             << sisaPinjaman << " buku\n";

                        adaPinjaman = true;
                    }
                }
                if (!adaPinjaman)
                {

                    cout << "Semua buku sudah dikembalikan!\n";
                }
                else
                {
                    int id;
                    bool validID = false;
                    while (!validID)
                    {
                        cout << "\nMasukkan ID Transaksi: ";
                        if (cin >> id)
                        {
                            if (id >= 1 && id <= jumlahTransaksi)
                            {
                                cin.ignore(1000, '\n');
                                validID = true;
                            }
                            else
                            {
                                cout << "ID transaksi tidak ditemukan!\n";
                            }
                        }
                        else
                        {
                            cin.clear();
                            cout << "Masukkan angka!\n";
                        }
                        if (!validID)
                        {
                            cin.ignore(1000, '\n');
                        }
                    }
                    int indeksTransaksi = id - 1;
                    int jumlahSisa = 0;
                    for (int i = 0; i < jumlahBuku; i++)
                    {
                        jumlahSisa +=
                            riwayatPinjam[indeksTransaksi][i] -
                            riwayatKembali[indeksTransaksi][i];
                    }
                    if (jumlahSisa == 0)
                    {
                        cout << "Transaksi sudah selesai!\n";
                    }
                    else
                    {
                        cout << "\nDaftar Buku yang Belum Kembali:\n";
                        for (int i = 0; i < jumlahBuku; i++)
                        {
                            int sisa =
                                riwayatPinjam[indeksTransaksi][i] -
                                riwayatKembali[indeksTransaksi][i];

                            if (sisa > 0)
                            {
                                cout << &kode[i * 20] << " - "
                                     << &judul[i * 100]
                                     << " | Belum kembali: "
                                     << sisa << endl;
                            }
                        }
                        char cariKode[20];
                        int indeksBuku = -1;
                        cout << "\nMasukkan Kode Buku: ";
                        cin.getline(cariKode, 20);
                        // MENGUBAH KODE MENJADI HURUF BESAR
                        for (int i = 0; cariKode[i] != '\0'; i++)
                        {
                            if (cariKode[i] >= 'a' &&
                                cariKode[i] <= 'z')
                            {

                                cariKode[i] -= 32;
                            }
                        }
                        // MENCARI BUKU
                        for (int i = 0;
                             i < jumlahBuku && indeksBuku == -1;
                             i++)
                        {
                            int k = 0;
                            while (k < 20 &&
                                   kode[i * 20 + k] == cariKode[k] &&
                                   kode[i * 20 + k] != '\0')
                            {
                                k++;
                            }
                            if (k < 20 &&
                                kode[i * 20 + k] == '\0' &&
                                cariKode[k] == '\0')
                            {
                                indeksBuku = i;
                            }
                        }
                        if (indeksBuku == -1)
                        {
                            cout << "Kode buku tidak ditemukan!\n";
                        }
                        else
                        {
                            int sisaBuku =
                                riwayatPinjam[indeksTransaksi][indeksBuku] -
                                riwayatKembali[indeksTransaksi][indeksBuku];
                            if (sisaBuku <= 0)
                            {
                                cout << "Buku tidak ada dalam transaksi "
                                     << "atau sudah dikembalikan!\n";
                            }
                            else
                            {
                                int jumlahKembali;
                                bool validKembali = false;
                                while (!validKembali)
                                {
                                    cout << "Jumlah buku yang dikembalikan: ";
                                    if (cin >> jumlahKembali)
                                    {
                                        if (jumlahKembali >= 1 &&
                                            jumlahKembali <= sisaBuku)
                                        {
                                            cin.ignore(1000, '\n');
                                            validKembali = true;
                                        }
                                        else
                                        {
                                            cout << "Jumlah tidak valid!\n";
                                        }
                                    }
                                    else
                                    {
                                        cin.clear();
                                        cout << "Masukkan angka!\n";
                                    }
                                    if (!validKembali)
                                    {
                                        cin.ignore(1000, '\n');
                                    }
                                }
                                int hariTerlambat;
                                bool validHari = false;
                                while (!validHari)
                                {
                                    cout << "Jumlah hari terlambat "
                                         << "(0 jika tepat waktu): ";
                                    if (cin >> hariTerlambat)
                                    {
                                        if (hariTerlambat >= 0)
                                        {
                                            cin.ignore(1000, '\n');
                                            validHari = true;
                                        }
                                        else
                                        {
                                            cout << "Hari tidak valid!\n";
                                        }
                                    }
                                    else
                                    {
                                        cin.clear();
                                        cout << "Masukkan angka!\n";
                                    }

                                    if (!validHari)
                                    {
                                        cin.ignore(1000, '\n');
                                    }
                                }
                                // MENYIMPAN PENGEMBALIAN
                                riwayatKembali[indeksTransaksi][indeksBuku] += jumlahKembali;
                                // MENAMBAH STOK
                                stok[indeksBuku] += jumlahKembali;
                                // MENGHITUNG DENDA
                                long long denda =
                                    1LL * jumlahKembali *
                                    hariTerlambat * TARIF_DENDA;
                                totalDenda[indeksTransaksi] += denda;
                                cout << "\nPengembalian berhasil!\n";
                                cout << "Jumlah dikembalikan: "
                                     << jumlahKembali << endl;
                                cout << "Hari terlambat: "
                                     << hariTerlambat << " hari\n";
                                cout << "Total denda: Rp"
                                     << denda << endl;
                            }
                        }
                    }
                }
            }
        }
        // MENU 4: LAPORAN TRANSAKSI
        else if (pilihan == 4)
        {
            cout << "\n========== LAPORAN TRANSAKSI ==========\n";
            if (jumlahTransaksi == 0)
            {
                cout << "Belum ada transaksi.\n";
            }
            else
            {
                for (int i = 0; i < jumlahTransaksi; i++)
                {
                    cout << "\nID Transaksi : " << i + 1 << endl;
                    cout << "Peminjam     : "
                         << &namaPeminjam[i * 60] << endl;
                    cout << "----------------------------------------\n";
                    bool adaBuku = false;
                    for (int j = 0; j < jumlahBuku; j++)
                    {
                        int dipinjam =
                            riwayatPinjam[i][j];
                        int dikembalikan =
                            riwayatKembali[i][j];
                        int belumKembali =
                            dipinjam - dikembalikan;
                        if (dipinjam > 0)
                        {
                            adaBuku = true;
                            cout << "Kode Buku      : "
                                 << &kode[j * 20] << endl;

                            cout << "Judul          : "
                                 << &judul[j * 100] << endl;

                            cout << "Jumlah Dipinjam: "
                                 << dipinjam << endl;

                            cout << "Sudah Kembali  : "
                                 << dikembalikan << endl;

                            cout << "Belum Kembali  : "
                                 << belumKembali << endl;

                            cout << "----------------------------------------\n";
                        }
                    }
                    if (!adaBuku)
                    {
                        cout << "Tidak ada detail buku.\n";
                    }
                    cout << "Total Denda: Rp"
                         << totalDenda[i] << endl;
                    cout << "========================================\n";
                }
            }
        }
        // MENU 5: JUMLAH BUKU YANG DIPINJAM
        else if (pilihan == 5)
        {
            int sedangDipinjam = 0;
            int pernahDipinjam = 0;
            // MENGHITUNG TOTAL PERNAH DIPINJAM
            for (int i = 0; i < jumlahBuku; i++)
            {
                pernahDipinjam += totalDipinjam[i];
            }
            // MENGHITUNG BUKU YANG BELUM KEMBALI
            for (int i = 0; i < jumlahTransaksi; i++)
            {
                for (int j = 0; j < jumlahBuku; j++)
                {
                    sedangDipinjam +=
                        riwayatPinjam[i][j] -
                        riwayatKembali[i][j];
                }
            }
            cout << "\n========== INFORMASI PEMINJAMAN ==========\n";
            cout << "Total buku pernah dipinjam : "
                 << pernahDipinjam << endl;
            cout << "Total buku sedang dipinjam: "
                 << sedangDipinjam << endl;
        }
        // MENU 6: BUKU PALING POPULER
        else if (pilihan == 6)
        {
            int terbesar = 0;
            for (int i = 0; i < jumlahBuku; i++)
            {
                if (totalDipinjam[i] > terbesar)
                {
                    terbesar = totalDipinjam[i];
                }
            }
            cout << "\n========== BUKU PALING POPULER ==========\n";
            if (terbesar == 0)
            {
                cout << "Belum ada buku yang dipinjam.\n";
            }
            else
            {
                for (int i = 0; i < jumlahBuku; i++)
                {
                    if (totalDipinjam[i] == terbesar)
                    {
                        cout << "\nKode Buku : "
                             << &kode[i * 20] << endl;

                        cout << "Judul     : "
                             << &judul[i * 100] << endl;

                        cout << "Penulis   : "
                             << &penulis[i * 60] << endl;

                        cout << "Dipinjam  : "
                             << totalDipinjam[i]
                             << " eksemplar\n";
                    }
                }
            }
        }
        // MENU 0: KELUAR PROGRAM
        else if (pilihan == 0)
        {
            cout << "\nTerima kasih telah menggunakan "
                 << "program perpustakaan!\n";
        }

    } while (pilihan != 0);

    return 0;
}
