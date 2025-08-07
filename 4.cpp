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

ifstream fin;  /// Dotais fails
ofstream fout1; ///  fails ar studentiem ar atzīmēm 10 dotajā semestrī
ofstream fout2; /// fails ar studentiem ar atzīmēm ne 10 dotajā semestrī
int sem;
int atz[GRADES_COUNT];
bool ir10;
Student s;

fin.open("stud.bin", ios::binary);
if (!fin) {cout <<"Nav faila"<<endl; return 13;}
cout << "Ievadiet semestra numuru: "<< endl;
cin>>sem;
fout1.open("stud_sem_10.bin", ios::binary);
fout2.open("stud_sem_ne10.bin", ios::binary);
/// Secīgas lasīšanas shēmas realizācija failam cin
    s.read(fin); /// Iegūst pirmā studenta vērtību no faila
while (!fin.eof())
    {
    if(s.getSemester()==sem)
    {
       s.getGrades(atz);
       ir10=false;
       for(int i=0;i<GRADES_COUNT; i++) if(atz[i]==10){ir10=true;break;}
       if (ir10) s.write(fout1);
        else s.write(fout2);
    }
    s.read(fin); /// Iegūst kārtējā studenta vērtību no faila
    }
fin.close();
fout1.close ();
fout2.close();

/// Pārbauda izveidotā faila atbilstību ievadītajām vērtībām
fin.open("stud_sem_10.bin", ios::binary);
if (!fin) {cout << "Nav izcilo studentu faila"<< endl; return 13;}
cout << "Izcilo studentu fails" << endl;
while (s.read(fin)) s.print(); /// Atkal secīgas lasīšanas shēmas realizācija kompaktā pierakstā
cout << endl;
fin.close();
/// Pārbauda izveidotā faila atbilstību ievadītajām vērtībām
fin.open("stud_sem_ne10.bin", ios::binary);
if (!fin) {cout << "Nav parasto studentu faila"<< endl; return 13;}
cout << "Parasto studentu fails" << endl;
while (s.read(fin)) s.print(); /// Atkal secīgas lasīšanas shēmas realizācija kompaktā pierakstā
cout << endl;
fin.close();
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

