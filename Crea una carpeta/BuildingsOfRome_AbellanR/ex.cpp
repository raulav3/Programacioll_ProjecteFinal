#include <string>
#include <iostream>

using namespace std;

class Building {
private:
	string name;
public:
	Building(string n) :name(n){}
	string getName()const{ return name; }
};
class Warehouse : public Building {
private:
	int wood;
	int rocks;
	int wheat;
public:
	Warehouse(string n, int w, int r, int wh):Building(n), wood(w),rocks(r), wheat(w){}
	void printResources() {
		cout << "Warehouse Name: " << getName() << endl;
		cout << "  - Wood: " << wood << endl;
		cout << "  - Rocks: " << rocks << endl;
		cout << "  - Wheat: " << wheat << endl;
		cout << "-------------------------" << endl;
	}
};
class House : public Building {
private:
	int floors;
	int inhabitants;
	int servants;
public:
	House(string n, int f, int i, int s): Building(n), floors(f), inhabitants(i), servants(s){}
	void printHouse() {
		cout << "Warehouse Name: " << getName() << endl;
		cout << "  - Floor: " << floors << endl;
		cout << "  - Inhabitants: " << inhabitants << endl;
		cout << "  - Servants: " << servants << endl;
		cout << "-------------------------" << endl;
	}
};
class Temple : public Building {
private:

	string god;
	int priests;
public:
	Temple(string n, string g, int p):Building(n), god(g), priests(p){}
	void printTemple() {
		cout << "  - God: " << god << endl;
		cout << "  - Priests: " << priests << endl;
		cout << "-------------------------" << endl;
	}
};
int main() {
	Building b1("b1");
	Warehouse w1("w1", 500, 200, 1200);
	House h1("h1", 3, 8, 5);
	Temple t1("Temple of Jupiter", "Jupiter", 12);

	cout << "=== ROMAN BUILDINGS DATA ===" <<endl;

	w1.printResources();
	h1.printHouse();
	t1.printTemple();

	return 0;
}