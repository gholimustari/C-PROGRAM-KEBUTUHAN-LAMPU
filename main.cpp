#include <iostream>
#include <iomanip>
#include <cmath>
#include <cstring>
#include <cstdlib>
#include <fstream>
#include <sstream>
#include <windows.h>
#include <conio.h>

using namespace std;

// ============================================
// CONSTANTS & DATA STRUCTURES
// ============================================

// Windows color constants
const int COLOR_RESET = 7;
const int COLOR_RED = 12;
const int COLOR_GREEN = 10;
const int COLOR_YELLOW = 14;
const int COLOR_BLUE = 9;
const int COLOR_MAGENTA = 13;
const int COLOR_CYAN = 11;
const int COLOR_WHITE = 15;
const int COLOR_BRIGHT_GREEN = 10;

// Deklarasi forward untuk struct yang saling referensi
struct StandarPenerangan;
struct MaterialDinding;
struct DataRuangan;
struct SpesifikasiLampu;
struct DataPenggunaan;
struct HasilPerhitungan;
struct DataBangunan;

// Definisi struct StandarPenerangan
struct StandarPenerangan {
    char nama[30];
    int luxMin;
    int luxMax;
    char deskripsi[100];
    char icon[10];
};

// Definisi struct MaterialDinding
struct MaterialDinding {
    char nama[20];
    double reflektansi;
    char keterangan[50];
    char colorCode[10];
};

// Definisi struct SpesifikasiLampu
struct SpesifikasiLampu {
    double efikasi;
    double faktorDaya;
    int wattPerLampu;
    double lumenPerLampu;
    char jenisLampu[20];
};

// Definisi struct DataPenggunaan
struct DataPenggunaan {
    double jamPerHari;
    double hariPerBulan;
    double tarifListrik;
    double jamTahun;
};

// Definisi struct DataRuangan
struct DataRuangan {
    double panjang;
    double lebar;
    double tinggi;
    int jenisRuangan;
    int warnaDinding;
    double faktorPerawatan;
    char namaRuangan[50];
};

// Definisi struct HasilPerhitungan
struct HasilPerhitungan {
    double luas;
    double volume;
    double indeksRuangan;
    double kebutuhanLux;
    double faktorPemanfaatan;
    double totalLumen;
    double totalWatt;
    double totalVA;
    int jumlahLampu;
    double jarakAntarLampu;
    double tinggiPemasangan;
    double konsumsiBulanan;
    double biayaBulanan;
    double konsumsiTahunan;
    double biayaTahunan;
};

// ============================================
// MODIFIED: DataBangunan dengan constructor lama
// ============================================

struct DataBangunan {
    int jumlahLantai;
    int *jumlahRuanganPerLantai;
    
    DataRuangan ***ruangan;
    SpesifikasiLampu ***lampu;
    DataPenggunaan ***penggunaan;
    HasilPerhitungan ***hasil;
    
    // Constructor kompatibel dengan Dev-C++
    DataBangunan() {
        jumlahLantai = 0;
        jumlahRuanganPerLantai = NULL;
        ruangan = NULL;
        lampu = NULL;
        penggunaan = NULL;
        hasil = NULL;
    }
    
    // Fungsi untuk mengalokasikan memori
    void alokasiMemori(int lantai) {
        jumlahLantai = lantai;
        jumlahRuanganPerLantai = new int[lantai];
        
        // Alokasi array untuk setiap lantai
        ruangan = new DataRuangan**[lantai];
        lampu = new SpesifikasiLampu**[lantai];
        penggunaan = new DataPenggunaan**[lantai];
        hasil = new HasilPerhitungan**[lantai];
        
        // Inisialisasi dengan NULL
        for(int i = 0; i < lantai; i++) {
            jumlahRuanganPerLantai[i] = 0;
            ruangan[i] = NULL;
            lampu[i] = NULL;
            penggunaan[i] = NULL;
            hasil[i] = NULL;
        }
    }
    
    // Fungsi untuk mengalokasikan ruangan di lantai tertentu
    void alokasiRuanganPerLantai(int lantai, int jumlahRuangan) {
        jumlahRuanganPerLantai[lantai] = jumlahRuangan;
        
        ruangan[lantai] = new DataRuangan*[jumlahRuangan];
        lampu[lantai] = new SpesifikasiLampu*[jumlahRuangan];
        penggunaan[lantai] = new DataPenggunaan*[jumlahRuangan];
        hasil[lantai] = new HasilPerhitungan*[jumlahRuangan];
        
        for(int i = 0; i < jumlahRuangan; i++) {
            ruangan[lantai][i] = new DataRuangan();
            lampu[lantai][i] = new SpesifikasiLampu();
            penggunaan[lantai][i] = new DataPenggunaan();
            hasil[lantai][i] = new HasilPerhitungan();
        }
    }
    
    // Destructor untuk membebaskan memori
    ~DataBangunan() {
        if(jumlahRuanganPerLantai) {
            // Hapus array 2D
            for(int i = 0; i < jumlahLantai; i++) {
                if(ruangan && ruangan[i]) {
                    for(int j = 0; j < jumlahRuanganPerLantai[i]; j++) {
                        delete ruangan[i][j];
                    }
                    delete[] ruangan[i];
                }
                if(lampu && lampu[i]) {
                    for(int j = 0; j < jumlahRuanganPerLantai[i]; j++) {
                        delete lampu[i][j];
                    }
                    delete[] lampu[i];
                }
                if(penggunaan && penggunaan[i]) {
                    for(int j = 0; j < jumlahRuanganPerLantai[i]; j++) {
                        delete penggunaan[i][j];
                    }
                    delete[] penggunaan[i];
                }
                if(hasil && hasil[i]) {
                    for(int j = 0; j < jumlahRuanganPerLantai[i]; j++) {
                        delete hasil[i][j];
                    }
                    delete[] hasil[i];
                }
            }
            
            // Hapus array pointer
            if(ruangan) delete[] ruangan;
            if(lampu) delete[] lampu;
            if(penggunaan) delete[] penggunaan;
            if(hasil) delete[] hasil;
            
            // Hapus array jumlah ruangan per lantai
            delete[] jumlahRuanganPerLantai;
        }
    }
};

// ============================================
// FUNCTION PROTOTYPES
// ============================================

// Utility functions
void setColor(int color);
void resetColor();
void clearScreen();
void delay(int milliseconds);
void printHeader(const char* title, char borderChar = '=', int color = COLOR_CYAN);
void printSubHeader(const char* title, char borderChar = '-', int color = COLOR_YELLOW);
void printCentered(const char* text, int width = 60);
void printProgressBar(int progress, int total = 100, int width = 50);
void loadingAnimation(const char* message, int duration = 2);
void printSuccess(const char* message);
void printInfo(const char* message);
void printWarning(const char* message);
void printError(const char* message);
void printBulletPoint(const char* text, int color = COLOR_WHITE);
void printTableRow(const char* label, const char* value, const char* unit = "");
void printTableRow(const char* label, double value, const char* unit = "", int precision = 2);
double validasiInput(const char* prompt, double min, double max);
int validasiInputInt(const char* prompt, int min, int max);
int getch();  // Fungsi untuk membaca karakter tanpa Enter

// Data initialization
void inisialisasiStandar(StandarPenerangan standar[]);
void inisialisasiMaterial(MaterialDinding material[]);

// Input functions
DataRuangan inputDataRuangan(StandarPenerangan standar[], MaterialDinding material[]);
SpesifikasiLampu inputSpesifikasiLampu();
DataPenggunaan inputDataPenggunaan();
void inputDataBangunan(DataBangunan &bangunan, StandarPenerangan standar[], MaterialDinding material[]);

// Calculation functions
double hitungIndeksRuangan(double panjang, double lebar, double tinggi);
double hitungFaktorPemanfaatan(double indeksRuangan, double reflektansi);
HasilPerhitungan hitungKebutuhanPenerangan(DataRuangan ruangan, 
                                          StandarPenerangan standar[], 
                                          MaterialDinding material[],
                                          SpesifikasiLampu lampu);
void hitungTotalBangunan(DataBangunan &bangunan);

// Result display functions
void tampilkanDiagramLux(double lux, double luxMin, double luxMax);
void tampilkanPerbandinganEfisiensi(SpesifikasiLampu lampu, double biayaTahunan);
void tampilkanHasilPerhitungan(HasilPerhitungan hasil, DataRuangan ruangan,
                              SpesifikasiLampu lampu, DataPenggunaan penggunaan,
                              StandarPenerangan standar[], MaterialDinding material[]);
void tampilkanMenuUtama();
void tampilkanPanduan();
void kalkulatorBiaya();
void tampilkanRincianPerLantai(DataBangunan &bangunan, StandarPenerangan standar[], MaterialDinding material[]);
void tampilkanRincianPerRuangan(DataBangunan &bangunan, int lantai, int ruanganIdx, 
                               StandarPenerangan standar[], MaterialDinding material[]);

// Report functions
void simpanLaporan(HasilPerhitungan hasil, DataRuangan ruangan,
                  SpesifikasiLampu lampu, DataPenggunaan penggunaan,
                  StandarPenerangan standar[], MaterialDinding material[]);
void simpanLaporanBangunan(DataBangunan &bangunan, StandarPenerangan standar[], MaterialDinding material[]);

// NEW: Fungsi untuk langsung pilih menu 2 atau 3
void langsungPilihMenu(StandarPenerangan standarLux[], MaterialDinding materialDinding[], DataBangunan &bangunan);

// ============================================
// UTILITY FUNCTIONS IMPLEMENTATION
// ============================================

// Fungsi getch() untuk Dev-C++ (Windows only)
int getch() {
    return _getch();
}

void setColor(int color) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, color);
}

void resetColor() {
    setColor(COLOR_RESET);
}

void clearScreen() {
    system("cls");
}

void delay(int milliseconds) {
    Sleep(milliseconds);
}

void printHeader(const char* title, char borderChar, int color) {
    setColor(color);
    cout << "\n";
    for(int i = 0; i < 60; i++) cout << borderChar;
    cout << "\n";
    cout << "                   " << title << "\n";
    for(int i = 0; i < 60; i++) cout << borderChar;
    cout << "\n\n";
    resetColor();
}

void printSubHeader(const char* title, char borderChar, int color) {
    setColor(color);
    cout << "\n" << borderChar << borderChar << " " << title << " ";
    int titleLen = strlen(title);
    for(int i = 0; i < 60 - titleLen - 4; i++) cout << borderChar;
    cout << "\n";
    resetColor();
}

void printCentered(const char* text, int width) {
    int len = strlen(text);
    int spaces = (width - len) / 2;
    for(int i = 0; i < spaces; i++) cout << " ";
    cout << text << "\n";
}

void printProgressBar(int progress, int total, int width) {
    setColor(COLOR_CYAN);
    cout << "[";
    int pos = (width * progress) / total;
    for(int i = 0; i < width; i++) {
        if(i < pos) cout << "=";
        else if(i == pos) cout << ">";
        else cout << " ";
    }
    cout << "] " << int((progress * 100.0) / total) << " %\r";
    cout.flush();
    resetColor();
}

void loadingAnimation(const char* message, int duration) {
    setColor(COLOR_YELLOW);
    cout << "\n" << message << " ";
    for(int i = 0; i < duration * 4; i++) {
        cout << ".";
        cout.flush();
        delay(250);
    }
    cout << "\n";
    resetColor();
}

void printSuccess(const char* message) {
    setColor(COLOR_GREEN);
    cout << "[+] " << message << "\n";
    resetColor();
}

void printInfo(const char* message) {
    setColor(COLOR_CYAN);
    cout << "[i] " << message << "\n";
    resetColor();
}

void printWarning(const char* message) {
    setColor(COLOR_YELLOW);
    cout << "[!] " << message << "\n";
    resetColor();
}

void printError(const char* message) {
    setColor(COLOR_RED);
    cout << "[x] " << message << "\n";
    resetColor();
}

void printBulletPoint(const char* text, int color) {
    setColor(color);
    cout << "  * " << text << "\n";
    resetColor();
}

void printTableRow(const char* label, const char* value, const char* unit) {
    setColor(COLOR_CYAN);
    cout << "  " << left << setw(25) << label;
    setColor(COLOR_WHITE);
    cout << ": ";
    setColor(COLOR_YELLOW);
    cout << value;
    if(strlen(unit) > 0) cout << " " << unit;
    cout << "\n";
    resetColor();
}

void printTableRow(const char* label, double value, const char* unit, int precision) {
    setColor(COLOR_CYAN);
    cout << "  " << left << setw(25) << label;
    setColor(COLOR_WHITE);
    cout << ": ";
    setColor(COLOR_YELLOW);
    cout << fixed << setprecision(precision) << value;
    if(strlen(unit) > 0) cout << " " << unit;
    cout << "\n";
    resetColor();
}

double validasiInput(const char* prompt, double min, double max) {
    double nilai;
    while(true) {
        setColor(COLOR_WHITE);
        cout << prompt;
        setColor(COLOR_YELLOW);
        cin >> nilai;
        
        if(cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            printError("Input tidak valid. Masukkan angka.");
        } else if(nilai < min || nilai > max) {
            setColor(COLOR_RED);
            cout << "Nilai harus antara " << min << " dan " << max << "\n";
            resetColor();
        } else {
            cin.ignore(1000, '\n');
            return nilai;
        }
    }
}

int validasiInputInt(const char* prompt, int min, int max) {
    int nilai;
    while(true) {
        setColor(COLOR_WHITE);
        cout << prompt;
        setColor(COLOR_YELLOW);
        cin >> nilai;
        
        if(cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            printError("Input tidak valid. Masukkan angka bulat.");
        } else if(nilai < min || nilai > max) {
            setColor(COLOR_RED);
            cout << "Nilai harus antara " << min << " dan " << max << "\n";
            resetColor();
        } else {
            cin.ignore(1000, '\n');
            return nilai;
        }
    }
}

// ============================================
// DATA INITIALIZATION
// ============================================

void inisialisasiStandar(StandarPenerangan standar[]) {
    strcpy(standar[0].nama, "Ruang Tamu");
    standar[0].luxMin = 150;
    standar[0].luxMax = 300;
    strcpy(standar[0].deskripsi, "Untuk percakapan dan relaksasi");
    strcpy(standar[0].icon, "(R.Tamu)");
    
    strcpy(standar[1].nama, "Kamar Tidur");
    standar[1].luxMin = 100;
    standar[1].luxMax = 200;
    strcpy(standar[1].deskripsi, "Cahaya lembut untuk istirahat");
    strcpy(standar[1].icon, "(K.Tidur)");
    
    strcpy(standar[2].nama, "Dapur");
    standar[2].luxMin = 300;
    standar[2].luxMax = 500;
    strcpy(standar[2].deskripsi, "Untuk aktivitas memasak yang aman");
    strcpy(standar[2].icon, "(Dapur)");
    
    strcpy(standar[3].nama, "Kantor/Study");
    standar[3].luxMin = 500;
    standar[3].luxMax = 750;
    strcpy(standar[3].deskripsi, "Untuk membaca dan bekerja lama");
    strcpy(standar[3].icon, "(Kantor)");
    
    strcpy(standar[4].nama, "Kamar Mandi");
    standar[4].luxMin = 200;
    standar[4].luxMax = 300;
    strcpy(standar[4].deskripsi, "Untuk aktivitas mandi dan grooming");
    strcpy(standar[4].icon, "(K.Mandi)");
    
    strcpy(standar[5].nama, "Ruang Baca");
    standar[5].luxMin = 500;
    standar[5].luxMax = 1000;
    strcpy(standar[5].deskripsi, "Cahaya terang untuk membaca detail");
    strcpy(standar[5].icon, "(Baca)");
    
    strcpy(standar[6].nama, "Koridor/Hall");
    standar[6].luxMin = 100;
    standar[6].luxMax = 150;
    strcpy(standar[6].deskripsi, "Cahaya minimal untuk navigasi");
    strcpy(standar[6].icon, "(Koridor)");
    
    strcpy(standar[7].nama, "Toko/Retail");
    standar[7].luxMin = 750;
    standar[7].luxMax = 1500;
    strcpy(standar[7].deskripsi, "Cahaya terang untuk display produk");
    strcpy(standar[7].icon, "(Toko)");
}

void inisialisasiMaterial(MaterialDinding material[]) {
    strcpy(material[0].nama, "Putih");
    material[0].reflektansi = 0.8;
    strcpy(material[0].keterangan, "Refleksi sangat baik");
    strcpy(material[0].colorCode, "(Putih)");
    
    strcpy(material[1].nama, "Terang");
    material[1].reflektansi = 0.6;
    strcpy(material[1].keterangan, "Refleksi baik");
    strcpy(material[1].colorCode, "(Krem)");
    
    strcpy(material[2].nama, "Sedang");
    material[2].reflektansi = 0.4;
    strcpy(material[2].keterangan, "Refleksi sedang");
    strcpy(material[2].colorCode, "(Abu)");
    
    strcpy(material[3].nama, "Gelap");
    material[3].reflektansi = 0.2;
    strcpy(material[3].keterangan, "Refleksi rendah");
    strcpy(material[3].colorCode, "(Coklat)");
    
    strcpy(material[4].nama, "Hitam");
    material[4].reflektansi = 0.1;
    strcpy(material[4].keterangan, "Refleksi sangat rendah");
    strcpy(material[4].colorCode, "(Hitam)");
}

// ============================================
// INPUT FUNCTIONS
// ============================================

DataRuangan inputDataRuangan(StandarPenerangan standar[], MaterialDinding material[]) {
    DataRuangan ruangan;
    
    clearScreen();
    printHeader("INPUT DATA RUANGAN", '=', COLOR_CYAN);
    
    setColor(COLOR_BRIGHT_GREEN);
    cout << " Masukkan Nama Ruangan: ";
    setColor(COLOR_YELLOW);
    cin.getline(ruangan.namaRuangan, 50);
    
    printSubHeader("DIMENSI RUANGAN", '-', COLOR_YELLOW);
    
    ruangan.panjang = validasiInput(" Panjang ruangan (m) : ", 0.5, 1000.0);
    ruangan.lebar = validasiInput(" Lebar ruangan (m)   : ", 0.5, 1000.0);
    ruangan.tinggi = validasiInput(" Tinggi plafon (m)   : ", 2.0, 50.0);
    
    printSubHeader("JENIS RUANGAN", '-', COLOR_YELLOW);
    cout << "\n";
    for(int i = 0; i < 8; i++) {
        setColor(COLOR_CYAN);
        cout << " " << i+1 << ". " << left << setw(15) << standar[i].nama;
        setColor(COLOR_YELLOW);
        cout << " [" << standar[i].luxMin << "-" << standar[i].luxMax << " lux] ";
        setColor(COLOR_WHITE);
        cout << standar[i].icon << "\n";
        cout << "    " << standar[i].deskripsi << "\n\n";
    }
    ruangan.jenisRuangan = validasiInputInt(" Pilih jenis ruangan (1-8): ", 1, 8) - 1;
    
    printSubHeader("WARNA DINDING", '-', COLOR_YELLOW);
    cout << "\n";
    for(int i = 0; i < 5; i++) {
        setColor(COLOR_CYAN);
        cout << " " << i+1 << ". " << left << setw(10) << material[i].nama;
        setColor(COLOR_YELLOW);
        cout << " Reflektansi: " << material[i].reflektansi*100 << "% ";
        setColor(COLOR_WHITE);
        cout << material[i].colorCode << "\n";
        cout << "    " << material[i].keterangan << "\n\n";
    }
    ruangan.warnaDinding = validasiInputInt(" Pilih warna dinding (1-5): ", 1, 5) - 1;
    
    printSubHeader("FAKTOR PERAWATAN", '-', COLOR_YELLOW);
    cout << "\n";
    setColor(COLOR_WHITE);
    cout << " Faktor ini memperhitungkan penurunan cahaya seiring waktu\n";
    cout << " karena debu, kotoran, dan degradasi lampu.\n\n";
    
    printBulletPoint("0.7: Lingkungan kotor/berdebu (pabrik, gudang)", COLOR_WHITE);
    printBulletPoint("0.8: Lingkungan normal (rumah, kantor biasa)", COLOR_WHITE);
    printBulletPoint("0.9: Lingkungan bersih (rumah sakit, laboratorium)", COLOR_WHITE);
    cout << "\n";
    
    ruangan.faktorPerawatan = validasiInput(" Masukkan faktor perawatan (0.7-0.9): ", 0.7, 0.9);
    
    printSuccess("Data ruangan berhasil disimpan!");
    
    return ruangan;
}

SpesifikasiLampu inputSpesifikasiLampu() {
    SpesifikasiLampu lampu;
    
    clearScreen();
    printHeader("SPESIFIKASI LAMPU", '=', COLOR_YELLOW);
    
    printSubHeader("JENIS LAMPU", '-', COLOR_YELLOW);
    cout << "\n";
    setColor(COLOR_WHITE);
    cout << " Pilih jenis lampu:\n\n";
    printBulletPoint("LED Ekonomi    - 70-90 lm/W   (Faktor daya: 0.5-0.7)", COLOR_WHITE);
    printBulletPoint("LED Standar    - 90-110 lm/W  (Faktor daya: 0.8-0.9)", COLOR_WHITE);
    printBulletPoint("LED Premium    - 110-150 lm/W (Faktor daya: 0.9-0.99)", COLOR_WHITE);
    cout << "\n";
    
    int jenis = validasiInputInt(" Pilih jenis (1-3): ", 1, 3);
    
    switch(jenis) {
        case 1:
            lampu.efikasi = 80;
            lampu.faktorDaya = 0.6;
            strcpy(lampu.jenisLampu, "LED Ekonomi");
            break;
        case 2:
            lampu.efikasi = 100;
            lampu.faktorDaya = 0.85;
            strcpy(lampu.jenisLampu, "LED Standar");
            break;
        case 3:
            lampu.efikasi = 130;
            lampu.faktorDaya = 0.95;
            strcpy(lampu.jenisLampu, "LED Premium");
            break;
    }
    
    printSubHeader("SPESIFIKASI DETAIL", '-', COLOR_YELLOW);
    cout << "\n";
    
    lampu.efikasi = validasiInput(" Efikasi lampu (lm/W): ", 70.0, 150.0);
    lampu.faktorDaya = validasiInput(" Faktor daya (0.5-0.99): ", 0.5, 0.99);
    lampu.wattPerLampu = validasiInputInt(" Watt per lampu (5-50W): ", 5, 50);
    lampu.lumenPerLampu = lampu.wattPerLampu * lampu.efikasi;
    
    printSubHeader("RINGKASAN SPESIFIKASI", '-', COLOR_YELLOW);
    cout << "\n";
    
    setColor(COLOR_GREEN);
    cout << " [+] Spesifikasi lampu Anda:\n\n";
    resetColor();
    
    printTableRow("Jenis Lampu", lampu.jenisLampu);
    printTableRow("Efikasi", lampu.efikasi, "lm/W");
    printTableRow("Faktor Daya", lampu.faktorDaya, "");
    printTableRow("Daya per Lampu", lampu.wattPerLampu, "W");
    printTableRow("Lumen per Lampu", lampu.lumenPerLampu, "lm");
    
    return lampu;
}

DataPenggunaan inputDataPenggunaan() {
    DataPenggunaan data;
    
    clearScreen();
    printHeader("DATA PENGGUNAAN LISTRIK", '=', COLOR_MAGENTA);
    
    printSubHeader("JAM PENGGUNAAN", '-', COLOR_YELLOW);
    cout << "\n";
    
    data.jamPerHari = validasiInput(" Rata-rata jam penggunaan per hari: ", 0.0, 24.0);
    data.hariPerBulan = validasiInput(" Rata-rata hari penggunaan per bulan: ", 0.0, 31.0);
    data.jamTahun = data.jamPerHari * data.hariPerBulan * 12;
    
    printSubHeader("TARIF LISTRIK", '-', COLOR_YELLOW);
    cout << "\n";
    
    setColor(COLOR_WHITE);
    cout << " Contoh tarif listrik PLN:\n\n";
     printBulletPoint("Pelanggan rumah tangga daya 450 VA bersubsidi: Rp 415 per kWh", COLOR_WHITE);
    printBulletPoint("Pelanggan rumah tangga daya 900 VA bersubsidi: Rp 605 per kWh", COLOR_WHITE);
    printBulletPoint("Pelanggan rumah tangga daya 900 VA RTM (Rumah Tangga Mampu): Rp 1.352 per kWh", COLOR_WHITE);
    printBulletPoint("Pelanggan rumah tangga daya 1.300-2.200 VA: Rp 1.444,70 per kWh", COLOR_WHITE);
    printBulletPoint("Pelanggan rumah tangga daya 3.500-5.500 VA: Rp 1.699,53 per kWh", COLOR_WHITE);
    printBulletPoint("Pelanggan rumah tangga daya 6.600 VA ke atas: Rp 1.699,53 per kWh", COLOR_WHITE);
    printBulletPoint("Pelanggan golongan B-2/ TR daya 6.600 VA-200 kVA: Rp 1.444,70 per kWh", COLOR_WHITE);
    cout << "\n";
    
    data.tarifListrik = validasiInput(" Masukkan tarif listrik (Rp/kWh): ", 500.0, 5000.0);
    
    printSuccess("Data penggunaan berhasil disimpan!");
    
    return data;
}

void inputDataBangunan(DataBangunan &bangunan, StandarPenerangan standar[], MaterialDinding material[]) {
    clearScreen();
    printHeader("INPUT DATA BANGUNAN", '=', COLOR_CYAN);
    
    // Input jumlah lantai
    int jumlahLantai = validasiInputInt(" Jumlah lantai bangunan (1-50): ", 1, 50);
    bangunan.alokasiMemori(jumlahLantai);
    
    // Input data untuk setiap lantai
    for (int lantai = 0; lantai < bangunan.jumlahLantai; lantai++) {
        clearScreen();
        printHeader("DATA LANTAI", '=', COLOR_BLUE);
        setColor(COLOR_YELLOW);
        cout << "\n LANTAI " << (lantai + 1) << "\n\n";
        resetColor();
        
        // Input jumlah ruangan di lantai ini
        int jumlahRuangan = validasiInputInt(" Jumlah ruangan di lantai ini (1-50): ", 1, 50);
        bangunan.alokasiRuanganPerLantai(lantai, jumlahRuangan);
        
        // Input data untuk setiap ruangan di lantai ini
        for (int ruanganIdx = 0; ruanganIdx < bangunan.jumlahRuanganPerLantai[lantai]; ruanganIdx++) {
            clearScreen();
            setColor(COLOR_MAGENTA);
            cout << "\n +---------------------------------------------+\n";
            cout << " ¦      INPUT RUANGAN LANTAI " << (lantai + 1) << " - RUANG " << (ruanganIdx + 1) << "       ¦\n";
            cout << " +---------------------------------------------+\n\n";
            resetColor();
            
            // Input data ruangan
            *(bangunan.ruangan[lantai][ruanganIdx]) = inputDataRuangan(standar, material);
            
            // Input spesifikasi lampu untuk ruangan ini
            *(bangunan.lampu[lantai][ruanganIdx]) = inputSpesifikasiLampu();
            
            // Input data penggunaan untuk ruangan ini
            *(bangunan.penggunaan[lantai][ruanganIdx]) = inputDataPenggunaan();
            
            // Hitung hasil untuk ruangan ini
            *(bangunan.hasil[lantai][ruanganIdx]) = hitungKebutuhanPenerangan(
                *(bangunan.ruangan[lantai][ruanganIdx]), standar, material, 
                *(bangunan.lampu[lantai][ruanganIdx]));
            
            // Hitung biaya operasional untuk ruangan ini
            double jamPerBulan = bangunan.penggunaan[lantai][ruanganIdx]->jamPerHari * 
                                bangunan.penggunaan[lantai][ruanganIdx]->hariPerBulan;
            bangunan.hasil[lantai][ruanganIdx]->konsumsiBulanan = 
                (bangunan.hasil[lantai][ruanganIdx]->totalWatt * jamPerBulan) / 1000.0;
            bangunan.hasil[lantai][ruanganIdx]->biayaBulanan = 
                bangunan.hasil[lantai][ruanganIdx]->konsumsiBulanan * 
                bangunan.penggunaan[lantai][ruanganIdx]->tarifListrik;
            bangunan.hasil[lantai][ruanganIdx]->konsumsiTahunan = 
                bangunan.hasil[lantai][ruanganIdx]->konsumsiBulanan * 12;
            bangunan.hasil[lantai][ruanganIdx]->biayaTahunan = 
                bangunan.hasil[lantai][ruanganIdx]->biayaBulanan * 12;
        }
        
        // Tampilkan progress
        setColor(COLOR_GREEN);
        cout << "\n ? Data lantai " << (lantai + 1) << " berhasil disimpan!\n";
        resetColor();
        
        if (lantai < bangunan.jumlahLantai - 1) {
            cout << "\n Tekan Enter untuk melanjutkan ke lantai berikutnya...";
            cin.get();
        }
    }
    
    printSuccess("Data seluruh bangunan berhasil disimpan!");
    delay(1500);
}

// ============================================
// CALCULATION FUNCTIONS
// ============================================

double hitungIndeksRuangan(double panjang, double lebar, double tinggi) {
    return (panjang * lebar) / (tinggi * (panjang + lebar));
}

double hitungFaktorPemanfaatan(double indeksRuangan, double reflektansi) {
    double faktor;
    
    if(indeksRuangan < 0.7) {
        faktor = 0.35 + 0.35 * reflektansi;
    } else if(indeksRuangan < 1.5) {
        faktor = 0.5 + 0.3 * reflektansi;
    } else {
        faktor = 0.6 + 0.4 * reflektansi;
    }
    
    if(faktor < 0.3) faktor = 0.3;
    if(faktor > 0.9) faktor = 0.9;
    
    return faktor;
}

HasilPerhitungan hitungKebutuhanPenerangan(DataRuangan ruangan, 
                                          StandarPenerangan standar[], 
                                          MaterialDinding material[],
                                          SpesifikasiLampu lampu) {
    HasilPerhitungan hasil;
    
    loadingAnimation("Menghitung kebutuhan penerangan", 2);
    
    // Dimensi dasar
    hasil.luas = ruangan.panjang * ruangan.lebar;
    hasil.volume = hasil.luas * ruangan.tinggi;
    hasil.indeksRuangan = hitungIndeksRuangan(ruangan.panjang, ruangan.lebar, ruangan.tinggi);
    
    // Kebutuhan lux
    hasil.kebutuhanLux = (standar[ruangan.jenisRuangan].luxMin + 
                         standar[ruangan.jenisRuangan].luxMax) / 2.0;
    
    // Faktor pemanfaatan
    hasil.faktorPemanfaatan = hitungFaktorPemanfaatan(
        hasil.indeksRuangan, material[ruangan.warnaDinding].reflektansi);
    
    // Total lumen yang dibutuhkan
    hasil.totalLumen = (hasil.kebutuhanLux * hasil.luas) / 
                      (hasil.faktorPemanfaatan * ruangan.faktorPerawatan);
    
    // Total watt yang dibutuhkan
    hasil.totalWatt = hasil.totalLumen / lampu.efikasi;
    
    // Total VA yang dibutuhkan
    hasil.totalVA = hasil.totalWatt / lampu.faktorDaya;
    
    // Jumlah lampu yang dibutuhkan
    hasil.jumlahLampu = ceil(hasil.totalWatt / lampu.wattPerLampu);
    
    // Rekomendasi teknis
    hasil.tinggiPemasangan = ruangan.tinggi - 0.8;
    hasil.jarakAntarLampu = hasil.tinggiPemasangan * 1.5;
    
    return hasil;
}

void hitungTotalBangunan(DataBangunan &bangunan) {
    double totalLuas = 0;
    double totalVolume = 0;
    double totalWatt = 0;
    double totalVA = 0;
    int totalLampu = 0;
    double totalKonsumsiBulanan = 0;
    double totalBiayaBulanan = 0;
    double totalKonsumsiTahunan = 0;
    double totalBiayaTahunan = 0;
    int totalRuangan = 0;
    
    for (int lantai = 0; lantai < bangunan.jumlahLantai; lantai++) {
        for (int ruanganIdx = 0; ruanganIdx < bangunan.jumlahRuanganPerLantai[lantai]; ruanganIdx++) {
            totalLuas += bangunan.hasil[lantai][ruanganIdx]->luas;
            totalVolume += bangunan.hasil[lantai][ruanganIdx]->volume;
            totalWatt += bangunan.hasil[lantai][ruanganIdx]->totalWatt;
            totalVA += bangunan.hasil[lantai][ruanganIdx]->totalVA;
            totalLampu += bangunan.hasil[lantai][ruanganIdx]->jumlahLampu;
            totalKonsumsiBulanan += bangunan.hasil[lantai][ruanganIdx]->konsumsiBulanan;
            totalBiayaBulanan += bangunan.hasil[lantai][ruanganIdx]->biayaBulanan;
            totalKonsumsiTahunan += bangunan.hasil[lantai][ruanganIdx]->konsumsiTahunan;
            totalBiayaTahunan += bangunan.hasil[lantai][ruanganIdx]->biayaTahunan;
            totalRuangan++;
        }
    }
    
    clearScreen();
    printHeader("HASIL PERHITUNGAN SELURUH BANGUNAN", '=', COLOR_CYAN);
    
    cout << "\n";
    setColor(COLOR_MAGENTA);
    cout << " ?? SUMMARY BANGUNAN\n";
    setColor(COLOR_WHITE);
    cout << " -----------------------------------------\n\n";
    
    printTableRow("Jumlah Lantai", bangunan.jumlahLantai, "lantai");
    printTableRow("Total Ruangan", totalRuangan, "ruangan");
    printTableRow("Total Luas", totalLuas, "m²");
    printTableRow("Total Volume", totalVolume, "m³");
    cout << "\n";
    
    setColor(COLOR_YELLOW);
    cout << " ? SISTEM PENERANGAN\n";
    setColor(COLOR_WHITE);
    cout << " -----------------------------------------\n\n";
    
    printTableRow("Total Daya", totalWatt, "W");
    printTableRow("Total Daya (VA)", totalVA, "VA");
    printTableRow("Total Lampu", totalLampu, "buah");
    
    // Rekomendasi MCB
    double totalAmpere = totalVA / 220; // asumsi tegangan 220V
    setColor(COLOR_CYAN);
    cout << "\n  Total Arus: " << fixed << setprecision(1) << totalAmpere << " A\n";
    setColor(COLOR_WHITE);
    cout << "  Rekomendasi MCB: ";
    
    if (totalAmpere <= 6) {
        setColor(COLOR_GREEN);
        cout << "6A\n";
    } else if (totalAmpere <= 10) {
        setColor(COLOR_YELLOW);
        cout << "10A\n";
    } else if (totalAmpere <= 16) {
        setColor(COLOR_YELLOW);
        cout << "16A\n";
    } else if (totalAmpere <= 20) {
        setColor(COLOR_RED);
        cout << "20A\n";
    } else if (totalAmpere <= 25) {
        setColor(COLOR_RED);
        cout << "25A\n";
    } else {
        setColor(COLOR_RED);
        cout << ">25A (Perlu instalasi khusus)\n";
    }
    resetColor();
    
    cout << "\n";
    setColor(COLOR_GREEN);
    cout << " ?? ANALISIS BIAYA OPERASIONAL\n";
    setColor(COLOR_WHITE);
    cout << " -----------------------------------------\n\n";
    
    printTableRow("Konsumsi Listrik/Bulan", totalKonsumsiBulanan, "kWh");
    printTableRow("Biaya Listrik/Bulan", totalBiayaBulanan, "Rp");
    printTableRow("Konsumsi Listrik/Tahun", totalKonsumsiTahunan, "kWh");
    printTableRow("Biaya Listrik/Tahun", totalBiayaTahunan, "Rp");
    
    // Tampilkan perbandingan dengan rata-rata
    cout << "\n";
    setColor(COLOR_CYAN);
    cout << " ?? PERBANDINGAN:\n";
    setColor(COLOR_WHITE);
    double rataBiayaPerRuangan = totalBiayaBulanan / totalRuangan;
    cout << "  • Rata-rata biaya per ruangan: Rp " << fixed << setprecision(0) << rataBiayaPerRuangan << "/bulan\n";
    
    if (rataBiayaPerRuangan > 50000) {
        setColor(COLOR_RED);
        cout << "  ??  Biaya di atas rata-rata! Pertimbangkan lampu LED lebih efisien.\n";
    } else if (rataBiayaPerRuangan > 30000) {
        setColor(COLOR_YELLOW);
        cout << "  ??  Biaya dalam batas wajar.\n";
    } else {
        setColor(COLOR_GREEN);
        cout << "  ? Biaya sangat efisien!\n";
    }
    resetColor();
}

// ============================================
// RESULT DISPLAY FUNCTIONS
// ============================================

void tampilkanDiagramLux(double lux, double luxMin, double luxMax) {
    printSubHeader("DIAGRAM INTENSITAS CAHAYA", '-', COLOR_YELLOW);
    cout << "\n";
    
    setColor(COLOR_WHITE);
    cout << " Kebutuhan Lux: ";
    setColor(COLOR_YELLOW);
    cout << lux << " lux\n\n";
    
    double range = luxMax - luxMin;
    double pos = ((lux - luxMin) / range) * 50;
    
    setColor(COLOR_CYAN);
    cout << " " << left << setw(10) << "Terlalu Gelap";
    cout << "|";
    
    for(int i = 0; i < 50; i++) {
        if(i < pos - 2) {
            if(i < 15) setColor(COLOR_RED);
            else if(i < 35) setColor(COLOR_YELLOW);
            else setColor(COLOR_GREEN);
            cout << "-";
        }
        else if(i >= pos - 2 && i <= pos + 2) {
            setColor(COLOR_BRIGHT_GREEN);
            cout << "#";
        }
        else {
            if(i > 35) setColor(COLOR_RED);
            else if(i > 15) setColor(COLOR_YELLOW);
            else setColor(COLOR_GREEN);
            cout << "-";
        }
    }
    
    setColor(COLOR_CYAN);
    cout << "| ";
    setColor(COLOR_RED);
    cout << "Terlalu Terang\n\n";
    
    setColor(COLOR_WHITE);
    cout << " Rentang ideal: ";
    setColor(COLOR_GREEN);
    cout << luxMin << " - " << luxMax << " lux\n";
    resetColor();
}

void tampilkanPerbandinganEfisiensi(SpesifikasiLampu lampu, double biayaTahunan) {
    printSubHeader("PERBANDINGAN EFISIENSI", '-', COLOR_YELLOW);
    cout << "\n";
    
    struct Comparison {
        char jenis[30];
        double efikasi;
        double faktorDaya;
        double biayaTahunan;
    };
    
    Comparison comparisons[4] = {
        {"Lampu Pijar", 15, 1.0, biayaTahunan * (lampu.efikasi/15)},
        {"Lampu CFL", 60, 0.6, biayaTahunan * (lampu.efikasi/60)},
        {"LED Pilihan Anda", lampu.efikasi, lampu.faktorDaya, biayaTahunan},
        {"LED Premium", 150, 0.98, biayaTahunan * (lampu.efikasi/150)}
    };
    
    setColor(COLOR_WHITE);
    cout << " " << left << setw(25) << "Jenis Lampu";
    cout << " " << setw(15) << "Efikasi (lm/W)";
    cout << " " << setw(15) << "Faktor Daya";
    cout << " " << setw(20) << "Perkiraan Biaya/Tahun";
    cout << "\n";
    
    for(int i = 0; i < 4; i++) {
        if(i == 2) setColor(COLOR_GREEN);
        else setColor(COLOR_WHITE);
        
        cout << " " << left << setw(25) << comparisons[i].jenis;
        cout << " " << setw(15) << comparisons[i].efikasi;
        cout << " " << setw(15) << comparisons[i].faktorDaya;
        
        if(i == 2) {
            setColor(COLOR_YELLOW);
        } else if(comparisons[i].biayaTahunan > biayaTahunan) {
            setColor(COLOR_RED);
        } else {
            setColor(COLOR_GREEN);
        }
        
        cout << " Rp " << fixed << setprecision(0) << comparisons[i].biayaTahunan;
        cout << "\n";
    }
    
    cout << fixed << setprecision(2);
    resetColor();
}

void tampilkanHasilPerhitungan(HasilPerhitungan hasil, DataRuangan ruangan,
                              SpesifikasiLampu lampu, DataPenggunaan penggunaan,
                              StandarPenerangan standar[], MaterialDinding material[]) {
    
    clearScreen();
    printHeader("HASIL PERHITUNGAN DETAIL", '=', COLOR_CYAN);
    
    setColor(COLOR_MAGENTA);
    cout << " [Ruangan]: " << ruangan.namaRuangan << "\n\n";
    resetColor();
    
    // ===== SECTION 1: RUANGAN DATA =====
    printSubHeader("DATA RUANGAN", '-', COLOR_YELLOW);
    cout << "\n";
    
    // Membuat string ukuran manual (tanpa stringstream jika ada masalah)
    char buffer[100];
    sprintf(buffer, "%.2fm x %.2fm x %.2fm", ruangan.panjang, ruangan.lebar, ruangan.tinggi);
    printTableRow("Ukuran", buffer, "");
    
    printTableRow("Luas", hasil.luas, "m2");
    printTableRow("Volume", hasil.volume, "m3");
    printTableRow("Jenis Ruangan", standar[ruangan.jenisRuangan].nama);
    printTableRow("Warna Dinding", material[ruangan.warnaDinding].nama);
    printTableRow("Reflektansi", material[ruangan.warnaDinding].reflektansi * 100, "%");
    printTableRow("Faktor Perawatan", ruangan.faktorPerawatan, "");
    
    // ===== SECTION 2: CALCULATION PARAMETERS =====
    printSubHeader("PARAMETER PERHITUNGAN", '-', COLOR_YELLOW);
    cout << "\n";
    
    printTableRow("Indeks Ruangan", hasil.indeksRuangan, "");
    printTableRow("Kebutuhan Lux", hasil.kebutuhanLux, "lux");
    printTableRow("Faktor Pemanfaatan", hasil.faktorPemanfaatan * 100, "%");
    printTableRow("Total Lumen", hasil.totalLumen, "lm");
    
    // ===== SECTION 3: LIGHTING SYSTEM =====
    printSubHeader("SISTEM PENERANGAN", '-', COLOR_YELLOW);
    cout << "\n";
    
    printTableRow("Jenis Lampu", lampu.jenisLampu);
    printTableRow("Efikasi Lampu", lampu.efikasi, "lm/W");
    printTableRow("Faktor Daya", lampu.faktorDaya, "");
    printTableRow("Daya per Lampu", lampu.wattPerLampu, "W");
    printTableRow("Lumen per Lampu", lampu.lumenPerLampu, "lm");
    printTableRow("Jumlah Lampu", hasil.jumlahLampu, "buah");
    printTableRow("Total Daya", hasil.jumlahLampu * lampu.wattPerLampu, "W");
    printTableRow("Total VA", (hasil.jumlahLampu * lampu.wattPerLampu) / lampu.faktorDaya, "VA");
    
    // ===== SECTION 4: TECHNICAL RECOMMENDATIONS =====
    printSubHeader("REKOMENDASI TEKNIS", '-', COLOR_YELLOW);
    cout << "\n";
    
    printTableRow("Tinggi Pemasangan", hasil.tinggiPemasangan, "m");
    printTableRow("Jarak Antar Lampu", hasil.jarakAntarLampu, "m");
    printTableRow("Jarak ke Dinding", hasil.jarakAntarLampu / 2, "m");
    
    // ===== SECTION 5: ENERGY CONSUMPTION =====
    printSubHeader("ANALISIS KONSUMSI ENERGI", '-', COLOR_YELLOW);
    cout << "\n";
    
    double jamPerBulan = penggunaan.jamPerHari * penggunaan.hariPerBulan;
    hasil.konsumsiBulanan = (hasil.totalWatt * jamPerBulan) / 1000.0;
    hasil.biayaBulanan = hasil.konsumsiBulanan * penggunaan.tarifListrik;
    hasil.konsumsiTahunan = hasil.konsumsiBulanan * 12;
    hasil.biayaTahunan = hasil.biayaBulanan * 12;
    
    printTableRow("Jam Penggunaan/Bulan", jamPerBulan, "jam");
    printTableRow("Konsumsi/Bulan", hasil.konsumsiBulanan, "kWh");
    printTableRow("Biaya/Bulan", hasil.biayaBulanan, "Rp");
    printTableRow("Konsumsi/Tahun", hasil.konsumsiTahunan, "kWh");
    printTableRow("Biaya/Tahun", hasil.biayaTahunan, "Rp");
    
    cout << "\n";
    
    // ===== VISUALIZATIONS =====
    tampilkanDiagramLux(hasil.kebutuhanLux, standar[ruangan.jenisRuangan].luxMin, 
                       standar[ruangan.jenisRuangan].luxMax);
    
    tampilkanPerbandinganEfisiensi(lampu, hasil.biayaTahunan);
    
    // ===== TIPS SECTION =====
    printSubHeader("TIPS PENGHEMATAN ENERGI", '-', COLOR_YELLOW);
    cout << "\n";
    
    printBulletPoint("Gunakan lampu dengan efikasi > 100 lm/W untuk penghematan maksimal", COLOR_WHITE);
    printBulletPoint("Pilih lampu dengan faktor daya > 0.9 untuk efisiensi daya", COLOR_WHITE);
    printBulletPoint("Gunakan sensor gerak di area yang jarang digunakan", COLOR_WHITE);
    printBulletPoint("Bersihkan lampu dan reflektor secara berkala", COLOR_WHITE);
    printBulletPoint("Manfaatkan pencahayaan alami di siang hari", COLOR_WHITE);
    
    cout << "\n";
}

void tampilkanRincianPerRuangan(DataBangunan &bangunan, int lantai, int ruanganIdx, 
                               StandarPenerangan standar[], MaterialDinding material[]) {
    clearScreen();
    printHeader("DETAIL RUANGAN", '=', COLOR_CYAN);
    
    setColor(COLOR_MAGENTA);
    cout << " [Lantai " << (lantai + 1) << "] - [Ruangan " << (ruanganIdx + 1) << "]: " 
         << bangunan.ruangan[lantai][ruanganIdx]->namaRuangan << "\n\n";
    resetColor();
    
    // Tampilkan hasil perhitungan untuk ruangan ini
    tampilkanHasilPerhitungan(
        *(bangunan.hasil[lantai][ruanganIdx]),
        *(bangunan.ruangan[lantai][ruanganIdx]),
        *(bangunan.lampu[lantai][ruanganIdx]),
        *(bangunan.penggunaan[lantai][ruanganIdx]),
        standar,
        material
    );
    
    cout << "\n";
    setColor(COLOR_WHITE);
    cout << " Tekan Enter untuk kembali...";
    cin.get();
    cin.get();
}

void tampilkanMenuUtama() {
    clearScreen();
    
    setColor(COLOR_MAGENTA);
    cout << "\n";
    for(int i = 0; i < 60; i++) cout << "*";
    cout << "\n";
    cout << "              KALKULATOR PENERANGAN RUANGAN              \n";
    cout << "                       Kelompok 6                        \n";
    cout << "            1. Gholi Kukuh Mustari (1501625053)          \n";
    cout << "            2. Derhans Gading Ardana (1501625072)        \n";
    cout << "            3. Mochamad Rafly Pratama (1501625104)       \n";
    for(int i = 0; i < 60; i++) cout << "*";
    cout << "\n\n";
    
    setColor(COLOR_CYAN);
    cout << "       ";
    for(int i = 0; i < 46; i++) cout << "=";
    cout << "\n";
    cout << "       |                                           |\n";
    cout << "       |          1. UTAMA                         |\n";
    cout << "       |          2. HITUNG SATU RUANGAN           |\n";
    cout << "       |          3. HITUNG SELURUH BANGUNAN       |\n";
    cout << "       |          4. PANDUAN                       |\n";
    cout << "       |          5. KALKULATOR BIAYA              |\n";
    cout << "       |          6. KELUAR                        |\n";
    cout << "       |                                           |\n";
    cout << "       ";
    for(int i = 0; i < 46; i++) cout << "=";
    cout << "\n\n";
    
    setColor(COLOR_YELLOW);
    cout << " Pilih menu (1-6): ";
    setColor(COLOR_WHITE);
}

void tampilkanPanduan() {
    clearScreen();
    printHeader("PANDUAN PENGGUNAAN", '=', COLOR_CYAN);
    
    setColor(COLOR_WHITE);
    cout << " Program ini membantu Anda menghitung kebutuhan penerangan\n";
    cout << " ruangan berdasarkan standar SNI 03-6577-2001.\n\n";
    
    printSubHeader("LANGKAH-LANGKAH PERHITUNGAN", '-', COLOR_YELLOW);
    cout << "\n";
    
    setColor(COLOR_GREEN);
    cout << " 1. ";
    setColor(COLOR_WHITE);
    cout << "Input Data Ruangan\n";
    printBulletPoint("Masukkan dimensi ruangan (panjang, lebar, tinggi)", COLOR_WHITE);
    printBulletPoint("Pilih jenis ruangan sesuai fungsi", COLOR_WHITE);
    printBulletPoint("Pilih warna dinding berdasarkan reflektansi", COLOR_WHITE);
    
    setColor(COLOR_GREEN);
    cout << "\n 2. ";
    setColor(COLOR_WHITE);
    cout << "Spesifikasi Lampu\n";
    printBulletPoint("Pilih jenis lampu (LED Ekonomi/Standar/Premium)", COLOR_WHITE);
    printBulletPoint("Masukkan spesifikasi teknis lampu", COLOR_WHITE);
    
    setColor(COLOR_GREEN);
    cout << "\n 3. ";
    setColor(COLOR_WHITE);
    cout << "Data Penggunaan\n";
    printBulletPoint("Masukkan pola penggunaan harian/bulanan", COLOR_WHITE);
    printBulletPoint("Masukkan tarif listrik", COLOR_WHITE);
    
    setColor(COLOR_GREEN);
    cout << "\n 4. ";
    setColor(COLOR_WHITE);
    cout << "Hasil & Analisis\n";
    printBulletPoint("Dapatkan rekomendasi jumlah lampu", COLOR_WHITE);
    printBulletPoint("Lihat analisis biaya operasional", COLOR_WHITE);
    printBulletPoint("Dapatkan rekomendasi penempatan", COLOR_WHITE);
    
    printSubHeader("STANDAR LUX YANG DIANJURKAN", '-', COLOR_YELLOW);
    cout << "\n";
    
    setColor(COLOR_WHITE);
    cout << " Berdasarkan SNI 03-6577-2001:\n\n";
    
    setColor(COLOR_YELLOW);
    cout << " Ruang Tamu     : 150-300 lux\n";
    cout << " Kamar Tidur   : 100-200 lux\n";
    cout << " Dapur         : 300-500 lux\n";
    cout << " Kantor        : 500-750 lux\n";
    cout << " Ruang Baca    : 500-1000 lux\n";
    cout << " Retail        : 750-1500 lux\n";
    
    cout << "\n";
    setColor(COLOR_WHITE);
    cout << " Tekan Enter untuk kembali...";
    cin.get();
}

void kalkulatorBiaya() {
    clearScreen();
    printHeader("KALKULATOR BIAYA CEPAT", '=', COLOR_CYAN);
    
    setColor(COLOR_WHITE);
    cout << " Kalkulator ini membantu memperkirakan biaya operasional\n";
    cout << " sistem penerangan berdasarkan penggunaan.\n\n";
    
    double totalWatt = validasiInput(" Total daya sistem (Watt): ", 10, 1000000);
    double jamPerHari = validasiInput(" Jam penggunaan per hari: ", 0, 24);
    double tarifListrik = validasiInput(" Tarif listrik (Rp/kWh): ", 500, 5000);
    
    double konsumsiHarian = (totalWatt * jamPerHari) / 1000;
    double konsumsiBulanan = konsumsiHarian * 30;
    double konsumsiTahunan = konsumsiBulanan * 12;
    
    double biayaHarian = konsumsiHarian * tarifListrik;
    double biayaBulanan = konsumsiBulanan * tarifListrik;
    double biayaTahunan = konsumsiTahunan * tarifListrik;
    
    printSubHeader("HASIL PERHITUNGAN", '-', COLOR_YELLOW);
    cout << "\n";
    
    printTableRow("Konsumsi Harian", konsumsiHarian, "kWh");
    cout << "  Biaya Harian          : Rp " << fixed << setprecision(0) << biayaHarian << "\n";
    printTableRow("Konsumsi Bulanan", konsumsiBulanan, "kWh");
    cout << "  Biaya Bulanan         : Rp " << fixed << setprecision(0) << biayaBulanan << "\n";
    printTableRow("Konsumsi Tahunan", konsumsiTahunan, "kWh");
    cout << "  Biaya Tahunan         : Rp " << fixed << setprecision(0) << biayaTahunan << "\n";
    
    cout << fixed << setprecision(2);
    cout << "\n";
    printSubHeader("TIPS PENGHEMATAN", '-', COLOR_YELLOW);
    cout << "\n";
    
    if(biayaBulanan > 100000) {
        printWarning("Biaya bulanan Anda cukup tinggi!");
        printBulletPoint("Pertimbangkan lampu LED dengan efisiensi tinggi", COLOR_WHITE);
        printBulletPoint("Gunakan dimmer atau sensor gerak", COLOR_WHITE);
        printBulletPoint("Evaluasi pola penggunaan", COLOR_WHITE);
    } else {
        printSuccess("Biaya operasional Anda sudah efisien!");
    }
    
    cout << "\n Tekan Enter untuk kembali...";
    cin.get();
    cin.get();
}

void tampilkanRincianPerLantai(DataBangunan &bangunan, StandarPenerangan standar[], MaterialDinding material[]) {
    int pilihanLantai;
    
    clearScreen();
    printHeader("RINCIAN PER LANTAI", '=', COLOR_CYAN);
    
    // Tampilkan daftar lantai
    for (int lantai = 0; lantai < bangunan.jumlahLantai; lantai++) {
        setColor(COLOR_YELLOW);
        cout << " " << (lantai + 1) << ". Lantai " << (lantai + 1);
        setColor(COLOR_WHITE);
        cout << " - " << bangunan.jumlahRuanganPerLantai[lantai] << " ruangan\n";
    }
    
    cout << "\n";
    pilihanLantai = validasiInputInt(" Pilih lantai (1-", 1, bangunan.jumlahLantai) - 1;
    
    int pilihanMenu;
    
    do {
        clearScreen();
        printHeader("RINCIAN LANTAI", '=', COLOR_BLUE);
        cout << (pilihanLantai + 1);
        
        double totalLantaiWatt = 0;
        double totalLantaiBiaya = 0;
        int totalLantaiLampu = 0;
        
        // Tampilkan tabel ringkasan ruangan di lantai ini
        setColor(COLOR_WHITE);
        cout << "\n " << left << setw(5) << "No";
        cout << setw(25) << "Nama Ruangan";
        cout << setw(15) << "Jenis";
        cout << setw(15) << "Luas (m²)";
        cout << setw(15) << "Lampu";
        cout << setw(15) << "Daya (W)";
        cout << setw(15) << "Biaya/Bulan";
        cout << "\n";
        for (int i = 0; i < 100; i++) cout << "-";
        cout << "\n";
        
        for (int ruanganIdx = 0; ruanganIdx < bangunan.jumlahRuanganPerLantai[pilihanLantai]; ruanganIdx++) {
            setColor(COLOR_CYAN);
            cout << " " << left << setw(5) << (ruanganIdx + 1);
            setColor(COLOR_WHITE);
            cout << setw(25) << bangunan.ruangan[pilihanLantai][ruanganIdx]->namaRuangan;
            cout << setw(15) << standar[bangunan.ruangan[pilihanLantai][ruanganIdx]->jenisRuangan].nama;
            cout << setw(15) << fixed << setprecision(1) << bangunan.hasil[pilihanLantai][ruanganIdx]->luas;
            cout << setw(15) << bangunan.hasil[pilihanLantai][ruanganIdx]->jumlahLampu;
            cout << setw(15) << fixed << setprecision(0) << bangunan.hasil[pilihanLantai][ruanganIdx]->totalWatt;
            setColor(COLOR_YELLOW);
            cout << "Rp " << setw(12) << fixed << setprecision(0) << bangunan.hasil[pilihanLantai][ruanganIdx]->biayaBulanan;
            resetColor();
            cout << "\n";
            
            totalLantaiWatt += bangunan.hasil[pilihanLantai][ruanganIdx]->totalWatt;
            totalLantaiBiaya += bangunan.hasil[pilihanLantai][ruanganIdx]->biayaBulanan;
            totalLantaiLampu += bangunan.hasil[pilihanLantai][ruanganIdx]->jumlahLampu;
        }
        
        for (int i = 0; i < 100; i++) cout << "=";
        cout << "\n";
        
        setColor(COLOR_GREEN);
        cout << " " << left << setw(5) << "TOTAL";
        cout << setw(25) << "";
        cout << setw(15) << "";
        cout << setw(15) << "";
        cout << setw(15) << totalLantaiLampu;
        cout << setw(15) << fixed << setprecision(0) << totalLantaiWatt;
        cout << "Rp " << setw(12) << fixed << setprecision(0) << totalLantaiBiaya;
        cout << "\n";
        resetColor();
        
        cout << "\n";
        setColor(COLOR_CYAN);
        cout << " Opsi:\n";
        setColor(COLOR_WHITE);
        cout << "  1. Lihat detail ruangan tertentu\n";
        cout << "  2. Kembali ke daftar lantai\n";
        cout << "  3. Kembali ke menu utama\n";
        cout << " Pilih (1-3): ";
        
        cin >> pilihanMenu;
        cin.ignore();
        
        if(pilihanMenu == 1) {
            int pilihanRuangan;
            cout << " Masukkan nomor ruangan (1-" << bangunan.jumlahRuanganPerLantai[pilihanLantai] << "): ";
            cin >> pilihanRuangan;
            
            if(pilihanRuangan >= 1 && pilihanRuangan <= bangunan.jumlahRuanganPerLantai[pilihanLantai]) {
                tampilkanRincianPerRuangan(bangunan, pilihanLantai, pilihanRuangan-1, standar, material);
            } else {
                printError("Nomor ruangan tidak valid!");
                delay(1000);
            }
        }
        
    } while(pilihanMenu == 1);
}

// ============================================
// REPORT FUNCTIONS
// ============================================

void simpanLaporan(HasilPerhitungan hasil, DataRuangan ruangan,
                  SpesifikasiLampu lampu, DataPenggunaan penggunaan,
                  StandarPenerangan standar[], MaterialDinding material[]) {
    
    clearScreen();
    printHeader("SIMPAN LAPORAN", '=', COLOR_CYAN);
    
    char namaFile[100];
    setColor(COLOR_WHITE);
    cout << " Masukkan nama file untuk laporan (contoh: laporan_ruangan): ";
    setColor(COLOR_YELLOW);
    cin.getline(namaFile, 100);
    
    if(strlen(namaFile) == 0) {
        strcpy(namaFile, "laporan_penerangan");
    }
    
    strcat(namaFile, ".txt");
    
    ofstream file(namaFile);
    if(!file) {
        printError("Gagal membuat file!");
        return;
    }
    
    file << fixed << setprecision(2);
    file << "===================================================\n";
    file << "           LAPORAN PERHITUNGAN PENERANGAN          \n";
    file << "===================================================\n\n";
    
    file << "Tanggal: " << __DATE__ << " " << __TIME__ << "\n";
    file << "Nama Ruangan: " << ruangan.namaRuangan << "\n\n";
    
    file << "DATA RUANGAN\n";
    file << "------------\n";
    file << "Ukuran: " << ruangan.panjang << "m x " << ruangan.lebar << "m x " 
         << ruangan.tinggi << "m\n";
    file << "Luas: " << hasil.luas << " m2\n";
    file << "Jenis: " << standar[ruangan.jenisRuangan].nama << "\n";
    file << "Warna Dinding: " << material[ruangan.warnaDinding].nama << "\n\n";
    
    file << "SPESIFIKASI LAMPU\n";
    file << "-----------------\n";
    file << "Jenis: " << lampu.jenisLampu << "\n";
    file << "Efikasi: " << lampu.efikasi << " lm/W\n";
    file << "Faktor Daya: " << lampu.faktorDaya << "\n";
    file << "Daya per Lampu: " << lampu.wattPerLampu << " W\n\n";
    
    file << "HASIL PERHITUNGAN\n";
    file << "-----------------\n";
    file << "Kebutuhan Lux: " << hasil.kebutuhanLux << " lux\n";
    file << "Total Lumen: " << hasil.totalLumen << " lm\n";
    file << "Jumlah Lampu: " << hasil.jumlahLampu << " buah\n";
    file << "Total Daya: " << (hasil.jumlahLampu * lampu.wattPerLampu) << " W\n\n";
    
    file << "ANALISIS BIAYA\n";
    file << "--------------\n";
    file << "Konsumsi Bulanan: " << hasil.konsumsiBulanan << " kWh\n";
    file << "Biaya Bulanan: Rp " << hasil.biayaBulanan << "\n";
    file << "Biaya Tahunan: Rp " << hasil.biayaTahunan << "\n\n";
    
    file << "REKOMENDASI\n";
    file << "-----------\n";
    file << "1. Tinggi Pemasangan: " << hasil.tinggiPemasangan << " m\n";
    file << "2. Jarak Antar Lampu: " << hasil.jarakAntarLampu << " m\n";
    file << "3. Gunakan lampu dengan efikasi tinggi untuk penghematan\n\n";
    
    file << "===================================================\n";
    file << "                 END OF REPORT                    \n";
    file << "===================================================\n";
    
    file.close();
    
    printSuccess("Laporan berhasil disimpan!");
    cout << "\n";
}

void simpanLaporanBangunan(DataBangunan &bangunan, StandarPenerangan standar[], MaterialDinding material[]) {
    clearScreen();
    printHeader("SIMPAN LAPORAN BANGUNAN", '=', COLOR_CYAN);
    
    char namaFile[100];
    setColor(COLOR_WHITE);
    cout << " Masukkan nama file untuk laporan bangunan: ";
    setColor(COLOR_YELLOW);
    cin.getline(namaFile, 100);
    
    if(strlen(namaFile) == 0) {
        strcpy(namaFile, "laporan_bangunan");
    }
    
    strcat(namaFile, ".txt");
    
    ofstream file(namaFile);
    if(!file) {
        printError("Gagal membuat file!");
        return;
    }
    
    // Hitung total
    double totalWatt = 0;
    double totalBiayaBulanan = 0;
    double totalBiayaTahunan = 0;
    int totalLampu = 0;
    int totalRuangan = 0;
    
    for(int lantai = 0; lantai < bangunan.jumlahLantai; lantai++) {
        for(int ruanganIdx = 0; ruanganIdx < bangunan.jumlahRuanganPerLantai[lantai]; ruanganIdx++) {
            totalWatt += bangunan.hasil[lantai][ruanganIdx]->totalWatt;
            totalLampu += bangunan.hasil[lantai][ruanganIdx]->jumlahLampu;
            totalBiayaBulanan += bangunan.hasil[lantai][ruanganIdx]->biayaBulanan;
            totalBiayaTahunan += bangunan.hasil[lantai][ruanganIdx]->biayaTahunan;
            totalRuangan++;
        }
    }
    
    file << fixed << setprecision(2);
    file << "===================================================\n";
    file << "           LAPORAN PERHITUNGAN BANGUNAN           \n";
    file << "===================================================\n\n";
    
    file << "Tanggal: " << __DATE__ << " " << __TIME__ << "\n";
    file << "Jumlah Lantai: " << bangunan.jumlahLantai << "\n";
    file << "Total Ruangan: " << totalRuangan << "\n\n";
    
    file << "SUMMARY BANGUNAN\n";
    file << "----------------\n";
    file << "Total Daya: " << totalWatt << " W\n";
    file << "Total Lampu: " << totalLampu << " buah\n";
    file << "Total Biaya/Bulan: Rp " << totalBiayaBulanan << "\n";
    file << "Total Biaya/Tahun: Rp " << totalBiayaTahunan << "\n\n";
    
    // Detail per lantai
    for(int lantai = 0; lantai < bangunan.jumlahLantai; lantai++) {
        file << "LANTAI " << (lantai + 1) << " - " << bangunan.jumlahRuanganPerLantai[lantai] << " RUANGAN\n";
        file << "===================================================\n";
        
        double lantaiWatt = 0;
        double lantaiBiaya = 0;
        int lantaiLampu = 0;
        
        for(int ruanganIdx = 0; ruanganIdx < bangunan.jumlahRuanganPerLantai[lantai]; ruanganIdx++) {
            file << "\nRUANGAN " << (ruanganIdx + 1) << ":\n";
            file << "  Nama: " << bangunan.ruangan[lantai][ruanganIdx]->namaRuangan << "\n";
            file << "  Jenis: " << standar[bangunan.ruangan[lantai][ruanganIdx]->jenisRuangan].nama << "\n";
            file << "  Ukuran: " << bangunan.ruangan[lantai][ruanganIdx]->panjang << "m x " 
                 << bangunan.ruangan[lantai][ruanganIdx]->lebar << "m\n";
            file << "  Luas: " << bangunan.hasil[lantai][ruanganIdx]->luas << " m²\n";
            file << "  Kebutuhan Lux: " << bangunan.hasil[lantai][ruanganIdx]->kebutuhanLux << " lux\n";
            file << "  Jumlah Lampu: " << bangunan.hasil[lantai][ruanganIdx]->jumlahLampu << " buah\n";
            file << "  Daya Total: " << bangunan.hasil[lantai][ruanganIdx]->totalWatt << " W\n";
            file << "  Biaya/Bulan: Rp " << bangunan.hasil[lantai][ruanganIdx]->biayaBulanan << "\n";
            file << "  Biaya/Tahun: Rp " << bangunan.hasil[lantai][ruanganIdx]->biayaTahunan << "\n";
            
            lantaiWatt += bangunan.hasil[lantai][ruanganIdx]->totalWatt;
            lantaiBiaya += bangunan.hasil[lantai][ruanganIdx]->biayaBulanan;
            lantaiLampu += bangunan.hasil[lantai][ruanganIdx]->jumlahLampu;
        }
        
        file << "\nTOTAL LANTAI " << (lantai + 1) << ":\n";
        file << "  Total Daya: " << lantaiWatt << " W\n";
        file << "  Total Lampu: " << lantaiLampu << " buah\n";
        file << "  Total Biaya/Bulan: Rp " << lantaiBiaya << "\n";
        file << "  Total Biaya/Tahun: Rp " << (lantaiBiaya * 12) << "\n\n";
    }
    
    file << "REKOMENDASI TEKNIS\n";
    file << "------------------\n";
    file << "1. Pertimbangkan penggunaan MCB terpisah per lantai\n";
    file << "2. Gunakan sistem kontrol terpusat untuk efisiensi\n";
    file << "3. Pertimbangkan solar panel untuk mengurangi biaya listrik\n";
    file << "4. Lakukan audit energi berkala setiap 6 bulan\n\n";
    
    file << "===================================================\n";
    file << "                 END OF REPORT                    \n";
    file << "===================================================\n";
    
    file.close();
    
    printSuccess("Laporan bangunan berhasil disimpan!");
    delay(1500);
}

// ============================================
// FUNGSI BARU: LANGSUNG PILIH MENU 2 ATAU 3
// ============================================

void langsungPilihMenu(StandarPenerangan standarLux[], MaterialDinding materialDinding[], DataBangunan &bangunan) {
    clearScreen();
    printHeader("SELAMAT DATANG", '=', COLOR_YELLOW);
    
    setColor(COLOR_WHITE);
    cout << " Program Kalkulator Penerangan Ruangan membantu Anda:\n\n";
    
    printBulletPoint("Menghitung kebutuhan lampu berdasarkan standar SNI", COLOR_WHITE);
    printBulletPoint("Menghitung kebutuhan untuk bangunan multi-lantai", COLOR_WHITE);
    printBulletPoint("Menganalisis konsumsi energi dan biaya listrik", COLOR_WHITE);
    printBulletPoint("Memberikan rekomendasi penempatan lampu", COLOR_WHITE);
    printBulletPoint("Membandingkan efisiensi berbagai jenis lampu", COLOR_WHITE);
    
    cout << "\n";
    printInfo("Pilih menu 2 untuk hitung satu ruangan");
    printInfo("Pilih menu 3 untuk hitung seluruh bangunan");
    cout << "\n";
    printInfo("Atau pilih 0 untuk kembali ke menu utama");
    
    cout << "\n";
    setColor(COLOR_YELLOW);
    cout << " Pilih menu (0, 2, atau 3): ";
    setColor(COLOR_WHITE);
    
    char pilihan = getch();
    cout << pilihan << endl;
    
    switch(pilihan) {
        case '0':
            return; // Kembali ke menu utama
        
        case '2': {
            // Perhitungan satu ruangan
            cin.ignore(); // Clear buffer
            DataRuangan ruangan = inputDataRuangan(standarLux, materialDinding);
            SpesifikasiLampu lampu = inputSpesifikasiLampu();
            DataPenggunaan penggunaan = inputDataPenggunaan();
            
            HasilPerhitungan hasil = hitungKebutuhanPenerangan(
                ruangan, standarLux, materialDinding, lampu);
            
            // Hitung biaya
            double jamPerBulan = penggunaan.jamPerHari * penggunaan.hariPerBulan;
            hasil.konsumsiBulanan = (hasil.totalWatt * jamPerBulan) / 1000.0;
            hasil.biayaBulanan = hasil.konsumsiBulanan * penggunaan.tarifListrik;
            hasil.konsumsiTahunan = hasil.konsumsiBulanan * 12;
            hasil.biayaTahunan = hasil.biayaBulanan * 12;
            
            tampilkanHasilPerhitungan(hasil, ruangan, lampu, penggunaan, 
                                     standarLux, materialDinding);
            
            // Ask to save report
            cout << "\n";
            setColor(COLOR_WHITE);
            cout << " Apakah Anda ingin menyimpan laporan? (y/n): ";
            char simpan;
            cin >> simpan;
            cin.ignore();
            
            if(tolower(simpan) == 'y') {
                simpanLaporan(hasil, ruangan, lampu, penggunaan, standarLux, materialDinding);
            }
            
            printInfo("Tekan Enter untuk kembali ke menu utama...");
            cin.get();
            break;
        }
        
        case '3': {  // Hitung seluruh bangunan
            cin.ignore(); // Clear buffer
            inputDataBangunan(bangunan, standarLux, materialDinding);
            hitungTotalBangunan(bangunan);
            
            // Tampilkan opsi tambahan
            cout << "\n";
            setColor(COLOR_WHITE);
            cout << " Opsi Tambahan:\n";
            cout << " 1. Lihat rincian per lantai\n";
            cout << " 2. Simpan laporan\n";
            cout << " 3. Kembali ke menu utama\n";
            cout << " Pilih (1-3): ";
            
            char opsi = getch();
            cout << opsi << endl;
            
            if(opsi == '1') {
                tampilkanRincianPerLantai(bangunan, standarLux, materialDinding);
            } else if(opsi == '2') {
                cin.ignore(); // Clear buffer
                simpanLaporanBangunan(bangunan, standarLux, materialDinding);
            }
            
            break;
        }
        
        default:
            printError("Pilihan tidak valid!");
            delay(1000);
            langsungPilihMenu(standarLux, materialDinding, bangunan);
            break;
    }
}

// ============================================
// MAIN FUNCTION - DIMODIFIKASI
// ============================================

int main() {
    SetConsoleTitle("Kalkulator Penerangan Ruangan - Kelompok 6");
    
    // Initialize data
    StandarPenerangan standarLux[8];
    MaterialDinding materialDinding[5];
    
    inisialisasiStandar(standarLux);
    inisialisasiMaterial(materialDinding);
    
    char pilihan;
    DataBangunan bangunan;
    
    do {
        tampilkanMenuUtama();
        
        // Gunakan getch() untuk membaca karakter tanpa Enter
        pilihan = getch();
        cout << pilihan << endl; // Tampilkan pilihan yang dipilih
        
        switch(pilihan) {
            case '1': {
                // Langsung pilih menu 2 atau 3 dari sini
                langsungPilihMenu(standarLux, materialDinding, bangunan);
                break;
            }
            
            case '2': {
                // Perhitungan satu ruangan
                cin.ignore(); // Clear buffer
                DataRuangan ruangan = inputDataRuangan(standarLux, materialDinding);
                SpesifikasiLampu lampu = inputSpesifikasiLampu();
                DataPenggunaan penggunaan = inputDataPenggunaan();
                
                HasilPerhitungan hasil = hitungKebutuhanPenerangan(
                    ruangan, standarLux, materialDinding, lampu);
                
                // Hitung biaya
                double jamPerBulan = penggunaan.jamPerHari * penggunaan.hariPerBulan;
                hasil.konsumsiBulanan = (hasil.totalWatt * jamPerBulan) / 1000.0;
                hasil.biayaBulanan = hasil.konsumsiBulanan * penggunaan.tarifListrik;
                hasil.konsumsiTahunan = hasil.konsumsiBulanan * 12;
                hasil.biayaTahunan = hasil.biayaBulanan * 12;
                
                tampilkanHasilPerhitungan(hasil, ruangan, lampu, penggunaan, 
                                         standarLux, materialDinding);
                
                // Ask to save report
                cout << "\n";
                setColor(COLOR_WHITE);
                cout << " Apakah Anda ingin menyimpan laporan? (y/n): ";
                char simpan;
                cin >> simpan;
                cin.ignore();
                
                if(tolower(simpan) == 'y') {
                    simpanLaporan(hasil, ruangan, lampu, penggunaan, standarLux, materialDinding);
                }
                
                printInfo("Tekan Enter untuk kembali ke menu utama...");
                cin.get();
                break;
            }
            
            case '3': {  // Hitung seluruh bangunan
                cin.ignore(); // Clear buffer
                inputDataBangunan(bangunan, standarLux, materialDinding);
                hitungTotalBangunan(bangunan);
                
                // Tampilkan opsi tambahan
                cout << "\n";
                setColor(COLOR_WHITE);
                cout << " Opsi Tambahan:\n";
                cout << " 1. Lihat rincian per lantai\n";
                cout << " 2. Simpan laporan\n";
                cout << " 3. Kembali ke menu utama\n";
                cout << " Pilih (1-3): ";
                
                char opsi = getch();
                cout << opsi << endl;
                
                if(opsi == '1') {
                    tampilkanRincianPerLantai(bangunan, standarLux, materialDinding);
                } else if(opsi == '2') {
                    cin.ignore(); // Clear buffer
                    simpanLaporanBangunan(bangunan, standarLux, materialDinding);
                }
                
                break;
            }
            
            case '4': {
                cin.ignore(); // Clear buffer
                tampilkanPanduan();
                break;
            }
            
            case '5': {
                cin.ignore(); // Clear buffer
                kalkulatorBiaya();
                break;
            }
            
            case '6': {
                clearScreen();
                printHeader("TERIMA KASIH", '=', COLOR_CYAN);
                
                setColor(COLOR_GREEN);
                cout << "\n Terima kasih telah menggunakan Kalkulator Penerangan Ruangan!\n\n";
                
                setColor(COLOR_YELLOW);
                cout << " Program ini dikembangkan berdasarkan standar SNI 03-6577-2001\n";
                cout << " untuk membantu perencanaan sistem penerangan yang efisien.\n\n";
                
                setColor(COLOR_WHITE);
                cout << " Tekan Enter untuk keluar...";
                cin.get();
                break;
            }
            
            default: {
                printError("Pilihan tidak valid!");
                delay(1000);
                break;
            }
        }
        
    } while(pilihan != '6');
    
    return 0;
}
