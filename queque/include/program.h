#include <iostream>

class Nqueue
{

public:
	Nqueue();
	~Nqueue();
	void enqueue(int number);
	int dequeue();
	int count();
	bool isEmpty();
	void printQueue();
private:
    static const int rindasIzm = 5;
	int skRinda[rindasIzm];
	int elementi = 0;
};
