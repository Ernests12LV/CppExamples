/// 3.izpildama.cpp
/****************************************************************************************************
3. Dots veselu skaitļu saraksts, kas izveidots ar konteineru klasi STL::list.
Uzrakstīt funkciju, kas izmet no saraksta visus dublējošos elementus,
no atkārtotajiem skaitļiem atstājot tikai pirmo,
kā arī atgriež izmesto elementu unikālo vērtību skaitu.
Papildus nosacījumi (par katra no tiem neievērošanu - mīnus viena balle):
 (1) Sarakstam drīkst iet cauri tikai vienu reizi;
 (2) dublikātu noskaidrošanai lietot STL::map;
 (3) unikālo izmesto vērtību noskaidrošanai lietot STL::map.
 Piemērs #1. Saraksts sākumā: {1,2,3,4,5}, saraksts beigās: {1,2,3,4,5},
 atgriež 0 (neviens nav izmests).
 Piemērs #2. Saraksts sākumā: {1,2,1,3,3,4,1,5}, saraksts beigās: {1,2,3,4,5},
 atgriež 2 (izmestie elementi 1,3,1 ir ar divām dažādām vērtībām).
*****************************************************************************************************/
/// Autors: Uldis Straujums
/// Veidots: 03.06.2021
/// Šis ir izpildāms 3.uzdevuma atrisinājums - 3.cpp pievienota main funkcija


#include<iostream>
#include<list>
#include<map>
using namespace std;
int deleteDuplicates(list<int> &li)
{
    /// ieliek iekš map objekta mm elementus no saraksta li
   map<int, int> mm; /// pāra 2.elements ir 1.elementa parādīšanās reižu skaits sarakstā li
   for(auto &elem: li)
   {
       mm[elem]++;
   }
 /// izdzēš doto sarakstu li
    li.clear();
       ///li.erase(li.begin(), li.end()); ///var arī tā izdzēst
 /// ievieto sarakstā li katra map objekta mm pāra 1.elementu
   for (auto &m: mm)
   {
       li.push_back(m.first);
   }
/// aprēķina izmesto elementu unikālo vērtību skaitu
int unik_skaits=0;
for (auto &m: mm)
   {
       if(m.second>1)unik_skaits++;
   }
return unik_skaits;
}
int main()
{
    list<int> l={1,2,1,3,3,4,1,5};

 int skaits =deleteDuplicates(l);

 /// izdrukā sarakstu l
   for (auto &li: l)
   {
       cout << li << endl;       /// 1 2 3 4 5
   }
   cout << "izmesto elementu unikālo vērtību skaits: "<< skaits << endl; /// 2

}
