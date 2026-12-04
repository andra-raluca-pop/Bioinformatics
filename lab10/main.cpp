#include <iostream>
#include <string>
#include <cmath>
using namespace std;

const double PSEUDO = 0.01;

char letters[4] = {'A', 'C', 'G', 'T'};


int index(char c) {
    if (c == 'A') return 0;
    if (c == 'C') return 1;
    if (c == 'G') return 2;
    if (c == 'T') return 3;
    return -1;
}


void probMatrix(string s, double p[4][4]) {
    int pairs[4][4] = {0};
    int count[4] = {0};
    int n = s.length();

    for (int i = 0; i < n - 1; i++) {
        int a = index(s[i]);
        int b = index(s[i + 1]);
        count[a]++;
        pairs[a][b]++;
    }

    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++) {
            if (count[i] == 0)
                p[i][j] = 0;
            else
                p[i][j] = (double)pairs[i][j] / count[i];

            if (p[i][j] == 0)
                p[i][j] = PSEUDO;
        }
}


void printMatrix(double m[4][4]) {
    cout << "        A        C        G        T\n";
    for (int i = 0; i < 4; i++) {
        cout << letters[i] << " ";
        for (int j = 0; j < 4; j++) {
            cout.width(8);
            cout << m[i][j] << " ";
        }
        cout << "\n";
    }
    cout << "\n";
}

int main() {
    string s1 = "AGCTAAGATC";
    string s2 = "CGCTACAACTGGTAC";
    string t  = "CGCTAAGATCAGCTA";
    int w = 5;   // size of window

    double p1[4][4], p2[4][4], llr[4][4];

    cout.precision(3);
    cout << fixed;

    probMatrix(s1, p1);
    probMatrix(s2, p2);

    cout << "Probability matrix for s1:\n";
    printMatrix(p1);

    cout << "Probability matrix for s2:\n";
    printMatrix(p2);


    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            llr[i][j] = log(p1[i][j] / p2[i][j]);

    cout << "LLR matrix:\n";
    printMatrix(llr);


    int tlen = t.length();
    cout << "Sliding window over t = " << t << " (window size " << w << "):\n\n";

    for (int start = 0; start + w <= tlen; start++) {
        double sum = 0;

        for (int i = start; i < start + w - 1; i++) {
            int a = index(t[i]);
            int b = index(t[i + 1]);
            sum = sum + llr[a][b];
        }

        cout << "Window " << start + 1 << ": " << t.substr(start, w) << "  score = " << sum;
        if (sum > 0)
            cout << "  -> closer to s1\n";
        else if (sum < 0)
            cout << "  -> closer to s2\n";
        else
            cout << "  -> neutral\n";
    }

    return 0;
}
