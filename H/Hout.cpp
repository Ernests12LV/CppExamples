/// Hout.cpp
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
    ifstream inFile("dates.bin", ios::binary);

    if (!inFile) {
        cout << "Neizdevās atvērt faiilu lasīšanai." << endl;
        return 1;
    }

    vector<Date> dates;
    Date date;
    while (inFile.read(reinterpret_cast<char*>(&date), sizeof(Date))) {
        dates.push_back(date);
    }

    inFile.close();

    for (const auto& d : dates) {
        cout << d.year << "-" << d.month << "-" << d.day << endl;
    }

    return 0;
}
