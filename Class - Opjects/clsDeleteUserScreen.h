#pragma once
#include<iostream>
#include<iomanip>
#include"clsUser.h"
#include"clsScreen.h"
#include"clsInputValidate.h"

using namespace std;


class clsDeleteUserScreen : protected clsScreen
{
private:
    static void _PrintUser(clsUser User)
    {
        cout << endl;
        cout << setw(33) << left << "" << "\tUser Card  : \033[1;91m" << User.FullName() << "\033[0m\n";
        cout << setw(33) << left << "" << "\033[1;93m\t====================================\033[0m\n";
        cout << setw(33) << left << "" << "\tUsername   : " << "\033[40;93m" << User.UserName << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tPassword   : " << "\033[40;93m" << User.Password << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tFirst Name : " << "\033[40;93m" << User.FirstName << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tLast Name  : " << "\033[40;93m" << User.LastName << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tFull Name  : " << "\033[40;93m" << User.FullName() << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tEmail      : " << "\033[40;93m" << User.Email << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tPhone      : " << "\033[40;93m" << User.Phone << "\033[0m" << endl;      
        cout << setw(33) << left << "" << "\tPermission : " << "\033[40;93m" << User.Permissions << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\033[1;93m\t====================================\033[0m\n";
    }

public:
    static void ShowDeleteUserScreen()
    {
        string Title = "\t            Delete User Screen           ";
        _DrawScreenHeader(Title);

        string Username = "";

        cout << setw(33) << left << "" << "\033[1;93m\tPlease Enter Username: \033[0m";
        cout << "\033[1;91m"; Username = clsInputValidate::ReadString(); cout << "\033[1;0m";

        while (!clsUser::IsUserExist(Username))
        {
            cout << endl;
            PlaySound(TEXT("mixkit-game-show-buzz-in-3090.wav"), NULL, SND_ASYNC);
            cout << setw(33) << left << "" << "\033[1;91m\tUsername was not found,\033[0m\n";
            cout << setw(33) << left << "" << "\033[1;93m\tEnter another one: \033[0m";

            cout << "\033[1;91m"; Username = clsInputValidate::ReadString(); cout << "\033[1;0m";
        }

        clsUser User1 = clsUser::Find(Username);
        _PrintUser(User1);

        cout << endl;
        cout << setw(33) << left << "" << "\033[1;31m\tDo you want to delete this User?\033[0m[Y/N]: ";
                
        if (clsInputValidate::ReadYesOrNo())
        {
            if (User1.Delete())
            {
                cout << "\n";
                cout << setw(33) << left << "" << "\033[1;41m\t    User Deleted Successfully...    \033[0m";
                
                PlaySound(TEXT("mixkit-cartoon-toy-whistle-616.wav"), NULL, SND_ASYNC);
                system("pause>0");
                cout << "\n";

                _PrintUser(User1);
            }
            else
            {               
                cout << "\n";
                cout << setw(33) << left << "" << "\033[1;93m\t=================================\033[0m\n";
                cout << setw(33) << left << "" << "\t|| \033[1;91m   You Can't Delete Admin\033[0m   ||\n";
                cout << setw(33) << left << "" << "\033[1;93m\t=================================\033[0m\n";
             
                    /*
                    cout << "\n";
                    cout << setw(33) << left << "" << "\033[1;31m\tError! User Was not Deleted\033[0m\n";
                    */                
            }
        }
    }

};

