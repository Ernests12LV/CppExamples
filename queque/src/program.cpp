#include "program.h"

using namespace std;

Nqueue::Nqueue()
{
    cout << "Rinda Izveidota" << endl;
}

Nqueue::~Nqueue() {

    int elementuSk = 0;

    while (!this->isEmpty()) {
        this->dequeue();
        elementuSk++;
    }
    cout << elementuSk << " Elementi likvidēti" << endl;
}

void Nqueue::enqueue(int skaitlis)
{
    if (this->elementi + 1 > Nqueue::rindasIzm) {
        return;
    }

    this->skRinda[this->elementi] = skaitlis;
    this->elementi++;
}

int Nqueue::dequeue()
{
    if (this->isEmpty()) {
        throw "Rinda ir tukša!";
    }

    this->elementi--;
    return this->skRinda[this->elementi];
}


int Nqueue::count()
{
    return this->elementi + 1;
}


bool Nqueue::isEmpty()
{
    return this->elementi < 1;
}

void Nqueue::printQueue() {
    cout << "[";
    for (int i = 0; i < this->elementi; i++) {
        cout << this->skRinda[i] << (i != this->elementi - 1 ? "," : "");
    }
    cout << "]" << endl;
}
