#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <fstream>
#include <iomanip>
using namespace std;

struct Time
{
	short h, m, s;
};

ostream& operator << (ostream& out, const Time& time) {
	out << time.h << " " << time.m << " " << time.s;
	return out;
}

istream& operator >> (istream& in, Time& time) {
	in >> time.h >> time.m >> time.s;
	return in;
}

class Train
{
private:
	int number;
	Time departureTime;
	string destination;

public:
	Train() : number(0), destination("none") {
		departureTime.h = 0;
		departureTime.m = 0;
		departureTime.s = 0;
	}
	bool operator <(const Train& other) const {
		if (departureTime.h != other.departureTime.h)
			return departureTime.h < other.departureTime.h;
		if (departureTime.m != other.departureTime.m)
			return departureTime.m < other.departureTime.m;
		if (departureTime.s != other.departureTime.s)
			return departureTime.s < other.departureTime.s;
		return false;
	}

	int getNumber() {
		return number;
	}
	string getDestination() {
		return destination;
	}
	void PrintInfo() {
		cout << "Number: " << number << endl;
		cout << "Departure time (h m s): " << departureTime << endl;
		cout << "Destination: " << destination << endl;
	}
	void Information_About_Train() {
		cout << "Enter number of train: ";
		cin >> number;
		cout << "Enter departure time of train(h m s): ";
		cin >> departureTime;
		cout << "Enter destination: ";
		cin.ignore();
		getline(cin, destination);
	}
	void Edit_Time() {
		cout << "Enter new time: " << endl;
		cin >> departureTime;
	}
	friend ostream& operator << (ostream& out, const Train& train);
	friend istream& operator >> (istream& in, Train& train);
};

ostream& operator << (ostream& out, const Train& train) {
	out << train.number << endl;
	out << train.departureTime << endl;
	out << train.destination << endl;
	return out;
}

istream& operator >> (istream& in, Train& train) {
	in >> train.number >> train.departureTime;
	in.ignore();
	getline(in, train.destination);
	return in;
}

class Railway
{
	vector<Train> trains;

public:
	void Add_Train_To_System() {
		Train train;
		train.Information_About_Train();
		trains.push_back(train);
		cout << "Train added\n";
	}
	void Show_All() {
		if (trains.size() == 0) {
			cout << "No trains found!\n";
			return;
		}
		for (int i = 0; i < trains.size(); i++)
		{
			trains[i].PrintInfo();
		}
	}
	void Show_Train_By_Num() {
		int num;
		cout << "Enter number train: ";
		cin >> num;
		bool found = false;
		for (int i = 0; i < trains.size(); i++)
		{
			if (trains[i].getNumber() == num) {
				trains[i].PrintInfo();
				found = true;
				break;
			}
		}
		if (!found) {
			cout << "Train not found\n";
		}
	}
	void Edit_Time_By_Num() {
		int num;
		cout << "Enter number train: ";
		cin >> num;
		bool found = false;
		for (int i = 0; i < trains.size(); i++)
		{
			if (trains[i].getNumber() == num) {
				trains[i].Edit_Time();
				found = true;
				break;
			}
		}
		if (!found) {
			cout << "Train not found\n";
		}
	}
	void Edit_By_Time_Departure() {
		sort(trains.begin(), trains.end());
		cout << "Trains sorted" << endl;
	}
	void Show_Train_By_Des() {
		string name;
		cout << "Enter destination station: ";
		cin.ignore();
		getline(cin, name);
		bool found = false;
		for (int i = 0; i < trains.size(); i++)
		{
			if (trains[i].getDestination() == name) {
				trains[i].PrintInfo();
				found = true;
			}
		}
		if (!found) {
			cout << "Train not found\n";
		}
	}
	void Save() {
		ofstream out("Trains.txt", ios_base::out);
		if (out.is_open()) {
			for (int i = 0; i < trains.size(); i++) {
				out << trains[i];
			}
			out.close();
			cout << "Saved" << endl;
		}
		else {
			cout << "File can't be opened. Error!" << endl;
		}
	}
	void Load() {
		ifstream in("Trains.txt", ios_base::in);
		if (in.is_open()) {
			trains.clear();
			Train train;
			while (in >> train) {
				trains.push_back(train);
			}
			in.close();
			cout << "Loaded" << endl;
		}
		else {
			cout << "File can't be opened. Error!" << endl;
		}
	}
};

int main() {
	Railway st;
	int choice;

	do {
		cout << setw(14)<< "MENU" << endl;
		cout << setw(5) << "1. Add train" << endl;
		cout << setw(5) << "2. Show all trains" << endl;
		cout << setw(5) << "3. Find train by number" << endl;
		cout << setw(5) << "4. Edit departure time" << endl;
		cout << setw(5) << "5. Sort by departure time" << endl;
		cout << setw(5) << "6. Find trains by destination" << endl;
		cout << setw(5) << "7. Save to file" << endl;
		cout << setw(5) << "8. Load from file" << endl;
		cout << setw(5) << "0. Exit" << endl;
		cout << "Enter your choice: ";
		cin >> choice;

		switch (choice) {
		case 1:
			st.Add_Train_To_System();
			break;
		case 2:
			st.Show_All();
			break;
		case 3:
			st.Show_Train_By_Num();
			break;
		case 4:
			st.Edit_Time_By_Num();
			break;
		case 5:
			st.Edit_By_Time_Departure();
			break;
		case 6:
			st.Show_Train_By_Des();
			break;
		case 7:
			st.Save();
			break;
		case 8:
			st.Load();
			break;
		case 0:
			cout << "Goodbye!";
			break;
		default:
			cout << "Error incorrect choice";
		}
	} while (choice != 0);
}