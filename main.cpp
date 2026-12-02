#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <vector>
#include <cstdlib>
using namespace std;

struct menuItemType {
    string menuItem;
    double menuPrice;
};

// Nuskaito meniu: eilutė "Pavadinimas,kaina"
void getData(vector<menuItemType> &menuList) {
    ifstream f("menu.txt");
    string eilute;
    while (getline(f, eilute)) {
        size_t kablelis = eilute.rfind(',');          // kablelis prieš kainą
        if (kablelis == string::npos) continue;       // tuščia/bloga eilutė
        menuItemType m;
        m.menuItem = eilute.substr(0, kablelis);
        m.menuPrice = stod(eilute.substr(kablelis + 1));
        menuList.push_back(m);
    }
}

void showMenu(const vector<menuItemType> &menuList) {
    cout << "Sveiki atvykę į restoraną „Pusryčių namai“" << endl << endl;
    for (size_t i = 0; i < menuList.size(); i++)
        cout << i + 1 << ". " << menuList[i].menuItem << "  "
             << fixed << setprecision(2) << menuList[i].menuPrice << "€" << endl;
    cout << endl << "Įveskite patiekalo numerį ir porcijų skaičių." << endl
         << "Norėdami baigti užsakymą, vietoj numerio įveskite 0." << endl;
}

void printCheck(const vector<menuItemType> &menuList, const vector<int> &kiekis) {
    ofstream f("receipt.txt");
    double suma = 0;
    ostream *kur[] = {&cout, &f};                     // ta pati sąskaita į ekraną ir failą
    for (ostream *out : kur) {
        suma = 0;
        *out << fixed << setprecision(2) << endl;
        *out << "Sveiki atvykę į restoraną „Pusryčių namai“" << endl << endl;
        for (size_t i = 0; i < menuList.size(); i++)
            if (kiekis[i] > 0) {
                double eilutesSuma = kiekis[i] * menuList[i].menuPrice;
                suma += eilutesSuma;
                *out << kiekis[i] << "  " << menuList[i].menuItem << "  " << eilutesSuma << "€" << endl;
            }
        *out << endl << "Tarpinė suma: " << suma << "€" << endl
             << "Mokesčiai (21%): " << suma * 0.21 << "€" << endl
             << "Galutinė suma: " << suma * 1.21 << "€" << endl;
    }
}

int main() {
    system("chcp 65001 > nul");
    vector<menuItemType> menuList;
    getData(menuList);
    if (menuList.empty()) { cout << "Nepavyko nuskaityti menu.txt" << endl; return 1; }
    showMenu(menuList);

    int n = menuList.size(), nr, porcijos;
    vector<int> kiekis(n, 0);
    while (true) {
        cout << "Patiekalo numeris (0 - baigti): ";
        if (!(cin >> nr) || nr < 0 || nr > n) {
            if (cin.eof()) break;
            cin.clear(); cin.ignore(1000, '\n');
            cout << "Klaida: numeris turi būti nuo 0 iki " << n << "." << endl;
            continue;
        }
        if (nr == 0) break;
        cout << "Porcijų skaičius: ";
        if (!(cin >> porcijos) || porcijos < 1) {
            cin.clear(); cin.ignore(1000, '\n');
            cout << "Klaida: porcijų skaičius turi būti sveikas skaičius, bent 1." << endl;
            continue;
        }
        kiekis[nr - 1] += porcijos;
    }
    printCheck(menuList, kiekis);
}