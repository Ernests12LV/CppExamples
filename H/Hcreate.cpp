/// Hcreate.cpp
/********************************************************
H8. Dots binārs fails, kura glabājas datumi, un kura ieraksta struktūra ir sekojoša: gads (int), mēnesis (int), diena (int).
Izdrukāt informāciju divos citos teksta failos, kur tie sakārtoti attiecīgi hronoloģiski dilstoši vai augoši.
Informācijas ielasīšanai un sakārtošanas nodrošināšanai izmantot struktūru STL map vai STL list.
Papildus izveidot palīgprogrammas binārā faila izveidošanai un tā satura izdrukāšanai.
********************************************************/
/// Autors: Ernests Cers
/// Veidota: 12.05.2024.

#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

struct Date {
    int year;
    int month;
    int day;
};

int main() {
    ofstream outFile("dates.bin", ios::binary);

    if (!outFile) {
        cerr << "Neizdevās atvērt failu." << endl;
        return 1;
    }

    int n;
    cout << "Ievadiet datumu skaitu: ";
    cin >> n;

    vector<Date> dates(n);
    for (int i = 0; i < n; ++i) {
        cout << "Ievadiet gadu, mēnesi, dienu " << i + 1 << ": ";
        cin >> dates[i].year >> dates[i].month >> dates[i].day;
    }

    for (const auto& date : dates) {
        outFile.write(reinterpret_cast<const char*>(&date), sizeof(Date));
    }

    outFile.close();
    return 0;
}
