///4.cpp
/**************************************************************
 4. Ziņas par studentiem glabājas binārā komponenšu failā.
Faila ieraksta saturs:
uzvārds - simbolu virkne, iespējams, sastāv no vairākiem vārdiem. Garums ir 21 simbols (beigās nulles simbols),
vārds - simbolu virkne, iespējams, sastāv no vairākiem vārdiem. Garums ir 16 simboli (beigās nulles simbols),
studenta apliecības numurs - simbolu virkne. Garums ir 8 simboli (beigās nulles simbols),
semestra numurs - vesels skaitlis,
atzīmes - atzīmes 10 priekšmetos. Katra atzīme ir vesels skaitlis (0-10).
Uzrakstīt C++ programmu, kura:
no dotā binārā komponenšu faila izveido divus failus –
vienā failā ieraksta ziņas par tiem studentiem,
kuri dotā semestrī kaut vienā priekšmetā ir ieguvuši atzīmi 10,
bet otrā failā ieraksta ziņas par pārējiem dotā semestra studentiem.
Semestra numurs jāņem no standartievades plūsmas.
**************************************************************/
/// Autors:  Straujums Uldis
/// Veidots:  v.1.0.; 25.05.2020

#include <fstream>
#include <iostream>
#include <cstring>
using namespace std;
const int NAME_SIZE = 20;
const int FIRST_NAME_SIZE = 15;
const int APL_SIZE = 8;
const int GRADES_COUNT = 10;
const int G[GRADES_COUNT]= {10, 9, 8, 7, 6, 5, 4, 3, 2, 1};

class Student
{
private:
char name[NAME_SIZE+1];             /// Beigās '\0' simbols
char first_name[FIRST_NAME_SIZE+1]; /// Beigās '\0' simbols
char apliec[APL_SIZE+1];            /// Beigās '\0' simbols
int semester;
int grades[GRADES_COUNT];           /// Atzīmes

public:
Student (const char *n = "", const char *v = "",
         const char *apl = "",
         const int sem = 0, const int *a = G );
void setName(const char *n);
void setFirstName(const char *v);
void setApliec(const char *apl);
void setSemester(const int sem);
int getSemester();
void setGrades(const int *a);
void getGrades(int* atz);
/** Metode fillObject() aizpilda Student objekta laukus ar vērtībām.
   Vērtības ievada lietotājs no tastatūras. **/
void fillObject();
/** Metode write(fout) ieraksta Student objekta laukus failā,
   kas piesaistīts faila objektam fout. **/
void write (ostream &fout);
/** Metode read(fin) nolasa Student objekta laukus no faila,
    kas piesaistīts faila objektam fin,
    ieraksta nolasīto informāciju Student objektā. **/
bool read (istream &fin);
/** Metode print() izdrukā Student objekta laukus **/
void print();
};
int main ()
{
ofstream fout1; /// Veidojamā komponenšu faila mainīgais
ifstream fin1;  /// Izveidotā faila pārbaudei
Student s;

fout1.open("stud.bin", ios::binary);
/// Secīgas lasīšanas shēmas realizācija failam cin
    s.fillObject(); /// Iegūst pirmā studenta vērtību no tastatūras
while (!cin.eof())
    {
    s.write(fout1); /// Apstrādā kārtējo dabūto vērtību(ziņas par studentu)
    s.fillObject();
    };

fout1.close ();

/// Pārbauda, vai pareizi izveidots fails
fin1.open("stud.bin", ios::binary);
while (s.read(fin1)) s.print(); /// Atkal secīgas lasīšanas shēmas realizācija kompaktā pierakstā
fin1.close();
return 0;
};
Student::Student (const char *n, const char *v, const char *apl, const int sem, const int *a)
{
setName(n);
setFirstName(v);
setApliec(apl);
setSemester(sem);
setGrades(a);
};
void Student::setName(const char *n){
 strncpy (name, n, NAME_SIZE);
 name[NAME_SIZE]='\0';
};
void Student::setFirstName(const char *v){
 strncpy (first_name, v, FIRST_NAME_SIZE);
 first_name[FIRST_NAME_SIZE]='\0';
};
void Student::setApliec(const char *apl)
{
  strncpy (apliec, apl, APL_SIZE);
 apliec[APL_SIZE]='\0';
}
void Student::setSemester(const int sem){
 semester = sem;
};
int Student::getSemester()
{
    return semester;
}
void Student::setGrades(const int *a){
 for (int i=0; i<GRADES_COUNT; i++)
 grades[i] = a[i];
};
void Student::getGrades(int* atz)
{
  for (int i=0; i<GRADES_COUNT; i++)
  atz[i]=grades[i];
}
/** Metode fillObject() aizpilda Student objekta laukus ar vērtībām.
   Vērtības ievada lietotājs no tastatūras. **/
void Student::fillObject()
{
string vertiba;
    cout << "Ievadiet studenta datus: "<< endl;
    cout << "Ievadiet uzvārdu: " << endl;
    getline(cin, vertiba); strncpy(name,vertiba.c_str(),NAME_SIZE);name[NAME_SIZE]='\0';
    cout << "Ievadiet vārdu: " << endl;
    getline(cin, vertiba); strncpy(first_name,vertiba.c_str(),FIRST_NAME_SIZE);first_name[FIRST_NAME_SIZE]='\0';
    cout << "Ievadiet studenta apliecības numuru: " << endl;
    getline(cin, vertiba); strncpy(apliec,vertiba.c_str(),APL_SIZE);apliec[APL_SIZE]='\0';
    cout << "Ievadiet semestra numuru: " << endl;
    cin >> semester;
    cout << "Ievadiet " << GRADES_COUNT << " atzīmes: " << endl;
    for (int i=0; i<GRADES_COUNT; i++) cin >> grades[i];
    cin.ignore();
}
/** Metode write(fout) ieraksta Student objekta laukus failā,
   kas piesaistīts faila objektam fout. **/
void Student::write (ostream &fout)
{
fout.write ((char*)this, sizeof(Student)); /// Visa komponentes vērtība tiek ierakstīta
};
/** Metode read(fin) nolasa Student objekta laukus no faila,
    kas piesaistīts faila objektam fin,
    ieraksta nolasīto informāciju Student objektā. **/
bool Student::read (istream &fin)
{
fin.read ((char*)this, sizeof(Student)); /// Visa komponentes vērtība tiek nolasīta
return (bool)fin;
};
/** Metode print() izdrukā Student objekta laukus **/
void Student::print(){
cout << name << ' '<< first_name << ' ' << apliec<<' '<< semester << ' ';
for (int i=0;i<GRADES_COUNT; i++) cout << grades[i] << ' ';
cout << endl;
};
/**********************Testu plāns**************************
ieeja                                      paredzamais rezultāts
Straujums Uldis us123456 1 5 6 7 8 9 4 5 6 7 8      Straujums Uldis us12345678 1 5 6 7 8 9 4 5 6 7 8
Berzins Janis   2 8 7 6 5 4 5 6 7 8 9      Berzins Janis   2 8 7 6 5 4 5 6 7 8 9
Zarins  Andris  1 8 7 6 5 4 5 6 7 8 9      Zarins  Andris  1 8 7 6 5 4 5 6 7 8 9
^Z
===============================================================================
Straujums Uldis 1 5 6 7 8 9 4 5 6 7       Straujums Uldis 1 5 6 7 8 9 4 5 6 7
^Z
===============================================================================
^Z                                        nav nevienas komponentes
***********************************************************/

