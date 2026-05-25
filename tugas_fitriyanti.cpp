#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <iomanip>

using namespace std;

// 1. STRUKTUR DATA BARU (BERBEDA DARI KODE ZEIN)
struct StrukturDataSiswa {
    string idNim;
    string namaSiswa;
    float skorTugas;
    float skorUts;
    float skorUas;
};

// Nama file database eksternal baru dengan format pemisah koma (,)
const string NAMA_DOKUMEN_CSV = "database_fitriyanti.txt";

// 2. FUNGSI HITUNG NILAI AKHIR (20% Tugas, 30% UTS, 50% UAS)
float evaluasiNilaiAkhir(const StrukturDataSiswa& siswa) {
    return (0.20f * siswa.skorTugas) + (0.30f * siswa.skorUts) + (0.50f * siswa.skorUas);
}

// 3. FUNGSI VALIDASI NIM GANDA (Struktur logika boolean, beda dari kode Zein)
bool apakahNimKembar(const vector<StrukturDataSiswa>& tabel, const string& cariNim) {
    for (size_t i = 0; i < tabel.size(); ++i) {
        if (tabel[i].idNim == cariNim) {
            return true; // NIM ditemukan ganda
        }
    }
    return false; // NIM aman/unik
}

// 4. FITUR 1: TAMBAH DATA MAHASISWA
void sisipSiswaBaru(vector<StrukturDataSiswa>& tabelSiswa) {
    StrukturDataSiswa dataBaru;
    cout << "\n=====================================\n";
    cout << "       FORM INPUT DATA SISWA         \n";
    cout << "=====================================\n";
    
    while (true) {
        cout << "Masukkan NIM  : ";
        cin >> dataBaru.idNim;
        if (apakahNimKembar(tabelSiswa, dataBaru.idNim)) {
            cout << "[Sistem] Error: NIM tersebut sudah ada di memori!\n";
        } else {
            break;
        }
    }
    
    cin.ignore(); 
    cout << "Masukkan Nama : ";
    getline(cin, dataBaru.namaSiswa);
    
    while (true) {
        cout << "Nilai Tugas (0-100): ";
        cin >> dataBaru.skorTugas;
        if (dataBaru.skorTugas >= 0 && dataBaru.skorTugas <= 100) break;
        cout << "[Sistem] Batas nilai salah! Harus angka 0 sampai 100.\n";
    }
    
    while (true) {
        cout << "Nilai UTS (0-100)  : ";
        cin >> dataBaru.skorUts;
        if (dataBaru.skorUts >= 0 && dataBaru.skorUts <= 100) break;
        cout << "[Sistem] Batas nilai salah! Harus angka 0 sampai 100.\n";
    }
    
    while (true) {
        cout << "Nilai UAS (0-100)  : ";
        cin >> dataBaru.skorUas;
        if (dataBaru.skorUas >= 0 && dataBaru.skorUas <= 100) break;
        cout << "[Sistem] Batas nilai salah! Harus angka 0 sampai 100.\n";
    }
    
    tabelSiswa.push_back(dataBaru);
    cout << "\n[Sukses] Penambahan data ke memori RAM berhasil.\n";
}

// 5. FITUR 2: TAMPILKAN SEMUA DATA (TABEL)
void outputTabelSiswa(const vector<StrukturDataSiswa>& tabelSiswa) {
    cout << "\n===========================================================================\n";
    cout << "                    REKAP DATA MAHASISWA UNIVERSITAS                       \n";
    cout << "===========================================================================\n";
    
    if (tabelSiswa.empty()) {
        cout << "                [Info] Kosong! Belum ada rekaman data                      \n";
        cout << "===========================================================================\n";
        return;
    }
    
    cout << left << setw(15) << "NIM" 
         << setw(25) << "Nama Lengkap" 
         << right << setw(8) << "Tugas" 
         << setw(7) << "UTS" 
         << setw(7) << "UAS" 
         << setw(13) << "Nilai Akhir" << endl;
    cout << "---------------------------------------------------------------------------\n";
    
    for (size_t i = 0; i < tabelSiswa.size(); ++i) {
        cout << left << setw(15) << tabelSiswa[i].idNim 
             << setw(25) << tabelSiswa[i].namaSiswa 
             << right << setw(8) << fixed << setprecision(2) << tabelSiswa[i].skorTugas 
             << setw(7) << tabelSiswa[i].skorUts 
             << setw(7) << tabelSiswa[i].skorUas 
             << setw(13) << evaluasiNilaiAkhir(tabelSiswa[i]) << endl;
    }
    cout << "===========================================================================\n";
}

// 6. FITUR 3: CARI DATA BERDASARKAN NIM
void modulPencarianSiswa(const vector<StrukturDataSiswa>& tabelSiswa) {
    cout << "\n=== FITUR PENCARIAN MAHASISWA ===\n";
    if (tabelSiswa.empty()) {
        cout << "Memori kosong. Tidak ada data.\n";
        return;
    }
    
    string cariId;
    cout << "Masukkan NIM yang dicari: ";
    cin >> cariId;
    
    for (size_t i = 0; i < tabelSiswa.size(); ++i) {
        if (tabelSiswa[i].idNim == cariId) {
            cout << "\n[Hasil: Data Ditemukan]\n";
            cout << "NIM         : " << tabelSiswa[i].idNim << endl;
            cout << "Nama        : " << tabelSiswa[i].namaSiswa << endl;
            cout << "Nilai Tugas : " << tabelSiswa[i].skorTugas << endl;
            cout << "Nilai UTS   : " << tabelSiswa[i].skorUts << endl;
            cout << "Nilai UAS   : " << tabelSiswa[i].skorUas << endl;
            cout << "Nilai Akhir : " << fixed << setprecision(2) << evaluasiNilaiAkhir(tabelSiswa[i]) << endl;
            return;
        }
    }
    cout << "Pesan: Tidak ditemukan\n";
}

// 7. FITUR 4: HAPUS DATA BERDASARKAN NIM
void modulPenghapusanSiswa(vector<StrukturDataSiswa>& tabelSiswa) {
    cout << "\n=== FITUR PENGHAPUSAN MAHASISWA ===\n";
    if (tabelSiswa.empty()) {
        cout << "Memori kosong. Tidak ada data yang bisa dihapus.\n";
        return;
    }
    
    string targetId;
    cout << "Masukkan NIM yang akan dihapus: ";
    cin >> targetId;
    
    for (size_t i = 0; i < tabelSiswa.size(); ++i) {
        if (tabelSiswa[i].idNim == targetId) {
            tabelSiswa.erase(tabelSiswa.begin() + i);
            cout << "[Sukses] Mahasiswa dengan NIM " << targetId << " telah dihapus.\n";
            return;
        }
    }
    cout << "[Gagal] NIM tidak ditemukan dalam sistem.\n";
}

// 8. FITUR 5: HITUNG RATA-RATA NILAI AKHIR SELURUH MAHASISWA
void modulRataRataKelas(const vector<StrukturDataSiswa>& tabelSiswa) {
    cout << "\n=== LAPORAN RATA-RATA KELAS ===\n";
    if (tabelSiswa.empty()) {
        cout << "Tidak ada data mahasiswa untuk dihitung.\n";
        return;
    }
    
    float jumlahSkor = 0;
    for (size_t i = 0; i < tabelSiswa.size(); ++i) {
        jumlahSkor += evaluasiNilaiAkhir(tabelSiswa[i]);
    }
    
    float hasilRataRata = jumlahSkor / tabelSiswa.size();
    cout << "Total Mahasiswa Aktif : " << tabelSiswa.size() << " orang\n";
    cout << "Rata-rata Nilai Akhir : " << fixed << setprecision(2) << hasilRataRata << endl;
}

// 9. FITUR 6: SIMPAN DATA KE FILE TEKS (Format CSV memakai koma ',')
void backupKeFileEksternal(const vector<StrukturDataSiswa>& tabelSiswa) {
    ofstream tulisFile(NAMA_DOKUMEN_CSV.c_str());
    if (!tulisFile.is_open()) {
        cout << "[Gagal] Akses penyimpanan ke hardisk ditolak.\n";
        return;
    }
    
    for (size_t i = 0; i < tabelSiswa.size(); ++i) {
        tulisFile << tabelSiswa[i].idNim << "," 
                  << tabelSiswa[i].namaSiswa << "," 
                  << tabelSiswa[i].skorTugas << "," 
                  << tabelSiswa[i].skorUts << "," 
                  << tabelSiswa[i].skorUas << "\n";
    }
    
    tulisFile.close();
    cout << "[Sukses] Arsip data berhasil dicadangkan ke file '" << NAMA_DOKUMEN_CSV << "'.\n";
}

// 10. FITUR 7: MUAT DATA DARI FILE TEKS
void loadDariFileEksternal(vector<StrukturDataSiswa>& tabelSiswa, bool bootAwal = false) {
    ifstream bacaFile(NAMA_DOKUMEN_CSV.c_str());
    
    // DATA BAWAAN KHUSUS UNTUK FITRIYANTI K. AHMAD JIKA DATABASE KOSONG
    if (!bacaFile.is_open()) {
        if (bootAwal) {
            StrukturDataSiswa mhsFitri;
            mhsFitri.idNim = "F401125003";
            mhsFitri.namaSiswa = "Fitriyanti K. Ahmad";
            mhsFitri.skorTugas = 85.0f; // Nilai Tugas Fitriyanti
            mhsFitri.skorUts = 80.0f;   // Nilai UTS Fitriyanti
            mhsFitri.skorUas = 95.0f;   // Nilai UAS Fitriyanti
            tabelSiswa.push_back(mhsFitri);
        }
        return;
    }
    
    tabelSiswa.clear(); 
    string teksLine;
    
    while (getline(bacaFile, teksLine)) {
        if (teksLine.empty()) continue;
        
        stringstream ss(teksLine);
        StrukturDataSiswa siswa;
        string tg, ut, ua;
        
        // Membaca file dengan pemisah koma ',' (Beda dari kode Zein)
        getline(ss, siswa.idNim, ',');
        getline(ss, siswa.namaSiswa, ',');
        getline(ss, tg, ',');
        getline(ss, ut, ',');
        getline(ss, ua, ',');
        
        stringstream ts(tg), us(ut), as(ua);
        if (ts >> siswa.skorTugas && us >> siswa.skorUts && as >> siswa.skorUas) {
            tabelSiswa.push_back(siswa);
        }
    }
    bacaFile.close();
    if (!bootAwal) {
        cout << "[Sistem] Selesai membaca ulang file. " << tabelSiswa.size() << " data masuk ke RAM.\n";
    }
}

// 11. STRUKTUR MENU UTAMA INTERAKTIF
int main() {
    vector<StrukturDataSiswa> tabelSiswa;
    int inputMenu;
    
    // Otomatis membaca database teks saat pertama dibuka
    loadDariFileEksternal(tabelSiswa, true);
    
    do {
        cout << "\n=====================================\n";
        cout << "     SISTEM DATA MAHASISWA KAMPUS    \n";
        cout << "=====================================\n";
        cout << "1. Masukkan Data Siswa Baru\n";
        cout << "2. Cetak Lembar Tabel Rekap\n";
        cout << "3. Cari Informasi via NIM\n";
        cout << "4. Eliminasi Data via NIM\n";
        cout << "5. Hitung Nilai Rata-rata Kelas\n";
        cout << "6. Ekspor Data ke File Teks\n";
        cout << "7. Impor Ulang Data dari File\n";
        cout << "8. Keluar dari Aplikasi\n";
        cout << "-------------------------------------\n";
        cout << "Ketik Pilihan Anda (1-8): ";
        
        if (!(cin >> inputMenu)) {
            cout << "[Sistem] Peringatan: Input wajib angka!\n";
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }
        
        switch (inputMenu) {
            case 1: sisipSiswaBaru(tabelSiswa); break;
            case 2: outputTabelSiswa(tabelSiswa); break;
            case 3: modulPencarianSiswa(tabelSiswa); break;
            case 4: modulPenghapusanSiswa(tabelSiswa); break;
            case 5: modulRataRataKelas(tabelSiswa); break;
            case 6: backupKeFileEksternal(tabelSiswa); break;
            case 7: loadDariFileEksternal(tabelSiswa, false); break;
            case 8: cout << "\n[Selesai] Sistem ditutup. Terima kasih Fitriyanti!\n"; break;
            default: cout << "[Sistem] Angka salah! Pilih menu 1-8.\n";
        }
    } while (inputMenu != 8);
    
    return 0;
}
