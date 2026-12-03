#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <limits>
#include <algorithm>
using namespace std;

struct Donor {
    int id;
    string name;
    int age;
    string bloodGroup;
    string phone;
    string city;
};

const string FILE_NAME = "donors.txt";

vector<Donor> loadDonors() {
    vector<Donor> donors;
    ifstream file(FILE_NAME);
    Donor d;

    while (file >> d.id) {
        file.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(file, d.name);
        file >> d.age;
        file >> d.bloodGroup;
        file >> d.phone;
        file.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(file, d.city);
        donors.push_back(d);
    }
    return donors;
}

void saveDonors(const vector<Donor>& donors) {
    ofstream file(FILE_NAME);
    for (const Donor& d : donors) {
        file << d.id << '\n'
             << d.name << '\n'
             << d.age << '\n'
             << d.bloodGroup << '\n'
             << d.phone << '\n'
             << d.city << '\n';
    }
}

void addDonor(vector<Donor>& donors) {
    Donor d;
    d.id = donors.empty() ? 1 : donors.back().id + 1;

    cout << "\nEnter donor name: ";
    getline(cin >> ws, d.name);
    cout << "Enter age: ";
    cin >> d.age;
    cout << "Enter blood group (e.g. A+, O-): ";
    cin >> d.bloodGroup;
    cout << "Enter phone number: ";
    cin >> d.phone;
    cout << "Enter city: ";
    getline(cin >> ws, d.city);

    donors.push_back(d);
    saveDonors(donors);
    cout << "\nDonor added successfully. Donor ID: " << d.id << "\n";
}

void displayDonors(const vector<Donor>& donors) {
    if (donors.empty()) {
        cout << "\nNo donor records found.\n";
        return;
    }

    cout << "\n---------------- DONOR RECORDS ----------------\n";
    for (const Donor& d : donors) {
        cout << "ID: " << d.id
             << "\nName: " << d.name
             << "\nAge: " << d.age
             << "\nBlood Group: " << d.bloodGroup
             << "\nPhone: " << d.phone
             << "\nCity: " << d.city
             << "\n-----------------------------------------------\n";
    }
}

void searchByBloodGroup(const vector<Donor>& donors) {
    string group;
    cout << "\nEnter blood group to search: ";
    cin >> group;

    bool found = false;
    for (const Donor& d : donors) {
        if (d.bloodGroup == group) {
            cout << "\nID: " << d.id
                 << " | Name: " << d.name
                 << " | Phone: " << d.phone
                 << " | City: " << d.city << '\n';
            found = true;
        }
    }

    if (!found) cout << "\nNo donor found for blood group " << group << ".\n";
}

void searchByCity(const vector<Donor>& donors) {
    string city;
    cout << "\nEnter city to search: ";
    getline(cin >> ws, city);

    bool found = false;
    for (const Donor& d : donors) {
        if (d.city == city) {
            cout << "\nID: " << d.id
                 << " | Name: " << d.name
                 << " | Blood Group: " << d.bloodGroup
                 << " | Phone: " << d.phone << '\n';
            found = true;
        }
    }

    if (!found) cout << "\nNo donor found in " << city << ".\n";
}

void deleteDonor(vector<Donor>& donors) {
    int id;
    cout << "\nEnter donor ID to delete: ";
    cin >> id;

    auto it = remove_if(donors.begin(), donors.end(),
                        [id](const Donor& d) { return d.id == id; });

    if (it == donors.end()) {
        cout << "\nDonor ID not found.\n";
        return;
    }

    donors.erase(it, donors.end());
    saveDonors(donors);
    cout << "\nDonor record deleted successfully.\n";
}

int main() {
    vector<Donor> donors = loadDonors();
    int choice;

    do {
        cout << "\n========== BLOOD DONOR REGISTRY SYSTEM ==========\n";
        cout << "1. Add New Donor\n";
        cout << "2. View All Donors\n";
        cout << "3. Search Donor by Blood Group\n";
        cout << "4. Search Donor by City\n";
        cout << "5. Delete Donor Record\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "\nPlease enter a valid number.\n";
            continue;
        }

        switch (choice) {
            case 1: addDonor(donors); break;
            case 2: displayDonors(donors); break;
            case 3: searchByBloodGroup(donors); break;
            case 4: searchByCity(donors); break;
            case 5: deleteDonor(donors); break;
            case 0: cout << "\nThank you for using the system!\n"; break;
            default: cout << "\nInvalid choice. Try again.\n";
        }
    } while (choice != 0);

    return 0;
}
