#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip>
using namespace std;

struct LinearModel {
    double a;
    double b;
};

// Menghitung semua total (Sigma) dengan for loop
// sx = Σx, sy = Σy, sxy = Σxy, sx2 = Σx², sy2 = Σy²
void hitungTotal(const vector<double>& x, const vector<double>& y,
                 double& sx, double& sy, double& sxy, double& sx2, double& sy2) {
    sx = 0; sy = 0; sxy = 0; sx2 = 0; sy2 = 0;
    int n = x.size();
    for (int i = 0; i < n; i++) {
        sx  += x[i];
        sy  += y[i];
        sxy += x[i] * y[i];
        sx2 += x[i] * x[i];
        sy2 += y[i] * y[i];
    }
}

// Fungsi korelasi: menghitung koefisien Pearson r
// r = [nΣxy - (Σx)(Σy)] / sqrt([nΣx² - (Σx)²][nΣy² - (Σy)²])
// Mengembalikan true jika r terdefinisi (penyebut != 0)
bool hitungKorelasi(const vector<double>& x, const vector<double>& y, double& r) {
    double sx, sy, sxy, sx2, sy2;
    hitungTotal(x, y, sx, sy, sxy, sx2, sy2);
    int n = x.size();

    double numerator   = n * sxy - sx * sy;
    double d1          = n * sx2 - sx * sx;
    double d2          = n * sy2 - sy * sy;
    double denominator = sqrt(d1 * d2);

    if (denominator == 0) {
        return false;
    }
    r = numerator / denominator;
    return true;
}

// Interpretasi nilai r
// Tanda (+/-) = arah hubungan, |r| = kekuatan hubungan linear
void interpretasiKorelasi(double r) {
    double absR = fabs(r);
    string arah;
    string kekuatan;

    if (r > 0)      arah = "POSITIF";
    else if (r < 0) arah = "NEGATIF";
    else            arah = "TIDAK ADA (r = 0)";

    if (absR >= 0.8)      kekuatan = "sangat kuat";
    else if (absR >= 0.6) kekuatan = "kuat";
    else if (absR >= 0.4) kekuatan = "sedang";
    else if (absR >= 0.2) kekuatan = "lemah";
    else                  kekuatan = "sangat lemah";

    cout << "Interpretasi    : Hubungan linear " << arah
         << " " << kekuatan << "." << endl;

    if (r > 0) {
        cout << "                  Semakin lama jam belajar (X naik), "
             << "nilai ujian (Y) cenderung naik." << endl;
    } else if (r < 0) {
        cout << "                  Jika X naik, Y cenderung turun." << endl;
    } else {
        cout << "                  Tidak tampak pola naik/turun linear yang jelas." << endl;
    }
    cout << "Catatan         : Korelasi tidak berarti sebab-akibat "
         << "(correlation != causation)." << endl;
}

// Training: mencari slope (b) dan intercept (a) dengan OLS
// b = [nΣxy - (Σx)(Σy)] / [nΣx² - (Σx)²]
// a = [Σy - bΣx] / n
LinearModel trainLinearRegression(const vector<double>& x, const vector<double>& y) {
    double sx, sy, sxy, sx2, sy2;
    hitungTotal(x, y, sx, sy, sxy, sx2, sy2);
    int n = x.size();

    LinearModel model;
    model.a = 0;
    model.b = 0;

    double d = (n * sx2) - (sx * sx);
    if (d == 0) {
        cout << "Error: ragam X = 0 (vertikal)" << endl;
        return model;
    }

    model.b = ((n * sxy) - (sx * sy)) / d;
    model.a = (sy - (model.b * sx)) / n;
    return model;
}

// Inference: menerima input X baru dan mencetak estimasi y_hat
void predict(double x, double a, double b) {
    double pred = a + (b * x);
    cout << "Prediksi y_hat(" << x << ") = " << a << " + " << b
         << "(" << x << ") = " << pred << endl;
}

int main() {
    // Struktur data: vector<double> untuk fitur X dan target Y
    vector<double> x = {1, 2, 3, 4, 5};        // Jam belajar
    vector<double> y = {55, 60, 70, 78, 85};   // Nilai ujian

    cout << fixed << setprecision(4);

    cout << "=============================================" << endl;
    cout << "  KORELASI & REGRESI LINEAR SEDERHANA" << endl;
    cout << "  Jam Belajar (X) vs Nilai Ujian (Y)" << endl;
    cout << "=============================================" << endl;

    // Tampilkan total hasil loop
    double sx, sy, sxy, sx2, sy2;
    hitungTotal(x, y, sx, sy, sxy, sx2, sy2);
    cout << setprecision(0);
    cout << "n = " << x.size() << " | Sx = " << sx << " | Sy = " << sy
         << " | Sxy = " << sxy << " | Sx2 = " << sx2 << " | Sy2 = " << sy2 << endl;
    cout << setprecision(4);

    // 1. Korelasi Pearson
    cout << "\n--- 1. KORELASI PEARSON ---" << endl;
    double r;
    if (hitungKorelasi(x, y, r)) {
        cout << "Correlation (r) : " << setprecision(6) << r << endl;
        cout << setprecision(4);
        interpretasiKorelasi(r);
    } else {
        cout << "Korelasi tidak terdefinisi" << endl;
    }

    // 2. Training model regresi
    cout << "\n--- 2. TRAINING REGRESI LINEAR ---" << endl;
    LinearModel model = trainLinearRegression(x, y);
    cout << setprecision(1);
    cout << "Slope (b)       : " << model.b << endl;
    cout << "Intercept (a)   : " << model.a << endl;
    cout << "Persamaan       : y_hat = " << model.a << " + " << model.b << "x" << endl;

    // 3. Inference dengan input X baru dari user
    cout << "\n--- 3. INFERENSI / PREDIKSI ---" << endl;
    double xBaru;
    cout << "Masukkan jam belajar baru: ";
    while (!(cin >> xBaru)) {
        if (cin.eof()) {
            cout << "\nTidak ada input." << endl;
            return 0;
        }
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Input harus berupa angka. Masukkan jam belajar baru: ";
    }
    predict(xBaru, model.a, model.b);

    cout << "=============================================" << endl;
    return 0;
}