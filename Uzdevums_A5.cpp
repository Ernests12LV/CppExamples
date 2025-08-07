/*******************************************
Ernests Cers, ec23055
A5.  Dots naturāls skaitlis n. Izdrukāt skaitli, kurš iegūts no dotā skaitļa, izmetot ciparu k
(Piemēram, ja number=12025 un digit=2, jāiegūst 105). Skaitļa dalīšana ciparos jāveic skaitliski.
Programma izveidota: 10.10.2023
*******************************************/

#include <iostream>

using namespace std;

int main() {

    int n;
    int k;
    int ok = 1;

    while (ok == 1) {
        cout << "Ievadiet naturālu skaitli: ";
        cin >> n;

        if (n < 0) {
            cout << "Šis skaitlis nav Naturāls skaitlis! (Skaitlim jābut lielākam kā 0)" << endl;
            continue;
        }

        do {

            cout << "Ievadit ciparu ko atmest : ",
            cin >> k;

            if (k < 0 || k > 9) {
                cout << "Šis nav cipars! (ciparam jābut no 0 līdz 9)" << endl;
            }

        } while (k < 0 || k > 9);

        int copyOfnumber = n;  //Kopija skaitlim ko var modificēt
        int result = 0; //Rezultāts
        int power = 1; //Pakāpe

        while (copyOfnumber != 0) {
            int number = copyOfnumber % 10; // Iegūst pēdējo ciparu no skaitļa

            if (number != k) {
                result += number * power; //rezultātam pieliek ciparu pakreisi un pakāpe nosaka cik tālu pakreisi
                power *= 10;
            }

            copyOfnumber /= 10; // Noņem pēdējo ciparu
        }
            cout << "Atmetot " << k << " No " << n << endl;
        if(result != 0)
        {
            cout << "Rezultāts ir: " << result << endl;
        }
        else{
            cout << "Visi cipari tika izmesti! " << endl;
        }

        cout << "Vai vēlaties atkārtot? (1-jā 0-nē)" << endl;
        cin >> ok;
    };

    return 0;
}

/**********************************
 *
 * Ievades skaitlis| Ievades skaitlis |      Vēlamais Rezultāts     | Sagaidāmais Rezultāts        |
 * -------------------------------------------------------------------------------------------------         
 * |    12025      |         2        |           105               | 105                          |
 * |     666       |         6        |   Visi cipari tika izmesti  | Visi cipari tika izmesti     |
 * |     255       |         9        |           255               | 255                          |
 * |    -2048      |         -        |   skaitlis nav naturāls     | skaitlis nav naturāls        |
 * |      0        |         0        |   Visi cipari tika izmesti  | Visi cipari tika izmesti     |
 * |      0        |         3        |           0                 | 0                            |
 * |      1        |         -1       |       Šis nav cipars        | Šis nav cipars               |
 * |      1        |         10       |       Šis nav cipars        | Šis nav cipars               |
 * |     0001      |         0        |           1                 | 1                            |
 * |     1000      |         1        |   Visi cipari tika izmesti  | Visi cipari tika izmest      |
 * -------------------------------------------------------------------------------------------------
 * *******************************/
