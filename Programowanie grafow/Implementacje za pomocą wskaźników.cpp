#include<iostream>
#include<cstdlib>
using namespace std;
void say_Hello() {
	cout << "Hello!" << endl;
}
void (*func_wsk)() = say_Hello;

//Struktury opisujace graf - implementacja za pomoc¹ listy 

struct Wierzcholek2 { //Definicja wêz³a listy jednokierunkowej 
    int cel; //numer wierzcholka, do ktorego prowadzi krawedz (sasiad)
    Wierzcholek2* next; //wskaznik na nastepny element listy 
};

struct Lista_sasiedztwa2 {
    Wierzcholek2* HEAD; //wskaznik na pierwszy element listy (poczatek ³añcucha sasiadow)
};

struct Graf2 {
    int v; //liczba wierzcholkow w grafie 
    Lista_sasiedztwa2* array; 
};
//Lista_sasiedztwa2*array:
// dynamiczna tablica list sasiedztwa o rozmiarze v
// array[i] - lista sasiedztwa wierzcholka i 
//array[i].HEAD - wskazuje na pierwszy wezel listy sasiadow wierzcholka i 



Graf2* zbuduj_graf(int v) {
    //Jesli liczba wierzcholkow <=0 zwracam nullptr 
    if (v <= 0) {
        return nullptr;
    }
    //alokowanie pamieci na obiekt Graf2 
    Graf2* graf = (Graf2*)malloc(sizeof(Graf2));
    if (!graf) {
        return nullptr;
    }
    //ustawienie liczby wierzcholkow w strukturze grafu 
    graf->v = v;
    //alokowanie tablicy v elementow typu Lista_sasiedztwa2 
    graf->array = (Lista_sasiedztwa2*)malloc(v * sizeof(Lista_sasiedztwa2));
    if (!graf->array) {
        free(graf);
        return nullptr;
    }
    //inicjalizacja listy sasiedztwa jako pustej 
    for (int i = 0; i < v; ++i) {
        graf->array[i].HEAD = nullptr;
    }
    return graf;
}

//alokowanie nowego elementu listy sasiedztwa 
Wierzcholek2* nowyWierzcholek(int cel) {
    Wierzcholek2* new_Node = (Wierzcholek2*)malloc(sizeof(Wierzcholek2));
    if (!new_Node) {
        return nullptr;
    }
    new_Node->cel = cel;
    new_Node->next = nullptr;
    return new_Node;
}

void dodaj_krawedz(Graf2* graf, int zrodlo, int cel) {
    if (!graf || !graf->array) {
        return;
    }
    if (zrodlo < 0 || cel < 0 || zrodlo >= graf->v || cel >= graf->v) {
        return;
    }
    Wierzcholek2* a = nowyWierzcholek(cel);
    if (!a) {
        return;
    }
    a->next = graf->array[zrodlo].HEAD;
    graf->array[zrodlo].HEAD = a;          

    Wierzcholek2* b = nowyWierzcholek(zrodlo);
    if (!b) {
        graf->array[zrodlo].HEAD = a->next;
        free(a);
        return;
    }
    b->next = graf->array[cel].HEAD;
    graf->array[cel].HEAD = b;            
}

void printGraf(Graf2* graf) {
    if (!graf || !graf->array) {
        return;
    }

    for (int v = 0; v < graf->v; ++v) {
        cout << "Lista sasiedztwa " << v << ": ";
        Wierzcholek2* temp = graf->array[v].HEAD;
        while (temp) {
            cout << temp->cel << " --> ";
            temp = temp->next;
        }
        cout << "NULL" << endl;
    }
}

void free_Graf(Graf2* graf) {
    if (!graf) return;

    if (graf->array) {
        for (int v = 0; v < graf->v; ++v) {
            Wierzcholek2* temp = graf->array[v].HEAD;
            while (temp) {
                Wierzcholek2* next = temp->next;
                free(temp);
                temp = next;
            }
            graf->array[v].HEAD = nullptr;
        }
        free(graf->array);
        graf->array = nullptr;
    }

    free(graf);
}
int main(void) {
	func_wsk(); 
	int V = 5;
	Graf2* graph = zbuduj_graf(V);
	dodaj_krawedz(graph, 0, 2);
	dodaj_krawedz(graph, 0, 1);
	dodaj_krawedz(graph, 1, 3);
	dodaj_krawedz(graph, 1, 4);
	dodaj_krawedz(graph, 2, 3);
	dodaj_krawedz(graph, 2, 1);
	dodaj_krawedz(graph, 3, 4);
	dodaj_krawedz(graph, 3, 2);
	printGraf(graph);
	free_Graf(graph); 
	return 0; 
}