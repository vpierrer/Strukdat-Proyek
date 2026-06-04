#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <chrono>
 
using namespace std;
 
#define MAX_LOCATIONS 50
 
struct Lokasi {
    int id;
    string nama;
};
 
struct Rute {
    int tujuan;
    float jarak;
};
 
class RouteManagerMatrix {
private:
    float adjMatrix[MAX_LOCATIONS][MAX_LOCATIONS];
    Lokasi daftarLokasi[MAX_LOCATIONS];
    int jumlahLokasi;
 
public:
    RouteManagerMatrix() {
        jumlahLokasi = 0;
        for(int i = 0; i < MAX_LOCATIONS; i++)
            for(int j = 0; j < MAX_LOCATIONS; j++)
                adjMatrix[i][j] = -1.0f;
    }
 
    void insertLokasi(string nama) {
        if (jumlahLokasi < MAX_LOCATIONS) {
            daftarLokasi[jumlahLokasi] = {jumlahLokasi, nama};
            cout << "[Matrix] Sukses: " << nama << " terdaftar (ID: " << jumlahLokasi << ")\n";
            jumlahLokasi++;
        } else {
            cout << "[Matrix] Error: Kapasitas penuh!\n";
        }
    }
 
    void insertRute(int idAsal, int idTujuan, float jarak) {
        if (idAsal < jumlahLokasi && idTujuan < jumlahLokasi) {
            adjMatrix[idAsal][idTujuan] = jarak;
            cout << "[Matrix] Sukses: Rute tersimpan.\n";
        } else {
            cout << "[Matrix] Error: ID Lokasi tidak valid!\n";
        }
    }
 
    void searchRute(int idAsal, int idTujuan) {
        if (idAsal >= jumlahLokasi || idTujuan >= jumlahLokasi) {
            cout << "[Matrix] Error: ID tidak ditemukan.\n";
            return;
        }
        auto start = chrono::high_resolution_clock::now();
        float hasil = adjMatrix[idAsal][idTujuan];
        auto end = chrono::high_resolution_clock::now();
        chrono::duration<double, nano> elapsed = end - start;
 
        if (hasil != -1.0f)
            cout << "[Matrix] Rute ditemukan. Jarak: " << hasil << " km\n";
        else
            cout << "[Matrix] Tidak ada rute langsung.\n";
        cout << "[Eksperimen] Waktu Akses Matrix: " << elapsed.count() << " ns\n";
    }
 
    void tampilkanDaftarLokasi() {
        if(jumlahLokasi == 0) return;
        cout << "\n--- Daftar ID Lokasi Tersedia (Matrix) ---\n";
        for(int i = 0; i < jumlahLokasi; i++)
            cout << i << ". " << daftarLokasi[i].nama << "\n";
    }
};
 
class RouteManagerList {
private:
    vector<Lokasi> daftarLokasi;
    vector<vector<Rute>> adjList;
 
public:
    void insertLokasi(string nama) {
        int id = daftarLokasi.size();
        daftarLokasi.push_back({id, nama});
        adjList.push_back(vector<Rute>());
        cout << "[List] Sukses: " << nama << " terdaftar (ID: " << id << ")\n";
    }
 
    void insertRute(int asal, int tujuan, float jarak) {
        if (asal >= (int)daftarLokasi.size() || tujuan >= (int)daftarLokasi.size()) {
            cout << "[List] ID tidak valid\n";
            return;
        }
        adjList[asal].push_back({tujuan, jarak});
        cout << "[List] Sukses: Rute tersimpan.\n";
    }
 
    void searchRute(int asal, int tujuan) {
        if (asal >= (int)daftarLokasi.size() || tujuan >= (int)daftarLokasi.size()) {
            cout << "[List] ID tidak ditemukan.\n";
            return;
        }
        auto start = chrono::high_resolution_clock::now();
        bool ditemukan = false;
        float jarakHasil = -1.0f;
        for (auto r : adjList[asal]) {
            if (r.tujuan == tujuan) {
                ditemukan = true;
                jarakHasil = r.jarak;
                break;
            }
        }
        auto end = chrono::high_resolution_clock::now();
        chrono::duration<double, nano> elapsed = end - start;
 
        if (ditemukan)
            cout << "[List] Rute ditemukan. Jarak: " << jarakHasil << " km\n";
        else
            cout << "[List] Tidak ada rute langsung.\n";
        cout << "[Eksperimen] Waktu Akses List: " << elapsed.count() << " ns\n";
    }
 
    void tampilkanDaftarLokasi() {
        if(daftarLokasi.empty()) return;
        cout << "\n--- Daftar ID Lokasi Tersedia (List) ---\n";
        for(const auto& lok : daftarLokasi)
            cout << lok.id << ". " << lok.nama << "\n";
    }
};
 
bool bacaDataDariFile(const string& namaFile,
                      RouteManagerMatrix& matrix,
                      RouteManagerList& list) {
    ifstream file(namaFile);
    if (!file.is_open()) {
        cout << "[File] Error: File \"" << namaFile << "\" tidak ditemukan!\n";
        return false;
    }
 
    cout << "\n[File] Membaca data dari \"" << namaFile << "\"...\n";
    string baris;
    int jumlahLokasi = 0, jumlahRute = 0;
 
    while (getline(file, baris)) {

        if (baris.empty() || baris[0] == '#') continue;
 
        istringstream iss(baris);
        string perintah;
        iss >> perintah;
 
        if (perintah == "LOKASI") {
            string nama;
            getline(iss, nama);
            // Hapus spasi di awal
            if (!nama.empty() && nama[0] == ' ')
                nama = nama.substr(1);
 
            matrix.insertLokasi(nama);
            list.insertLokasi(nama);
            jumlahLokasi++;
 
        } else if (perintah == "RUTE") {
            int asal, tujuan;
            float jarak;
            if (iss >> asal >> tujuan >> jarak) {
                matrix.insertRute(asal, tujuan, jarak);
                list.insertRute(asal, tujuan, jarak);
                jumlahRute++;
            } else {
                cout << "[File] Warning: Format RUTE tidak valid pada baris: " << baris << "\n";
            }
        } else {
            cout << "[File] Warning: Perintah tidak dikenal: " << perintah << "\n";
        }
    }
 
    file.close();
    cout << "[File] Selesai. " << jumlahLokasi << " lokasi dan "
         << jumlahRute << " rute berhasil dimuat.\n";
    return true;
}
 
int main() {
    RouteManagerMatrix sistemMatrix;
    RouteManagerList sistemList;
 
    string namaFile = "data.txt";
    bacaDataDariFile(namaFile, sistemMatrix, sistemList);
 
    int pilihan, id1, id2;
    string nama;
    float jarak;
 
    while (true) {
        cout << "\n=====================================";
        cout << "\n   LOGISTICS ROUTE MANAGEMENT (V2)  ";
        cout << "\n   (Dual Engine: Matrix & List)     ";
        cout << "\n=====================================";
        cout << "\n1. Tambah Lokasi (Ke Kedua Struktur)";
        cout << "\n2. Tambah Rute (Ke Kedua Struktur)";
        cout << "\n3. Cari Rute & Bandingkan Waktu Akses";
        cout << "\n4. Muat Ulang Data dari File";
        cout << "\n5. Keluar";
        cout << "\nPilih menu (1-5): ";
        cin >> pilihan;
 
        switch (pilihan) {
            case 1:
                cout << "Nama Lokasi: ";
                cin.ignore();
                getline(cin, nama);
                sistemMatrix.insertLokasi(nama);
                sistemList.insertLokasi(nama);
                break;
 
            case 2:
                sistemMatrix.tampilkanDaftarLokasi();
                cout << "ID Asal   : "; cin >> id1;
                cout << "ID Tujuan : "; cin >> id2;
                cout << "Jarak (km): "; cin >> jarak;
                sistemMatrix.insertRute(id1, id2, jarak);
                sistemList.insertRute(id1, id2, jarak);
                break;
 
            case 3:
                sistemMatrix.tampilkanDaftarLokasi();
                cout << "ID Asal   : "; cin >> id1;
                cout << "ID Tujuan : "; cin >> id2;
                cout << "\n--- Hasil Pengujian Performa ---\n";
                sistemMatrix.searchRute(id1, id2);
                cout << "--------------------------------\n";
                sistemList.searchRute(id1, id2);
                break;
 
            case 4: {
                cout << "Nama file (tekan Enter untuk \"data.txt\"): ";
                cin.ignore();
                getline(cin, namaFile);
                if (namaFile.empty()) namaFile = "data.txt";
                bacaDataDariFile(namaFile, sistemMatrix, sistemList);
                break;
            }
 
            case 5:
                cout << "Keluar dari sistem...\n";
                return 0;
 
            default:
                cout << "Pilihan tidak valid!\n";
        }
    }
    return 0;
}