#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip>
using namespace std;

int main() {
    cout << "============================================================\n";
    cout << "      TUGAS AKHIR PRA-UTS ALGORITMA KNAPSACK (BRUTE FORCE)\n";
    cout << "============================================================\n";
    cout << "Nama : Nidhom Maulana Adlha\n";
    cout << "NIM  : 24533878\n";
    cout << "============================================================\n\n";

    int n;
    cout << "Masukkan jumlah barang : ";
    cin >> n;

    vector<int> weight(n), value(n);

    cout << "\nMasukkan berat barang:\n";
    for (int i = 0; i < n; i++) {
        cout << "Barang ke-" << i + 1 << " : ";
        cin >> weight[i];
    }

    cout << "\nMasukkan nilai barang:\n";
    for (int i = 0; i < n; i++) {
        cout << "Barang ke-" << i + 1 << " : ";
        cin >> value[i];
    }

    int capacity;
    cout << "\nMasukkan kapasitas tas : ";
    cin >> capacity;

    cout << "\n==================== PROSES BRUTE FORCE ====================\n";
    cout << "+----+------------------------+--------------+--------------+---------------+\n";
    cout << "| No | Kombinasi Barang       | Total Berat  | Total Nilai  | Status        |\n";
    cout << "+----+------------------------+--------------+--------------+---------------+\n";

    int totalSubset = pow(2, n);
    int maxValue = 0;
    int bestSubset = 0;
    int no = 1;

    for (int i = 0; i < totalSubset; i++) {
        int totalWeight = 0;
        int totalValue = 0;

        string items = "";
        bool first = true;

        for (int j = 0; j < n; j++) {
            if (i & (1 << j)) {
                if (!first) items += "->";
                items += "B" + to_string(j + 1);
                first = false;

                totalWeight += weight[j];
                totalValue += value[j];
            }
        }

        if (items == "") items = "-";

        string status;
        if (totalWeight <= capacity) {
            status = "Valid";
            if (totalValue > maxValue) {
                maxValue = totalValue;
                bestSubset = i;
            }
        } else {
            status = "Tidak Valid";
        }

        cout << "| " << setw(2) << no++
             << " | " << setw(22) << left << items
             << "| " << setw(12) << totalWeight
             << "| " << setw(12) << totalValue
             << "| " << setw(13) << status << "|\n";

        cout << right; // reset alignment
    }

    cout << "+----+------------------------+--------------+--------------+---------------+\n";

    // HASIL OPTIMAL
    cout << "\n====================== HASIL OPTIMAL =======================\n";

    cout << "Kombinasi Terbaik : ";
    bool first = true;
    int totalWeight = 0;

    for (int j = 0; j < n; j++) {
        if (bestSubset & (1 << j)) {
            if (!first) cout << " -> ";
            cout << "Barang ke-" << j + 1;
            first = false;
            totalWeight += weight[j];
        }
    }

    if (first) cout << "-";

    cout << "\nNilai Maksimum    : " << maxValue << endl;
    cout << "Total Berat       : " << totalWeight << endl;
    cout << "Total Kombinasi   : " << totalSubset << endl;

    cout << "============================================================\n";

    return 0;
}
