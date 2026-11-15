#include <iostream>
#include <vector>
#include "gnuplot-iostream.h"
using namespace std;

int main() {
    // data jam belajar selama 5 hari
    vector<int> hari = {1, 2, 3, 4, 5};
    vector<double> jam = {3, 4.5, 2, 5, 3.5};

    // hitung rata-rata
    double total = 0;
    for (int i = 0; i < 5; i++) {
        total += jam[i];
    }
    double rata = total / 5;

    cout << "Rata-rata jam belajar: " << rata << " jam" << endl;

    // gambar grafik dan simpan ke grafik.png
    Gnuplot gp("gnuplot");
    gp << "set terminal pngcairo size 1000,700\n";
    gp << "set output 'grafik.png'\n";
    gp << "set title 'Jam Belajar Harian'\n";
    gp << "set xlabel 'Hari ke-'\n";
    gp << "set ylabel 'Jam'\n";
    gp << "set xtics 1\n";
    gp << "set grid\n";
    gp << "plot '-' with linespoints lw 2 pt 7 title 'Jam Belajar', "
       << rata << " with lines title 'Rata-rata'\n";
    gp.send1d(make_pair(hari, jam));

    return 0;
}