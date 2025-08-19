#include <iostream>
#include <fstream>
#include <string>
#include <limits>
// This is for output colour
#define RESET   "\033[0m"
#define BLUE    "\033[34m"
#define RED     "\033[31m"
#define YELLOW  "\033[33m"
#define MAGENTA "\033[35m"
#define CYAN    "\033[36m"
#define WHITE   "\033[37m"
#define GREEN   "\033[32m"
#define BOLD_CYAN    "\033[1;36m"
#define PINK "\033[38;5;206m"

using namespace std;
void addval();
void search();
void del();
void show(); 
void save();
void displayFromFile();
void user();
void bill(int qu, int price);
// stucture 
struct pharmacy {
    string id;
    string name;
    int quantity;
    int price;
};
// array to store medicine data 
pharmacy phar[100];
int k = 0; // Global variable to track the number of medicines
int rock;
int option;
int billtotal = 0;

// function to add medicine 
void addval() {
    string choice;
    // used do while loop 
    do {
        cout <<GREEN<< "Id :";
        cin >> phar[k].id;
        cout << GREEN << "Name :";
        cin >> phar[k].name;
        cout <<GREEN << "Quantity :";
        cin >> phar[k].quantity;
        cout << GREEN << "Price :";
        cin >> phar[k].price;
        cout <<BLUE<< "Saved successfully\n";
    again:
        cout<< CYAN << "Enter 0 for main manu or 1 for continue ";

        while (true) {
            cin >> choice;
            cin.clear(); // Clear the error flag
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Discard invalid input

            if (isdigit(choice[0])) {
                break; // Break the loop if the input is a valid integer
            }
            else {
                cout <<RED<< "Invalid input. Please enter a number again:\n ";
                goto again;
            }
        }

        rock = stoi(choice);
        k++;
    } while (rock != 0 && rock == 1);
}

void search() {
    int m = 0;
    string n;
    cout << "Enter name for search\n";
    cin >> n;
    for (int i = 0; i < k; i++) {
        if (n == phar[i].name) {
            cout <<GREEN<< i + 1 << " Id :" << phar[i].id << endl;
            cout <<GREEN<< " name :" << phar[i].name << endl;
            cout <<GREEN<< " quantity :" << phar[i].quantity << endl;
            cout<<GREEN << " price:" << phar[i].price << endl << endl;
            m++;
        }
    }
    if (m == 0) {
        cout <<CYAN<< "Medicine not found\n\n";
    }
}

void del() {
    string n;
    cout << "Enter name for delete medicine\n";
    cin >> n;
    int f = 0;
    for (int i = 0; i < k; i++) {
        if (n == phar[i].name) {
            for (int j = i; j < k - 1; j++) {
                phar[j] = phar[j + 1];
            }
            k--;
            f++;
            cout <<CYAN<< "Deleted successfully" << endl;
        }
    }
    if (f == 0) {
        cout <<CYAN<< "  Medicine not found" << endl;
    }
}

void show() {
    for (int i = 0; i < k; i++) {
        cout << MAGENTA <<" Id :" << phar[i].id << endl;
        cout << " name :" << phar[i].name << endl;
        cout << " quantity :" << phar[i].quantity << endl;
        cout << " price:" << phar[i].price << endl << endl;
    }
}

void save() {
    ofstream outFile("pharmacy_data.txt");
    if (outFile.is_open()) {
        for (int i = 0; i < k; i++) {
            outFile << "ID: " << phar[i].id << "\n";
            outFile << "Name: " << phar[i].name << "\n";
            outFile << "Quantity: " << phar[i].quantity << "\n";
            outFile << "Price: " << phar[i].price << "\n\n";
        }
        cout<<CYAN << "Data saved to file successfully.\n";
        outFile.close();
    }
    else {
        cout<<RED << "Unable to open the file.\n";
    }
}

void displayFromFile() {
    ifstream inFile("pharmacy_data.txt");
    if (inFile.is_open()) {
        cout<<CYAN << "Data from file:\n";
        string line;
        while (getline(inFile, line)) {
            cout <<GREEN<< line << endl;
        }
        inFile.close();
    }
    else {
        cout <<RED<< "Unable to open the file.\n";
    }
}

void bill(int qu, int price) {
    int ch;

    int bill = qu * price;
    billtotal = billtotal + bill;
    cout <<CYAN<< "Enter 1 for continue purchasing 2 for  bill";
    cin >> ch;
    if (ch == 1) {
        user();

    }
    else {
        cout <<PINK << "Your total bill is \n " << billtotal << endl;
        cout<<GREEN << "\t\t===================Thank you for purchasing====================\n\n";
    }
}

void user() {
    cout<<CYAN << "\t\t\t    Welcome to Ahmad pharmacy \n";
    cout << "\t\t==================================================\n\n";
    cout << "\t\t--------------------------------------------------\n";
    string h;
    int price;
    int w = 0;
    int qu;
    cout << "Enter name of medicine\n";
    cin >> h;
    for (int i = 0; i < k; i++) {
        if (h == phar[i].name) {
            cout << "Enter medicine  quantity ";
            cin >> qu;
            price = phar[i].price;
            phar[i].quantity = phar[i].quantity - qu;

            bill(qu, price);


            w++;
        }//if

    }// loop
    if (w == 0) {
        cout <<CYAN<< "Sorry medicine is not available ";

    }
}//function
void changeprice() {
    int m = 0;
    int ab;
    int h;
    string n;
    cout << "Enter name for search\n";
    cin >> n;
    for (int i = 0; i < k; i++) {
        if (n == phar[i].name) {
            cout << "Enter new price";
            cin >> h;
            phar[i].price = h;
            m++;

        }
    }
    if (m == 0) {
        cout << "Medicine  not found";
    }
}

int main() {

    string value;

    while (true) {
        cout << CYAN <<"\t\t\t    Pharmacy Management System\n";
        cout << CYAN <<"\t\t==================================================\n\n";
        cout << "\t\t--------------------------------------------------\n";
        cout <<YELLOW <<"1. for add medicine :\n";
        cout <<YELLOW <<"2. for search medicine :\n";
        cout <<YELLOW<<"3. for delete medicine :\n";
        cout << YELLOW << "4.for change price \n";
        cout <<YELLOW <<"5. for save all medicine to file:\n";
        cout <<YELLOW<<"6. for data from file\n";
        cout << YELLOW << "7.  for purchasing :\n";
        cout << YELLOW << "8. for show all medicine :\n";
        cout << YELLOW << "9. for exit\n";

    start:
        cout <<WHITE "Enter no \n ";

        while (true) {
            cin >> value;
            cin.clear(); // Clear the error flag
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Discard invalid input

            if (isdigit(value[0])) {
                break; // Break the loop if the input is a valid integer
            }
            else {
                cout <<RED<< "Invalid input. Please enter a number again:\n ";
                goto start;
            }
        }

        int choice = stoi(value); // Convert string to int

        switch (choice) {
        case 1:
            addval();
            break;
        case 2:
            search();
            break;
        case 3:
            del();
            break;
        case 4:
            changeprice();
            break;
        case 5:
            save();
            break;
        case 6:
            displayFromFile();
            break;
        case 7:
            user();
            break;
        case 8:
            show();
          
            break;
        case 9:
            cout <<GREEN <<"Thank you for visiting my pharmacy system. \n ";
            exit(10);

        } // switch
    } // while
    return 0;

}



