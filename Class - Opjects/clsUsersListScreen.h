#pragma once
#include<iostream>
#include<iomanip>
#include<vector>
#include"clsScreen.h"
#include"clsUser.h"

using namespace std;

class clsUsersListScreen : protected clsScreen
{
private:

    static void _PrintUserRecordLine(clsUser User)
    {
        cout << setw(8) << left << "";
        cout << "\033[1;96m";
        cout << "| " << setw(15) << left << User.UserName;
        cout << "| " << setw(23) << left << User.FullName();
        cout << "| " << setw(12) << left << User.Phone;
        cout << "| " << setw(20) << left << User.Email;
        cout << "| " << setw(10) << left << User.Password;
        cout << "| " << setw(12) << left << User.Permissions;
        cout << "\033[0m";
    }

public:

    static void ShowUsersList()
    {

        vector <clsUser> vUsers = clsUser::GetUsersList();


        string Title = "\t            Users List Screen            ";
        //string SupTitle = "\n\t\t\t\t\tClient List(" + to_string(vClients.size()) + ") Client(s).";
        _DrawScreenHeader(Title);

        // cout << "\033[1;32m";
        cout << "\033[1;32m\n\t\t\t\t\t\t       [" << vUsers.size() << "] User(s)" << "\033[0m";
        

        cout << "\033[1;33m";
        cout << setw(8) << left << "" << "\n\t_______________________________________________________"
            "________________________________________________\n\n";
        cout << "\033[0m";

        cout << "\033[1;31m";
        cout << setw(8) << left << "";
        cout << "| " << left << setw(15) << "UserName";
        cout << "| " << left << setw(23) << "Full Name";
        cout << "| " << left << setw(12) << "Phone";
        cout << "| " << left << setw(20) << "Email";
        cout << "| " << left << setw(10) << "Password";
        cout << "| " << left << setw(12) << "Permission";
        cout << "\033[0m";
        cout << "\033[1;33m";
        cout << setw(8) << left << "" << "\n\t_______________________________________________________"
            "________________________________________________\n\n";
        cout << "\033[0m";

        if (vUsers.size() == 0)
        {
            cout << "\t\t\t\tNo Users Available In the System!";
        }
        else
        {
            for (clsUser User : vUsers)
            {
                _PrintUserRecordLine(User);
                cout << "\n";
            }
            cout << "\033[1;33m";
            cout << setw(8) << left << "" << "_______________________________________________________"
                "________________________________________________\n\n";
            cout << "\033[0m";
        }
        system("pause>0");
    }
};

