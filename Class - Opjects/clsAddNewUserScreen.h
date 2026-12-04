#pragma once
#include<iostream>
#include<iomanip>
#include"clsScreen.h"
#include"clsUser.h"
#include"clsInputValidate.h"

using namespace std;

class clsAddNewUserScreen : protected clsScreen
{
private:

    static int _ReadPermissionsToSet() // مــــهـــــم جـــــــداً
    {
        int Permissions = 0;        
        cout << "\n";
        cout << setw(33) << left << "" << "\033[4;1;31m\tDo you want to give full access?\033[0m[Y/N]: ";
        
        if (clsInputValidate::ReadYesOrNo())
        {
            return  -1;
        }
        cout << "\n";
        cout << setw(33) << left << "" << "\t\033[4;1;92mChoose which you want to give access to:\033[0m\n\n";

        cout << setw(33) << left << "" << "\t\033[1;93mShow Client List?    \033[0m [Y/N]: ";
        if (clsInputValidate::ReadYesOrNo())
        {
            Permissions += clsUser::enPermissions::pListClients;
        }

        cout << setw(33) << left << "" << "\t\033[1;93mAdd New Client?      \033[0m [Y/N]: ";
        if (clsInputValidate::ReadYesOrNo())
        {
            Permissions += clsUser::enPermissions::pAddNewClient;
        }

        cout << setw(33) << left << "" << "\t\033[1;93mDelete Client?       \033[0m [Y/N]: ";
        if (clsInputValidate::ReadYesOrNo())
        {
            Permissions += clsUser::enPermissions::pDeleteClient;
        }

        cout << setw(33) << left << "" << "\t\033[1;93mUpdate Client?       \033[0m [Y/N]: ";
        if (clsInputValidate::ReadYesOrNo())
        {
            Permissions += clsUser::enPermissions::pUpdateClients;
        }

        cout << setw(33) << left << "" << "\t\033[1;93mFind Client?         \033[0m [Y/N]: ";
        if (clsInputValidate::ReadYesOrNo())
        {
            Permissions += clsUser::enPermissions::pFindClient;
        }

        cout << setw(33) << left << "" << "\t\033[1;93mTransactions?        \033[0m [Y/N]: ";
        if (clsInputValidate::ReadYesOrNo())
        {
            Permissions += clsUser::enPermissions::pTranactions;
        }

        cout << setw(33) << left << "" << "\t\033[1;93mManage Users?        \033[0m [Y/N]: ";
        if (clsInputValidate::ReadYesOrNo())
        {
            Permissions += clsUser::enPermissions::pManageUsers;
        }

        cout << setw(33) << left << "" << "\t\033[1;93mShow Login Register? \033[0m [Y/N]: ";
        if (clsInputValidate::ReadYesOrNo())
        {
            Permissions += clsUser::enPermissions::pShowLogInRegister;
        }
        return Permissions;
    }

    static void _ReadUserInfo(clsUser& User)
    {
        cout << "\n";
        cout << setw(33) << left << "" << "\033[1;93m\tEnter Password   : \033[0m";
        User.Password = clsInputValidate::ReadString();
        cout << "\n";

        cout << setw(33) << left << "" << "\033[1;93m\tEnter First Name : \033[0m";
        User.FirstName = clsInputValidate::ReadString();

        cout << setw(33) << left << "" << "\033[1;93m\tEnter Last Name  : \033[0m";
        User.LastName = clsInputValidate::ReadString();

        cout << setw(33) << left << "" << "\033[1;93m\tEnter Email      : \033[0m";
        User.Email = clsInputValidate::ReadString();

        cout << setw(33) << left << "" << "\033[1;93m\tEnter Phone      : \033[0m";
        User.Phone = clsInputValidate::ReadString();

       
        cout << setw(33) << left << "" << "\033[1;93m\tEnter Permissions: \033[0m";
        User.Permissions= _ReadPermissionsToSet();
    }

    static void _PrintUser(clsUser User)
    {
        cout << endl;
        cout << setw(33) << left << "" << "\tUser Card  : \033[1;92m" << User.FullName() << "\033[0m\n";
        cout << setw(33) << left << "" << "\033[1;95m\t====================================\033[0m\n";
        cout << setw(33) << left << "" << "\tUsername   : " << "\033[1;92m" << User.UserName<< "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tPassword   : " << "\033[1;92m" << User.Password << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tFirst Name : " << "\033[1;92m" << User.FirstName << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tLast Name  : " << "\033[1;92m" << User.LastName << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tFull Name  : " << "\033[1;92m" << User.FullName() << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tEmail      : " << "\033[1;92m" << User.Email << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tPhone      : " << "\033[1;92m" << User.Phone << "\033[0m" << endl;       
        cout << setw(33) << left << "" << "\tPermissions: " << "\033[1;92m" << User.Permissions << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\033[1;95m\t====================================\033[0m\n";
    }

public:
    static void ShowAddNewUserScreen()
    {
        string Title = "\t           Add New User Screen           ";
        //string SupTitle = "\n\t\t\t\t\tUser List(" + to_string(vUsers.size()) + ") User(s).";
        _DrawScreenHeader(Title);

        string UserName = "";

        cout << setw(33) << left << "" << "\033[1;93m\tPlease Enter Username:\033[1;92m ";
        UserName = clsInputValidate::ReadString();
        "\033[0m";

        while (clsUser::IsUserExist(UserName))
        {
            cout << endl;
            PlaySound(TEXT("mixkit-game-show-buzz-in-3090.wav"), NULL, SND_ASYNC);
            cout << setw(33) << left << "" << "\033[1;91m\tUsername Is Already Used,\033[0m\n";
            cout << setw(33) << left << "" << "\033[1;93m\tEnter another one: \033[0m";

            cout << "\033[1;92m"; UserName = clsInputValidate::ReadString(); cout << "\033[1;0m";
        }

        clsUser NewUser = clsUser::GetAddNewUserObject(UserName);

        _ReadUserInfo(NewUser);

        clsUser::enSaveResults SaveResult;

        SaveResult = NewUser.Save();

        switch (SaveResult)
        {
        case  clsUser::enSaveResults::svSucceeded:
        {
            cout << "\n";
            cout << setw(33) << left << "" << "\033[1;44m\t    User Addeded Successfully :-)   \033[0m";
            PlaySound(TEXT("mixkit-uplifting-bells-notification-938.wav"), NULL, SND_ASYNC);
            system("pause>0");
            cout << "\n";
            _PrintUser(NewUser);
            break;
        }
        case clsUser::enSaveResults::svFaildEmptyObject:
        {
            cout << "\n";
            PlaySound(TEXT("mixkit-game-show-buzz-in-3090.wav"), NULL, SND_ASYNC);
            cout << setw(33) << left << "" << "\033[1;31m\tError User was not saved because it's Empty\033[0m";
            break;
        }
        case clsUser::enSaveResults::svFaildUserExists:
        {
            cout << "\n";
            PlaySound(TEXT("mixkit-game-show-buzz-in-3090.wav"), NULL, SND_ASYNC);
            cout << setw(33) << left << "" << "\033[1;31m\tError User was not saved because Username is used!\033[0m\n";
            break;
        }
        }
    }
};

