#include<iostream>
#include <cmath>
#include <iomanip>
using namespace std;

const int MAXN = 20;

double evaluate(const double coef[], int degree, double x) {
    double r = 0;
    for (int i = degree; i >= 0; i--)
        r = r * x + coef[i];
    return r;
}

int derive(const double coef[], int degree, double d[]) {
    if (degree == 0) {
        d[0] = 0;
        return 0;
    }
    for (int i = 1; i <= degree; i++)
        d[i - 1] = i * coef[i];
    return degree - 1;
}

void printPoly(const double coef[], int degree) {
    bool first = true;
    for (int i = degree; i >= 0; i--) {
        double c = coef[i];
        if (c == 0) continue;

        if (first) {
            if (c < 0) cout << "-";
        } else {
            cout << (c < 0 ? " - " : " + ");
        }

        double a = fabs(c);
        if (i == 0 || a != 1) cout << a;
        if (i >= 1) cout << "x";
        if (i >= 2) cout << "^" << i;
        first = false;
    }
    if (first) cout << "0";
}

void readInput(double f[], int &deg, double &a) {
    do {
        cout << "Degree of the polynomial: ";
        cin >> deg;
    } while (deg < 0 || deg >= MAXN);

    for (int i = 0; i < MAXN; i++) f[i] = 0;

    for (int i = 0; i <= deg; i++) {
        cout << "Coefficient of x^" << i << ": ";
        cin >> f[i];
    }

    cout << "Point a: ";
    cin >> a;
}

double numericDerivative(const double f[], int deg, double a, double h) {
    return (evaluate(f, deg, a + h) - evaluate(f, deg, a)) / h;
}

void printTable(const double f[], int deg, double a, double symbolic) {
    cout << left << setw(12) << "h" << setw(16) << "numeric" << "error" << endl;
    double h = 0.1;
    for (int k = 1; k <= 6; k++) {
        double num = numericDerivative(f, deg, a, h);
        double err = fabs(num - symbolic);
        cout << left << setw(12) << h << fixed << setprecision(6)
             << setw(16) << num << err << endl;
        cout.unsetf(ios::fixed);
        cout << setprecision(6);
        h /= 10;
    }
}

void printReportTable(const double f[], int deg, double a, double symbolic) {
    cout << left << setw(12) << "h" << setw(16) << "numeric"
         << setw(16) << "symbolic" << "error" << endl;
    double h = 0.1;
    for (int k = 1; k <= 6; k++) {
        double num = numericDerivative(f, deg, a, h);
        double err = fabs(num - symbolic);
        cout << left << setw(12) << h << fixed << setprecision(6)
             << setw(16) << num << setw(16) << symbolic << err << endl;
        cout.unsetf(ios::fixed);
        cout << setprecision(6);
        h /= 10;
    }
}

void showResults(const double f[], int deg, const double f1[], int deg1,
                 const double f2[], int deg2, double a) {
    cout << "f(x)   = "; printPoly(f, deg);   cout << endl;
    cout << "f'(x)  = "; printPoly(f1, deg1); cout << endl;
    cout << "f''(x) = "; printPoly(f2, deg2); cout << endl;
    cout << "f'(" << a << ") = " << evaluate(f1, deg1, a) << endl;
    cout << endl;
    printTable(f, deg, a, evaluate(f1, deg1, a));
}

void tangentLine(const double f[], int deg, double a, double slope) {
    double b = evaluate(f, deg, a) - slope * a;
    double line[2] = {b, slope};
    cout << "Tangent line at x = " << a << " :  y = ";
    printPoly(line, 1);
    cout << endl;
}

void bestH(const double f[], int deg, double a, double symbolic) {
    double h = 0.1, bestHval = h, bestErr = 1e300;
    cout << left << setw(12) << "h" << "error" << endl;
    for (int k = 1; k <= 15; k++) {
        double err = fabs(numericDerivative(f, deg, a, h) - symbolic);
        cout << left << setw(12) << h << scientific << setprecision(3) << err << endl;
        cout.unsetf(ios::scientific);
        cout << setprecision(6);
        if (err < bestErr) { bestErr = err; bestHval = h; }
        h /= 10;
    }
    cout << "\nSmallest error = " << scientific << setprecision(3) << bestErr
         << " at h = " << defaultfloat << setprecision(6) << bestHval << endl;
cout << "\nWhy does the error grow again after that?\n"
         << "- Truncation error ~ (h/2)*f''(a): the formula is only an approximation,\n"
         << "  and this error gets SMALLER when h gets smaller.\n"
         << "- Round-off error ~ eps/h: the computer stores only about 16 digits.\n"
         << "  When h is tiny, f(a+h) and f(a) are almost equal, the subtraction loses\n"
         << "  digits, and dividing by a tiny h magnifies the loss (error gets BIGGER).\n"
         << "- The best h is where the two errors balance, near sqrt(1e-16) = 1e-8.\n";
}

int main() {
    double f[MAXN], f1[MAXN] = {0}, f2[MAXN] = {0};
    int deg, deg1, deg2;
    double a;

    readInput(f, deg, a);
    deg1 = derive(f, deg, f1);
    deg2 = derive(f1, deg1, f2);
    cout << endl;
    showResults(f, deg, f1, deg1, f2, deg2, a);

    int choice;
    do {
        cout << "\n===== Menu =====\n"
             << "1) Enter a new function\n"
             << "2) Show f, f', f'' and the table again\n"
             << "3) Report table (with symbolic column)\n"
             << "4) Tangent line at a\n"
             << "5) Best h (smallest error)\n"
             << "0) Exit\n"
             << "Choice: ";
        cin >> choice;
        cout << endl;

        switch (choice) {
        case 1:
            readInput(f, deg, a);
            deg1 = derive(f, deg, f1);
            deg2 = derive(f1, deg1, f2);
            cout << endl;
            showResults(f, deg, f1, deg1, f2, deg2, a);
            break;
        case 2:
            showResults(f, deg, f1, deg1, f2, deg2, a);
            break;
        case 3:
            printReportTable(f, deg, a, evaluate(f1, deg1, a));
            break;
        case 4:
            tangentLine(f, deg, a, evaluate(f1, deg1, a));
            break;
        case 5:
            bestH(f, deg, a, evaluate(f1, deg1, a));
            break;
        case 0:
            break;
        default:
            cout << "Invalid choice.\n";
        }
    } while (choice != 0);

    return 0;
}
