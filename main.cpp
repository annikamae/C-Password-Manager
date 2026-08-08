#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct PasswordRecord {
    string gmail;
    string appName;
    string password;
};

vector <PasswordRecord> passwordVault;

void displayMenu();
void enterPassword();
void accessPasswords();
void changePassword();
void deletePassword();
void listAllApps();
string createPin();
string pin;


int main(){
    cout << "====PASSWORD MANAGER====";
    int userEnter;
    displayMenu();

    do {
    cin >> userEnter;
    switch (userEnter) {
        case 1: enterPassword();
                break;
        case 2: accessPasswords();
                break;
        case 3: changePassword();
                break;
        case 4: deletePassword();
                break;
        default: cout << "Invalid input. Enter only numbers between 1-4.\n";
                break;
    }
    } while (userEnter!= 5);
    return 0;
}


void displayMenu(){
    cout << "\n( 1.) Enter a new password" << "\n";
    cout << "( 2.) Access a password" << "\n";
    cout << "( 3.) Change a password" << "\n";
    cout << "( 4.) Delete a password" << "\n";
}

void enterPassword(){
    PasswordRecord record;
    cout << "Enter gmail account for this to be associated with: ";
    cin >> record.gmail;

    if (record.gmail.empty()) {
        cout << "Gmail account cannot be empty. Please enter a valid gmail account." << endl;
        return;
    }

    else if (record.gmail.find('@') == string::npos || record.gmail.find('.') == string::npos) {
        cout << "Invalid gmail account. Please enter a valid gmail account." << endl;
        return;
    }

    else if (record.gmail.find(' ') != string::npos) {
        cout << "Gmail account cannot contain spaces. Please enter a valid gmail account." << endl;
        return;
    }

    cout << "Enter application/website name for this to be associated with: ";
    cin >> record.appName;

    if (record.appName.empty()) {
        cout << "Application/website name cannot be empty. Please enter a valid application/website name." << endl;
        return;
    }

    cin.ignore();

    do {
    cout << "Enter password: ";
    getline(cin, record.password);
    if (record.password.empty()) {
        cout << "Password cannot be empty. Please enter a valid password." << endl;
        return;
    }

    else if (record.password.length() < 8) {
        cout << "Password must be at least 8 characters long. Please enter a valid password." << endl;
        return;
    }

    else if (record.password.find(' ') != string::npos) {
        cout << "Password cannot contain spaces. Please enter a valid password." << endl;
        return;
    } } while (record.password.length() < 8 || record.password.find(' ') != string::npos);

    passwordVault.push_back(record);
    cout << "Password successfully added!\n";
    displayMenu();
}

string createPin() {
    string newPin;
    cout << "Enter an 8-character pin: ";
    cin >> newPin;
    return newPin;
    displayMenu();
}

void accessPasswords(){
    cout << "===ACCESS PASSWORDS===\n";
    if (pin.empty()) {
        cout << "You don't have a pin yet! Please create one first.\n";
        pin = createPin();
        cout << "Pin created successfully!\n";
    }

    string enteredPin;
    cout << "Enter your pin: ";
    cin >> enteredPin;
    cout << "\n";

    if (enteredPin != pin) {
        cout << "Incorrect pin. Access denied.\n";
        return;
    }
        listAllApps();
}


void listAllApps() {
    if (passwordVault.empty()) {
        cout << "Nothing to display here.\n";
        displayMenu();
    }

    cout << "===STORED PASSWORDS===\n";
    for (size_t i=0; i < passwordVault.size(); i++){
        cout << "Gmail: " << passwordVault[i].gmail << "\n";
        cout << "Application/Website Name: " << passwordVault[i].appName << "\n";
        cout << "Password: " << passwordVault[i].password << "\n";
        cout << "\n";
    }

    displayMenu();
}

void changePassword(){
    if (passwordVault.empty()){
        cout << "No passwords stored yet.";
        return; 
    }

    string appName, gmail;

    cout << "===CHANGE PASSWORD===\n";
    cout << "Input the website/app name: ";
    cin >> appName;
    cout << "Input  gmail: ";
    cin >> gmail;

    int foundIndex = -1;

    for (size_t i=0; i < passwordVault.size(); i++){
        if (passwordVault[i].appName == appName && passwordVault[i].gmail==gmail) {
            foundIndex = i;
            break;
        }
    }

        if (foundIndex == -1) {
            cout << "Those details do not exist in our records.\n";
            return;
        }

        string oldPassword;
        do {
            cout << "Enter old password: ";
            cin >> oldPassword;

            if (oldPassword != passwordVault[foundIndex].password){
                cout << "Wrong password! Try again.\n";
            }
        } while (oldPassword != passwordVault[foundIndex].password);

        string newPassword;
        cin.ignore();

        do {
            cout << "Enter new password: ";
            getline(cin, newPassword);

            if (newPassword.length() < 8){
                cout << "Password must be at least 8 characters long.\n";
            }

            else if (newPassword.find(' ') != string::npos) {
                cout << "Password cannot contain spaces.\n";
            }
        } while (newPassword.length() < 8 || newPassword.find(' ') != string::npos);
        
        passwordVault[foundIndex].password = newPassword;
        cout << "Password successfully changed!";
        displayMenu();
}

void deletePassword(){
    if (passwordVault.empty()){
        cout << "No passwords stored yet.";
        return; 
    }

    string appName, gmail;

    cout << "===DELETE A PASSWORD RECORD===\n";

    cout << "Input the website/app name: ";
    cin >> appName;
    cout << "Input  gmail: ";
    cin >> gmail;

    int foundIndex = -1;

    for (size_t i=0; i < passwordVault.size(); i++){
        if (passwordVault[i].appName == appName && passwordVault[i].gmail==gmail) {
            foundIndex = i;
            break;
        }
    }

        if (foundIndex == -1) {
            cout << "Those details do not exist in our records.\n";
            return;
        }
    
    string pass;
    
    do {
        cout << "Input the password to ensure deletion: ";
        cin >> pass;

        if (pass != passwordVault[foundIndex].password) {
            cout << "Incorrect password! Try again :( ";
        }
    } while (pass != passwordVault[foundIndex].password);
        passwordVault.erase(passwordVault.begin() + foundIndex);
        cout << "Password successfully deleted!\n";
        displayMenu();
}

