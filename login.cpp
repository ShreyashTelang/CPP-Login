#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <filesystem>
using namespace std;

class login {
    private:
    vector<string> password;
    vector<string> username;
    string user, pass;

    void load_users_from_file() {
        ifstream file("user.txt");
        while(file >> user >> pass) {
            username.push_back(user);
            password.push_back(pass);
        }
        file.close();
    }

    void save_to_file(string user, string pass) {
        ofstream file("user.txt", ios::app);
        file << user << " " << pass << endl;
        file.close();
    }


    public:

    login() {
        load_users_from_file();
    }

    void login_user() {
        int n;
        cout << "Enter the number of users: ";
        cin >> n;

        for (int i = 0; i < n; i++) {
            cout << "Enter username for user " << i + 1 << ": ";
            cin >> user;

            bool exists = false;
            for (int j = 0; j < username.size(); j++) {
                if (username[j] == user) {
                    exists = true;
                    cout << "Username already exists! Try again.\n";
                    break;
                }
            }

            if (exists) {
                i--;
                continue;
            }

            cout << "Enter password for user " << i + 1 << ": ";
            cin >> pass;

            username.push_back(user);
            password.push_back(pass);

            save_to_file(user, pass);
        }
    }
    

    void display_users() {
        if(username.empty()) {
            cout << "No users to display!\n" << endl;
            return;
        } else {
            cout << "Displaying users..." << endl;
            for(int i = 0; i < username.size(); i++) {
                cout << "Username: " << username[i] << endl;
                cout << "Password: " << password[i] << endl;
            }
        }
    }

    void authenticate_user() {
        string user, pass;
        cout << "Enter username to authenticate: ";
        cin >> user;
        cout << "Enter password to authenticate: ";
        cin >> pass;
        for(int i = 0; i < username.size(); i++) {
            if(username[i] == user && password[i] == pass) {
                cout << "Authentication successful!" << endl;
                return;
            }
        }
        cout << "Authentication failed!" << endl;
    }
};

int main() {
    int choice;
    login l;
    cout << filesystem::current_path()/"user.txt" << endl;
    while(true) {
        cout << "1. Login User" << endl;
        cout << "2. Display Users" << endl;
        cout << "3. Authenticate User" << endl;
        cout << "4. Exit\n" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        switch(choice) {
            case 1:
                l.login_user();
                break;
            case 2:
                l.display_users();
                break;
            case 3:
                l.authenticate_user();
                break;
            case 4:
                cout << "Exiting..." << endl;
                return 0;
            default:
                cout << "Invalid choice! Please try again." << endl;
        }
    }
    return 0;
}