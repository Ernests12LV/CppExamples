/*******************************************

ernests Cers ec23055

D6. Izveidot klasi "Skaitļu rinda" (queue, pa vienu pusi ieliek, pa otru izņem!),
kurā glabājas masīvs ar skaitliskām vērtībām (int) garumā pieci un rindas elementu skaits.
Klasei izveidot šādas metodes:
(1) konstruktors,
(2) destruktors, kurš paziņo par objekta likvidēšanu un likvidēto elementu skaitu (ja likvidēšanas brīdī rinda nav tukša),
(3) metode ""enqueue"", kas pievieno rindai elementu, ja tā nav pilna,
(4) metode ""dequeue"", kas izņem no rindas elementu un atgriež tā vērtību,
(5) metode ""Count"", kas atgriež elementu skaitu rindā,
(6) metode ""IsEmpty"", kas noskaidro, vai rinda ir tukša.

Pirms uzdevuma veikšanas precīzi noskaidrot, ko nozīmē jēdziens rinda (queue) kā datu struktūra.

Programma izveidota: 02.12.2023

*******************************************/
#include <iostream>
#include "program.h"

using namespace std;

int main()
{
    Nqueue queue;

    for (int i = 1; i < 6; i++) {
        queue.enqueue(i);
    }

    queue.printQueue();

    cout << "Izmet: " << queue.dequeue() << endl;

    queue.printQueue();

    for (int i = 0; i < 7; i++) {
        try
        {
            int izmestaisSk = queue.dequeue();
            cout << "Izmet: " << izmestaisSk << endl;
        }
        catch (const char* msg)
        {
            cout << "Nav ko izmest" << endl;
        }
    }

    queue.enqueue(5);
    queue.enqueue(9);

    queue.printQueue();
}
