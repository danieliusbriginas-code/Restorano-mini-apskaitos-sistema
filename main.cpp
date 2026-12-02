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

int main() {
    system("chcp 65001 > nul");
    vector<menuItemType> menuList;
    getData(menuList);
    if (menuList.empty()) { cout << "Nepavyko nuskaityti menu.txt" << endl; return 1; }
    showMenu(menuList);
    return 0;
}
