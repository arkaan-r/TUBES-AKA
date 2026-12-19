#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <cmath>
#include <iomanip>

using namespace std;

// ==========================================================
// PROYEKSI JUMLAH KUNJUNGAN WISATAWAN
// Model pertumbuhan eksponensial: P(t) = P0 * e^(r * t)
// ==========================================================

// ---------- 1. MEMBACA DATA ----------
// Membaca CSV dengan kolom: tahun,kunjungan
// Kompleksitas waktu: O(n)
bool bacaData(const string &namaFile, vector<int> &tahun, vector<double> &kunjungan) {
    ifstream file(namaFile);
    if (!file.is_open()) return false;

    string baris;
    getline(file, baris); // lewati header

    while (getline(file, baris)) {
        if (baris.empty()) continue;
        stringstream ss(baris);
        string sTahun, sKunjungan;
        getline(ss, sTahun, ',');
        getline(ss, sKunjungan, ',');
        tahun.push_back(stoi(sTahun));
        kunjungan.push_back(stod(sKunjungan));
    }
    return true;
}

// Data contoh (ganti dengan data asli dari dataset)
void dataContoh(vector<int> &tahun, vector<double> &kunjungan) {
    tahun = {2015, 2016, 2017, 2018, 2019};
    kunjungan = {10230000, 11520000, 12940000, 14300000, 16100000};
}

// ---------- 2. MENGHITUNG LAJU PERTUMBUHAN (r) ----------
// Cara 1: dari data awal dan akhir saja
//   r = ln(P_akhir / P_awal) / (t_akhir - t_awal)
// Kompleksitas waktu: O(1)
double hitungLajuSederhana(const vector<int> &tahun, const vector<double> &kunjungan) {
    int selisih = tahun.back() - tahun.front();
    return log(kunjungan.back() / kunjungan.front()) / selisih;
}

// Cara 2: regresi linear pada ln(P) terhadap t (pakai semua data)
//   ln(P) = ln(P0) + r * t
// Kompleksitas waktu: O(n)
void hitungLajuRegresi(const vector<int> &tahun, const vector<double> &kunjungan,
                       double &r, double &p0) {
    int n = tahun.size();
    double sumT = 0, sumY = 0, sumTY = 0, sumTT = 0;

    for (int i = 0; i < n; i++) {
        double t = tahun[i] - tahun[0]; // t mulai dari 0
        double y = log(kunjungan[i]);   // ln(P)
        sumT += t;
        sumY += y;
        sumTY += t * y;
        sumTT += t * t;
    }

    r = (n * sumTY - sumT * sumY) / (n * sumTT - sumT * sumT);
    double lnP0 = (sumY - r * sumT) / n;
    p0 = exp(lnP0);
}

// ---------- 3. PROYEKSI ----------
// Pakai rumus langsung: P(t) = P0 * e^(r*t)
// Kompleksitas waktu: O(1)
double proyeksiRumus(double p0, double r, int t) {
    return p0 * exp(r * t);
}

// Pakai perulangan tahun demi tahun: P(t+1) = P(t) * e^r
// Kompleksitas waktu: O(t)
double proyeksiIteratif(double p0, double r, int t) {
    double p = p0;
    double faktor = exp(r);
    for (int i = 0; i < t; i++) {
        p *= faktor;
    }
    return p;
}

// ---------- 4. EVALUASI ERROR ----------
// Mean Absolute Percentage Error. Kompleksitas: O(n)
double hitungMAPE(const vector<int> &tahun, const vector<double> &kunjungan,
                  double p0, double r) {
    double total = 0;
    int n = tahun.size();
    for (int i = 0; i < n; i++) {
        double prediksi = proyeksiRumus(p0, r, tahun[i] - tahun[0]);
        total += fabs(kunjungan[i] - prediksi) / kunjungan[i];
    }
    return total / n * 100;
}

// ---------- 5. PROGRAM UTAMA ----------
int main() {
    string namaFile = "kunjungan_wisatawan.csv"; // ganti dengan file datamu
    vector<int> tahun;
    vector<double> kunjungan;

    if (bacaData(namaFile, tahun, kunjungan)) {
        cout << "Data dibaca dari " << namaFile << endl;
    } else {
        dataContoh(tahun, kunjungan);
        cout << "File tidak ditemukan, memakai data contoh." << endl;
    }

    cout << fixed;

    cout << "\n=== DATA HISTORIS ===" << endl;
    for (size_t i = 0; i < tahun.size(); i++) {
        cout << tahun[i] << ": " << setprecision(0) << kunjungan[i] << endl;
    }

    // Hitung laju pertumbuhan
    double rSederhana = hitungLajuSederhana(tahun, kunjungan);
    double rRegresi, p0Regresi;
    hitungLajuRegresi(tahun, kunjungan, rRegresi, p0Regresi);

    cout << "\n=== LAJU PERTUMBUHAN ===" << endl;
    cout << setprecision(5);
    cout << "r (data awal-akhir) : " << rSederhana
         << " (" << setprecision(2) << rSederhana * 100 << "% per tahun)" << endl;
    cout << setprecision(5);
    cout << "r (regresi)         : " << rRegresi
         << " (" << setprecision(2) << rRegresi * 100 << "% per tahun)" << endl;

    // Evaluasi
    double mape = hitungMAPE(tahun, kunjungan, p0Regresi, rRegresi);
    cout << "MAPE model regresi  : " << mape << "%" << endl;

    // Proyeksi ke depan
    int jumlahTahunKeDepan = 5;
    cout << "\n=== PROYEKSI " << jumlahTahunKeDepan << " TAHUN KE DEPAN ===" << endl;
    for (int i = 1; i <= jumlahTahunKeDepan; i++) {
        int th = tahun.back() + i;
        int t = th - tahun.front();
        double hasil = proyeksiRumus(p0Regresi, rRegresi, t);
        double hasilIter = proyeksiIteratif(p0Regresi, rRegresi, t);
        cout << th << ": " << setprecision(0) << hasil
             << "  (iteratif: " << hasilIter << ")" << endl;
    }

    cout << "\n=== ANALISIS KOMPLEKSITAS ===" << endl;
    cout << "Baca data           : O(n)" << endl;
    cout << "Laju (awal-akhir)   : O(1)" << endl;
    cout << "Laju (regresi)      : O(n)" << endl;
    cout << "Proyeksi (rumus)    : O(1) per tahun" << endl;
    cout << "Proyeksi (iteratif) : O(t) per tahun" << endl;
    cout << "Evaluasi MAPE       : O(n)" << endl;

    return 0;
}