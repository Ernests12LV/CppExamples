/// Hmain.cpp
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

    bool operator<(const Date& other) const {
        if (year != other.year)
            return year < other.year;
        if (month != other.month)
            return month < other.month;
        return day < other.day;
    }

    bool operator>(const Date& other) const {
        return other < *this;
    }
};

void bubbleSortAscending(vector<Date>& dates) {
    for (size_t i = 0; i < dates.size(); ++i) {
        for (size_t j = 0; j < dates.size() - 1; ++j) {
            if (dates[j] > dates[j + 1]) {
                swap(dates[j], dates[j + 1]);
            }
        }
    }
}

void bubbleSortDescending(vector<Date>& dates) {
    for (size_t i = 0; i < dates.size(); ++i) {
        for (size_t j = 0; j < dates.size() - 1; ++j) {
            if (dates[j] < dates[j + 1]) {
                swap(dates[j], dates[j + 1]);
            }
        }
    }
}

int main() {
    ifstream inFile("dates.bin", ios::binary);

    if (!inFile) {
        cerr << "Failed to open file for reading." << endl;
        return 1;
    }

    vector<Date> dates;
    Date date;
    while (inFile.read(reinterpret_cast<char*>(&date), sizeof(Date))) {
        dates.push_back(date);
    }

    inFile.close();

    // Sakārtojam datumus augošā secībā
    bubbleSortAscending(dates);
    ofstream outAscFile("dates_ascending.txt");
    for (const auto& d : dates) {
        outAscFile << d.year << "-" << d.month << "-" << d.day << endl;
    }
    outAscFile.close();

    // Sakārtojam datumus dilstošā secībā
    bubbleSortDescending(dates);
    ofstream outDescFile("dates_descending.txt");
    for (const auto& d : dates) {
        outDescFile << d.year << "-" << d.month << "-" << d.day << endl;
    }
    outDescFile.close();

    return 0;
}
