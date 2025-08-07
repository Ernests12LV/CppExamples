/*******************************************
Ernests Cers, ec23055
C6. Doti naturāls skaitlis n un veseli skaitļi a(1), a(2), ... a(n). 
Atrast skaitli, kurš dotajā virknē atkārtojas  visvairāk reižu pēc kārtas. Cik reizes? Ja tādi skaitļi ir vairāki, tad izdrukāt lielāko.
Programma izveidota: 11.10.2023
*******************************************/

#include <iostream>

using namespace std;

int main() {

    int n;
    int ok = 1;

    while (ok == 1) {
        
            do {
                cout << "Ievadiet naturālu skaitli: ";
                cin >> n;

                if (n < 0) {
                    cout << "Šis skaitlis nedrīkst būt mazāks kā 0!" << endl;
                    continue;
            }

        } while (n < 0);

        int currentNumber, previousNumber;
        int maxRepeats = 0; // Maksimālais atkārtojumu skaits
        int currentRepeats = 1; // Pašreizējo atkārtojumu skaits
        int mostRepeatedNumber; // Skaitlis, kurš atkārtojas visvairāk
        int bigestNumber;

        cout << "Ievadiet " << n << " veselus skaitļus:" << endl;
        cin >> previousNumber; // Pirmo skaitli nolasīt ārpus cikla

        for (int i = 1; i < n; i++) {
            cin >> currentNumber;
            if (currentNumber == previousNumber) {
                currentRepeats++;
            }
            else if(currentNumber > previousNumber){
                bigestNumber = currentNumber;
            } 
            else {
                if (currentRepeats > maxRepeats) {
                    maxRepeats = currentRepeats;
                    mostRepeatedNumber = previousNumber;
                }
                currentRepeats = 1;
            }
            previousNumber = currentNumber;
        }   

        if (currentRepeats > maxRepeats) {
            mostRepeatedNumber = previousNumber;
        }

        cout << "Skaitlis, kas atkārtojas visvairāk (" << maxRepeats << " reizes): " << mostRepeatedNumber << endl;

        cout << "Vai vēlaties atkārtot? (1-jā 0-nē)" << endl;
        cin >> ok;
    };

    return 0;
}

/**********************************
 *
 * Ievades skaitlis|      Vēlamais Rezultāts     |    Sagaidāmais Rezultāts     |
 * -------------------------------------------------------------------------------------------------         
 * |      6        |           var izteikt       |          var izteikt         |
 * |      24       |           var izteikt       |          var izteikt         |
 * |      57       |          nevar izteikt      |         nevar izteikt        |
 * |      111      |          nevar izteikt      |         nevar izteikt        |
 * |      0        |    skaitlis nav naturāls    |     skaitlis nav naturāls    |
 * |    -2048      |    skaitlis nav naturāls    |     skaitlis nav naturāls    |
 * -------------------------------------------------------------------------------------------------
 * *******************************/
