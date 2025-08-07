/****************************************************************************************
 2. Doti divi saraksti ar skaitļiem, kas realizēti saistītā atmiņā ar mezglu palīdzību.
 Mezglam ir tips Node{int info; Node* next}.
 Uz saraksta pirmajiem mezgliem norāda Node* listHead1 un listHead2.
 Abos sarakstos mezglu kārtība ir dilstošā secībā pēc to info lauku vērtībām.
 Uzrakstīt funkciju SeqLen(Node* listHead1, listHead2):integer,
 kas noskaidro cik garu naturālo skaitļu virkni, sākot no 1,
 satur abu sarakstu apvienojums,
 kur meklējamai skaitļu virknei nedrīkst iztrūkt secīgo skaitļu,
 un skaitļi nedrīkst atkārtoties.
 Piemēram, ja ir saraksti {9, 7, 5, 3, 1} un {6, 4, 2},
 tad jāatgriež 7, jo apvienotajā sarakstā ir apakšvirkne {1, 2, 3, 4, 5, 6, 7} un 8 jau trūkst.
 Savukārt sarakstiem {4, 3, 2, 1} un {3}, atbilde ir 3,
 jo skaitlis 3 ir sastopams divreiz un pārtrauc normālo kārtību.
 Ja abi sākotnējie saraksti ir tukši vai nevienā sarakstā nav skaitlis 1,
 tad rezultātā jāatgriež 0.
 Realizācijā drīkst izmantot tikai konstanta lieluma atmiņas daudzumu,
 kas nav atkarīgs no doto sarakstu garumiem.
*****************************************************************************************/
/// Autors: Uldis Straujums
/// Veidots: 30.05.2022
/// Šis ir izpildāms 2.uzdevuma atrisinājums - 2.cpp pievienota main funkcija
#include<iostream>
using namespace std;
struct Node {
    int info;
    Node *next;
    Node(int n) { info=n; next=NULL; }
};
void print(Node *first) {
    Node *p=first; /// (1)
    while(p) { /// (2)
        cout<<p->info<<" ";
        p=p->next; /// (3)
    }
    cout<<endl;
}
void rem(Node *&first) {
    while(first) {
        Node *p = first->next;
        delete first;
        first=p;
    }
}
void append(Node *&first,Node *&last,int n) {
    Node *p=new Node(n);
    if (first==NULL) {
        first=last=p;
    }
    else {
        last->next=p; /// (1)
        last = p; /// (2)
    }
}
/** apgriež sarakstu (listHead) otrādi **/
void reverse(Node* &listHead)
{
    Node* prev = NULL, *next, *p = listHead;

    while (p) {
        next = p->next;
        p->next = prev;
        prev = p;
        p = next;
    }
    listHead = prev;
}
int SeqLen(Node* listHead1, Node* listHead2)
{
    Node* p1; /// norāde uz kārtējo saraksta mezglu
    Node* p2; /// norāde uz kārtējo saraksta mezglu

    if((p1==NULL) && (p2==NULL))return 0;
    reverse(listHead1); /// iegūst augošu sarakstu
    reverse(listHead2); /// iegūst augošu sarakstu
    p1 = listHead1;
    p2 = listHead2;
    if((p1->info!=1) && (p2->info!=1)) return 0;
    if(p1->info==1)p1=p1->next;
    if(p2->info==1)p2=p2->next;

    /// Realizēts divu augoši sakārtotu kolekciju
    /// sapludināšanas (merge) algoritms -
    /// trīs secīgi while cikli
    int v=1;  /// Lielākais pašlaik atrastais skaitlis secīgu
              /// naturālu skaitļu virknē, sākot ar 1
              /// (pašlaik garākās secīgu skaitļu virknes garums)
    while(p1&&p2)
    {
           cout << "no p1 sakums: "<< v << ' '<< p1->info<<' '<< p2->info << endl;
           if(p1->info<p2->info)
           {
            if(p1->info==v+1){v++; p1=p1->next;}
            else return v;

           }
           else if(p1->info>p2->info)
           {
             if(p2->info==v+1){v++; p2=p2->next;}
            else return v;

           }
           else return v+1;

    }
    while(p1)
    {
        if(p1->info==v+1){v++; p1=p1->next;}
        else return v;
    }
    while(p2)
    {
        if(p2->info==v+1){v++; p2=p2->next;}
        else return v;
    }
    return v;
}

int main() {

        int aa[]={9,7,5,3,1};
        ///int aa[]={4, 3, 2, 1};
        Node *first1=NULL,*last1;
        for(int i=0;i<(sizeof (aa) / sizeof (int));i++) {
            append(first1,last1,aa[i]);
        }

        int aa2[]={6, 4, 2};
        /// int aa2[]={3};
        Node *first2=NULL,*last2;
        for(int i=0;i<(sizeof (aa2) / sizeof (int));i++) {
            append(first2,last2,aa2[i]);
        }

        cout << "Skaitļu virknes garums: "<<SeqLen(first1, first2)<< endl; /// 7
        rem(first1);
        rem(first2);
}
/************* Testu plāns *********************************
Ieeja                                 Paredzamais rezultāts
{9, 7, 5, 3, 1} un {6, 4, 2},               7
jo apvienotajā sarakstā ir
apakšvirkne {1, 2, 3, 4, 5, 6, 7}
un 8 jau trūkst.
{4, 3, 2, 1} un {3},                        3
jo skaitlis 3 ir sastopams divreiz
un pārtrauc normālo kārtību.
{} un {}
vai nevienā sarakstā nav skaitlis 1         0
**********************************************************/
