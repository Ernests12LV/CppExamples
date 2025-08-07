/*******************************************
Ernests Cers, ec23055
B14. Dots naturāls skaitlis n. Noskaidrot, vai n! var izteikt kā trīs pēc kārtas ņemtu skaitļu reizinājumu. Risinājumā izmantot funkciju, kas aprēķina faktoriālu.
Programma izveidota: 11.10.2023
*******************************************/

#include <iostream>

using namespace std;

 long factorials(int n)
{
     long nF = 1;
    for (int i = 1; i <= n; i++)
    {
        nF *= i;
    }
    return nF;
}

bool reizinajums(int n)
{
    if (n % 3 == 0)
    {

        return true;
    }
    else
    {
        return false;
    }
}

int main()
{

    int n;
    int ok = 1;

    while (ok == 1)
    {

        do
        {
            cout << "Ievadiet naturālu skaitli: ";
            cin >> n;

            if (n <= 0)
            {
                cout << "Šis skaitlis nedrīkst būt 0 vai mazāks kā 0!" << endl;
                continue;
            }

        } while (n < 0);

        int n_faktorials = factorials(n);

        cout << n_faktorials << endl;

        bool n_reizinajums = reizinajums(n_faktorials);

        if (n_reizinajums)
        {
            cout << n << "! var izteikt" << endl;
        }
        else
        {
            cout << n << "! nevar izteikt" << endl;
        }

        cout << "Vai vēlaties atkārtot? (1-jā 0-nē)" << endl;
        cin >> ok;
    };

    return 0;
}

/**********************************
 *
 * Ievades skaitlis|      Vēlamais Rezultāts     |    Sagaidāmais Rezultāts     |
 * -------------------------------------------------------------------------------------------------
 * |      4        |           var izteikt       |          var izteikt         |
 * |      7       |           var izteikt       |          var izteikt         |
 * |      2       |          nevar izteikt      |         nevar izteikt        |
 * |      13      |          nevar izteikt      |         nevar izteikt        |
 * |      0        |    skaitlis nav naturāls    |     skaitlis nav naturāls    |
 * |    -2048      |    skaitlis nav naturāls    |     skaitlis nav naturāls    |
 * -------------------------------------------------------------------------------------------------
 * *******************************/
