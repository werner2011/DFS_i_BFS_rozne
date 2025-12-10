#include<iostream>
#include<vector>
#include<string>
#include<map>
#include<list>
#include<utility>
#include<algorithm>
#include<queue>
#include<stack>
using namespace std;
class Graf {
private:
	int liczba_wierzcholkow;
	vector<vector<int>> lista_sasiedztwa;
	void DFS_rek(int v, vector<bool>& odwiedzony) {
		odwiedzony[v] = true;
		cout << v << " ";
		for (int u : lista_sasiedztwa[v]) {
			if (!odwiedzony[u]) {
				DFS_rek(u, odwiedzony);
			}
		}
	}
public:
	Graf(int rozmiar) :liczba_wierzcholkow(rozmiar) {
		lista_sasiedztwa.resize(rozmiar);
	}
	void dodaj_krawedz(int u, int v) {
		if (u >= 0 && v >= 0 && u < liczba_wierzcholkow && v < liczba_wierzcholkow) {
			lista_sasiedztwa[u].push_back(v);
		}
	}
	void DFS(int start) {
		vector<bool> odwiedzony(liczba_wierzcholkow, false);
		cout << "Przeszukiwanie DFS od wierzcholka " << start << endl;
		DFS_rek(start, odwiedzony); 
		cout << endl;
	}
	void DFS_iter(int start) {
		vector<bool> odwiedzony(liczba_wierzcholkow, false);
		stack<int> stos; 
		cout << "Przeszukiwanie DFS iteracyjne od wierzcholka: " << start << endl;
		stos.push(start);
		while (!stos.empty()) {
			int v = stos.top();
			stos.pop();
			if (!odwiedzony[v]) {
				odwiedzony[v] = true;
				cout << v << " ";
				for (int u : lista_sasiedztwa[v]) {
					if (!odwiedzony[u]) {
						stos.push(u); 
					}
				}
			}
		}
		cout << endl;
	}
	void BFS(int start) {
		vector<bool>odwiedzony(liczba_wierzcholkow, false);
		queue<int> kolejka;
		cout << "BFS od: " << start << endl;
		odwiedzony[start] = true;
		kolejka.push(start);
		while (!kolejka.empty()) {
			int v = kolejka.front();
			kolejka.pop();
			cout << v << " ";
			for (int u : lista_sasiedztwa[v]) {
				if (!odwiedzony[u]) {
					odwiedzony[u] = true;
					kolejka.push(u);
				}
			}
		}
		cout << endl;
	}
};

//DFS i BFS
typedef vector<vector<int>> Lista_sasiedztwa;

void BFS_2(const Lista_sasiedztwa& G, int start) {
	vector<bool> odwiedzony(G.size(), false);
	queue<int> q;
	odwiedzony[start] = true;
	q.push(start);
	cout << "BFS od wierzcholka " << start << " : ";
	while (!q.empty()) {
		int v = q.front();
		q.pop();
		cout << v << " ";
		for (int u : G[v]) {
			if (!odwiedzony[u]) {
				odwiedzony[u] = true;
				q.push(u);
			}
		}
	}
	cout << endl;
}

void DFS_2(const Lista_sasiedztwa& G, int start) {
	vector<bool> odwiedzony(G.size(), false);
	stack<int> stos;
	stos.push(start);

	cout << "DFS od wierzcholka " << start << " : ";
	while (!stos.empty()) {
		int v = stos.top();
		stos.pop();
		if (!odwiedzony[v]) {
			odwiedzony[v] = true;
			cout << v << " ";
			for (auto it = G[v].rbegin(); it != G[v].rend(); ++it) {
				if (!odwiedzony[*it]) {
					stos.push(*it);
				}
			}
		}
	}
	cout << endl;
}
//DFS rekurencyjnie:
void DFS_rekurencyjny(const Lista_sasiedztwa& G, int v, vector<bool>& odwiedzony) {
	odwiedzony[v] = true;
	cout << v << " ";
	for (int u : G[v]) {
		if (!odwiedzony[u]) {
			DFS_rekurencyjny(G, u, odwiedzony);
		}
	}
}
void wypisz_DFS(const Lista_sasiedztwa& G, int start) {
	vector<bool> odwiedzony(G.size(), false);
	cout << "DFS od wierzcholka " << start << " : ";
	DFS_rekurencyjny(G, start, odwiedzony);
	cout << endl;
}
int main(void) {
	cout << "Pierwszy graf" << endl;
	Lista_sasiedztwa G = {
		{ 1,2,3 },
		{ 0,5 },
		{ 0,3,5 },
		{ 0,2,5,4 },
		{ 3,5 },
		{ 1,2,3,4 },
	}; 
	BFS_2(G, 0);
	DFS_2(G, 0);
	cout << "Wykorzystanie DFS a rekurencyjnego: " << endl;
	wypisz_DFS(G, 0);

	cout << endl;
	cout << "Drugi graf: " << endl;
	Graf g1(6);
	g1.dodaj_krawedz(0, 1);
	g1.dodaj_krawedz(0, 2);
	g1.dodaj_krawedz(1, 3);
	g1.dodaj_krawedz(2, 4);
	g1.dodaj_krawedz(3, 0);
	g1.dodaj_krawedz(2, 5);
	g1.dodaj_krawedz(5, 4);

	g1.DFS(0);

	g1.DFS_iter(0); 

	g1.BFS(0);

	return 0; 
}