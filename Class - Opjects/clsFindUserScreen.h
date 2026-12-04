#pragma once
#include<iostream>
#include<iomanip>
#include"clsScreen.h"
#include"clsUser.h"
#include"clsInputValidate.h"

using namespace std;

class clsFindUserScreen : protected clsScreen
{
private:

    static void _PrintUser1(clsUser User)
    {
        cout << endl;
        cout << setw(33) << left << "" << "\tUser Card : \033[1;91m" << User.FullName() << "\033[0m\n";
        cout << setw(33) << left << "" << "\033[1;91m\t====================================\033[0m\n";
        //cout << setw(33) << left << "" << "\tUsername   : " << "\033[1;91m" << User.Username << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tPassword  : " << "\033[1;91m" << User.Password << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tFirst Name: " << "\033[1;91m" << User.FirstName << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tLast Name : " << "\033[1;91m" << User.LastName << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tFull Name : " << "\033[1;91m" << User.FullName() << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tEmail     : " << "\033[1;91m" << User.Email << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tPhone     : " << "\033[1;91m" << User.Phone << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tPermission: " << "\033[1;91m" << User.Permissions << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\033[1;91m\t====================================\033[0m\n";
    }

    static void _PrintUser2(clsUser User)
    {
        cout << endl;
        cout << setw(33) << left << "" << "\tUser Card : \033[1;92m" << User.FullName() << "\033[0m\n";
        cout << setw(33) << left << "" << "\033[1;92m\t====================================\033[0m\n";
        //cout << setw(33) << left << "" << "\tUsername   : " << "\033[1;92m" << User.Username << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tPassword  : " << "\033[1;92m" << User.Password << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tFirst Name: " << "\033[1;92m" << User.FirstName << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tLast Name : " << "\033[1;92m" << User.LastName << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tFull Name : " << "\033[1;92m" << User.FullName() << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tEmail     : " << "\033[1;92m" << User.Email << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tPhone     : " << "\033[1;92m" << User.Phone << "\033[0m" << endl;       
        cout << setw(33) << left << "" << "\tPermission: " << "\033[1;92m" << User.Permissions << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\033[1;92m\t====================================\033[0m\n";
    }

public:

    static void ShowFindUserScreen()
    {
        string Title = "\t             Find User Screen            ";
        _DrawScreenHeader(Title);

        string Username = "", Password = "";

        cout << setw(33) << left << "" << "\033[1;33m\tPlease Enter Username: \033[0m";
        cout << "\033[1;92m"; Username = clsInputValidate::ReadString(); cout << "\033[1;0m";

        /* while (!clsUser::IsUserExist(Username))
         {
             cout << endl;
             cout << setw(33) << left << "" << "\033[1;31m\tAccount number is not found, choose another one: \033[0m";
             Username = clsInputValidate::ReadString();
         }
         */
        clsUser User1 = clsUser::Find(Username);

        if (!User1.IsEmpty())
        {
            cout << endl;
            cout << setw(33) << left << "" << "\033[1;32m\tUser has been found...\033[0m\n";
            PlaySound(TEXT("mixkit-magic-festive-melody-2986.wav"), NULL, SND_ASYNC);

            _PrintUser2(User1);
        }
        else
        {
            cout << endl;
            cout << setw(33) << left << "" << "\a\033[1;31m\tUser counld not be found...\033[0m\n";
            
            _PrintUser1(User1);
        }
    }
};

