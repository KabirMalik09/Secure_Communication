#include <iostream>
#include <string>
using namespace std;

class FiniteField8 {
private:
    static const int DIM = 8;             
    static const int MOD_POLY = 0b1011;  
    int sumTbl[DIM][DIM];
    int prodTbl[DIM][DIM];

public:
    FiniteField8() { buildTables(); }

    int sum(int u, int v) { return u ^ v; }

    int product(int u, int v) {
        if (u == 0 || v == 0) return 0;
        int res = 0;
        for (int k = 0; k < 3; k++) {
            if (v & (1 << k)) res ^= (u << k);
        }
        while (res >= DIM) { // reduce modulo x^3+x+1
            int deg = 0, temp = res;
            while (temp) { deg++; temp >>= 1; }
            deg--;
            res ^= (MOD_POLY << (deg - 3));
        }
        return res;
    }

    void buildTables() {
        for (int i = 0; i < DIM; i++) {
            for (int j = 0; j < DIM; j++) {
                sumTbl[i][j] = sum(i, j);
                prodTbl[i][j] = product(i, j);
            }
        }
    }

    string polyForm(int n) {
        if (n == 0) return "0";
        string rep;
        if (n & 4) rep = "x²";
        if (n & 2) rep += (rep.empty() ? "x" : "+x");
        if (n & 1) rep += (rep.empty() ? "1" : "+1");
        return rep;
    }

    void showElements() {
        cout << "Elements of GF(2³) using polynomial 1+x+x³:\n";
        cout << "Binary | Polynomial\n";
        cout << "-------|-----------\n";
        for (int i = 0; i < DIM; i++) {
            string bits;
            for (int j = 2; j >= 0; j--) bits += (i & (1 << j)) ? '1' : '0';
            cout << bits << " | " << polyForm(i) << "\n";
        }
        cout << "\n";
    }

    void showAddition() {
        cout << "Addition Table:\n  + 0 1 2 3 4 5 6 7\n";
        cout << "--------------------\n";
        for (int i = 0; i < DIM; i++) {
            cout << i << " | ";
            for (int j = 0; j < DIM; j++) cout << sumTbl[i][j] << " ";
            cout << "\n";
        }
        cout << "\n";
    }

    void showMultiplication() {
        cout << "Multiplication Table:\n  × 0 1 2 3 4 5 6 7\n";
        cout << "--------------------\n";
        for (int i = 0; i < DIM; i++) {
            cout << i << " | ";
            for (int j = 0; j < DIM; j++) cout << prodTbl[i][j] << " ";
            cout << "\n";
        }
        cout << "\n";
    }
};

int main() {
    cout << "GF(2³) with irreducible polynomial 1+x+x³\n\n";
    FiniteField8 F;
    F.showElements();
    F.showAddition();
    F.showMultiplication();
    return 0;
}
