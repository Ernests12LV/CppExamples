/// F.cpp
/********************************************************
F16. Dots teksta fails, kurā atrodas sintaktiski pareizs C++ programmas teksts. Saskaitīt, cik salīdzināšanas operatoru (==, !=, <=, >=) satur dotā programma.
Drīkst uzskatīt, ka programmas tekstā nav komentāru un ka attiecīgie simboli neparādīsies teksta literāļos.
********************************************************/
/// Autors: Ernests Cers
/// Veidota: 21.02.2024.
#include<iostream>
#include<fstream>
using namespace std;
int main()
{
  string fname;
  string rin;

  cout <<"Ievadiet faila vārdu: "<<endl;
  getline(cin, fname);
  fstream fin;
  fin.open(fname.c_str(), ios::in);
  if(!fin){cout << "Nav faila"<< endl; return 4;}

  int reizes = 0;
  /// Realizē faila secīgas nolasīšanas standarta shēmu
  getline(fin, rin);
  while(fin)
  {
     for(int i=1 ;i<rin.length();i++)
     {
        if(rin[i] == '=' && rin[i-1] == '=') reizes++;
        else if(rin[i] == '=' && rin[i-1] == '!') reizes++;
        else if(rin[i] == '=' && rin[i-1] == '<') reizes++;
        else if(rin[i] == '=' && rin[i-1] == '>') reizes++;
     }
     getline(fin, rin);
  }
  fin.close();
  cout << "Dotajā teksta failā "<< fname
      << " salīdzināšanas operatori (==, !=, <=, >=) ir sastopami "
      << reizes <<" reizes"<< endl;
}
/************* Testu plāns ****************
dotais fails            paredzamais rezultāts
tests.txt
if (a<=b && b<=c){               2
cout << "a ir mazakais
skaitlis"<<endl;
}
--------------------------------------------------
"print(hello World!)"            0
--------------------------------------------------
ab1.txt
/// neeksistē                "Nav faila"
------------------------------------------------------
tukss.txt
""                               0
------------------------------------------------------
šajā kodā                        12
******************************************************/
