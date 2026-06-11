#include<conio.h>
#include <iostream>
#include <string>
#include <fstream> 
using namespace std;

class FamilyMember {
protected:
	string name;
	double foodExpense;
	double utilityExpense;
	double entertainmentExpense;
	double budget;

public:
	FamilyMember(string n, double b) {
		name = n;
		foodExpense = 0;
		utilityExpense = 0;
		entertainmentExpense = 0;
		budget = b;
	}

	virtual ~FamilyMember() {}

	virtual void addExpense(int category, double amount) {
		if (amount < 0) {
			cout << "Amount cannot be negative." << endl;
			return;
		}
		if (amount > budget) {
			cout << "Not enough budget for this expense." << endl;
			return;
		}
		switch (category) {
		case 0: foodExpense += amount;
			break;
		case 1: utilityExpense += amount;
			break;
		case 2: entertainmentExpense += amount;
			break;
		default: cout << "Invalid category." << endl;
			return;
		}
		budget -= amount;
	}

	virtual void showExpenses() const = 0;

	inline double getBudget() const {
		return budget;
	}

	inline double getTotalExpenses() const {
		return foodExpense + utilityExpense + entertainmentExpense;
	}

	virtual void saveToFile(ofstream& outFile) const {
		outFile << name << "\n" << budget << "\n" << foodExpense << "\n" << utilityExpense
			<< "\n" << entertainmentExpense << "\n";
	}

	virtual void loadFromFile(ifstream& inFile) {
		inFile >> budget >> foodExpense >> utilityExpense >> entertainmentExpense;
		inFile.ignore();
	}

	void showTotalExpenseGraph() const {
		
		int numStars = getTotalExpenses() / 1000;  
		cout << name << "'s Total Expense Graph: ";
		for (int i = 0; i < numStars; ++i) {
			cout << '*';
		}
		cout << " (" << getTotalExpenses() << " Rs)" << endl;
	}

};

class Father : public FamilyMember {
public:
	Father(string n, double b) : FamilyMember(n, b) {}

	void showExpenses() const {
		cout << name << "'s Expenses -\nFood: Rs" << foodExpense << "\nUtilities: Rs" << utilityExpense
			<< "\nEntertainment: Rs" << entertainmentExpense << "\n" << endl;
	}

	void saveToFile(ofstream& outFile) const {
		outFile << "\nFather\n";
		FamilyMember::saveToFile(outFile);
	}

	void loadFromFile(ifstream& inFile) {
		string name;
		getline(inFile, name);
		FamilyMember::loadFromFile(inFile);
	}
};

class Mother : public FamilyMember {
public:
	Mother(string n, double b) : FamilyMember(n, b) {}

	void showExpenses() const override {
		cout << name << "'s Expenses -\nFood: Rs" << foodExpense << "\nUtilities: Rs" << utilityExpense
			<< "\nEntertainment: Rs" << entertainmentExpense << "\n" << endl;
	}

	void saveToFile(ofstream& outFile) const {
		outFile << "\nMother\n";
		FamilyMember::saveToFile(outFile);
	}

	void loadFromFile(ifstream& inFile) {
		string name;
		getline(inFile, name);
		FamilyMember::loadFromFile(inFile);
	}
};

class Child : public FamilyMember {
public:
	Child(string n, double b) : FamilyMember(n, b) {}

	void showExpenses() const override {
		cout << name << "'s Expenses -\nFood: Rs" << foodExpense << "\nUtilities: Rs" << utilityExpense
			<< "\nEntertainment: Rs" << entertainmentExpense << "\n" << endl;
	}

	void saveToFile(ofstream& outFile) const {
		outFile << "\nChild\n";
		FamilyMember::saveToFile(outFile);
	}

	void loadFromFile(ifstream& inFile) {
		string name;
		getline(inFile, name);
		FamilyMember::loadFromFile(inFile);
	}
};

class Pet : public FamilyMember {
private:
	double petFoodExpense;
	double groomingExpense;
	double healthExpense;

public:
	Pet(string n, double b) : FamilyMember(n, b) {
		petFoodExpense = 0;
		groomingExpense = 0;
		healthExpense = 0;
	}

	void addExpense(int category, double amount) {
		if (amount < 0) {
			cout << "Amount cannot be negative." << endl;
			return;
		}
		if (amount > budget) {
			cout << "Not enough budget for this expense." << endl;
			return;
		}
		switch (category) {
		case 0: petFoodExpense += amount;
			break;
		case 1: groomingExpense += amount;
			break;
		case 2: healthExpense += amount;
			break;
		default: cout << "Invalid category for Pet." << endl;
			return;
		}
		budget -= amount;
	}

	void showExpenses() const {
		cout << "Pet's Expenses -\nFood: Rs" << petFoodExpense << "\nGrooming: Rs" << groomingExpense
			<< "\nHealth: Rs" << healthExpense << "\n" << endl;
	}

	inline double getTotalExpenses() const {
		return petFoodExpense + groomingExpense + healthExpense;
	}

	void saveToFile(ofstream& outFile) const {
		outFile << "Pet\n";
		outFile << petFoodExpense << "\n" << groomingExpense << "\n" << healthExpense << "\n";
		outFile << budget << "\n";
	}

	void loadFromFile(ifstream& inFile) {
		inFile >> petFoodExpense >> groomingExpense >> healthExpense >> budget;
		inFile.ignore();
	}

	void showTotalExpenseGraph() const {
		int numStars = getTotalExpenses() / 1000; 
		cout << name << "'s Total Expense Graph: ";
		for (int i = 0; i < numStars; ++i) 
		{
			cout << '*'; 
		}
		cout << " (" << getTotalExpenses() << " Rs)" << endl;
	}

};

void saveFamilyToFile(Father& father, Mother& mother, Child& child, Pet& pet) {
	ofstream outFile("expenses.txt");

	if (!outFile) {
		cout << "Opening file for writing!" << endl;
		return;
	}

	father.saveToFile(outFile);
	mother.saveToFile(outFile);
	child.saveToFile(outFile);
	pet.saveToFile(outFile);

	outFile.close();
	cout << "Family expenses saved to file!" << endl;
}

void loadFamilyFromFile(Father& father, Mother& mother, Child& child, Pet& pet) {
	ifstream inFile("expenses.txt");

	if (!inFile) {
		cout << "No saved data found, starting fresh!" << endl;
		return;
	}

	string label;
	getline(inFile, label);
	father.loadFromFile(inFile);
	getline(inFile, label);
	mother.loadFromFile(inFile);
	getline(inFile, label);
	child.loadFromFile(inFile);
	getline(inFile, label);
	pet.loadFromFile(inFile);

	inFile.close();
}

int main() {
	Father father("Father", 100000);
	Mother mother("Mother", 100000);
	Child child("Child", 5000);
	Pet pet("Pet", 10000);

	loadFamilyFromFile(father, mother, child, pet);

	int choice;
	do {
		cout << "\nFamily Expense Tracker\n";
		cout << "1. Add Expense\n";
		cout << "2. Display Expenses\n";
		cout << "3. Display Remaining Money\n";
		cout << "4. Display Total Expenses\n";
		cout << "5. Display Total Expense Graph\n"; 
		cout << "6. Save Data and Exit\n";
		cout << "Select an option: ";
		cin >> choice;

		if (choice == 1) {
			int memberChoice, category;
			double amount;

			cout << "Select Family Member (1: Father, 2: Mother, 3: Child, 4: Pet): ";
			cin >> memberChoice;

			switch (memberChoice) {
			case 1:
				cout << "Select Expense Category (0: Food, 1: Utilities, 2: Entertainment) ";
				cin >> category;
				cout << "Enter amount: ";
				cin >> amount;
				father.addExpense(category, amount);
				break;
			case 2:
				cout << "Select Expense Category (0: Food, 1: Utilities, 2: Entertainment) ";
				cin >> category;
				cout << "Enter amount: ";
				cin >> amount;
				mother.addExpense(category, amount);
				break;
			case 3:
				cout << "Select Expense Category (0: Food, 1: Utilities, 2: Entertainment) ";
				cin >> category;
				cout << "Enter amount: ";
				cin >> amount;
				child.addExpense(category, amount);
				break;
			case 4:
				cout << "(0: Pet Food, 1: Grooming, 2: Health):\n ";
				cin >> category;
				cout << "Enter amount: ";
				cin >> amount;
				if (category >= 0 && category <= 2) {
					pet.addExpense(category, amount);
				}
				else {
					cout << "Invalid category for Pet." << endl;
				}
				break;
			default: cout << "Invalid family member." << endl;
			}
		}
		else if (choice == 2) {
			father.showExpenses();
			mother.showExpenses();
			child.showExpenses();
			pet.showExpenses();
		}
		else if (choice == 3) {
			cout << "\nRemaining Money:\n";
			cout << "Father: Rs" << father.getBudget() << endl;
			cout << "Mother: Rs" << mother.getBudget() << endl;
			cout << "Child: Rs" << child.getBudget() << endl;
			cout << "Pet: Rs" << pet.getBudget() << endl;
		}
		else if (choice == 4) {
			double totalExpenses = father.getTotalExpenses() + mother.getTotalExpenses() + child.getTotalExpenses() + pet.getTotalExpenses();
			cout << "\nTotal Expenses: Rs" << totalExpenses << endl;
		}
		else if (choice == 5) { 
			father.showTotalExpenseGraph();
			mother.showTotalExpenseGraph();
			child.showTotalExpenseGraph();
			pet.showTotalExpenseGraph();
		}

	} while (choice != 6);
	saveFamilyToFile(father, mother, child, pet);
	cout << "Exiting!!" << endl;
	_getch();
}
