#pragma once
#include<iostream>
#include<iomanip>
#include"clsScreen.h"
#include"clsUser.h"
#include"clsBankClient.h"
#include"clsInputValidate.h"

using namespace std;

class clsUpdateClientScreen : protected clsScreen
{
private:

    static bool _updateFirstName;
    static bool _updateLastName;
    static bool _updateFullName;
    static bool _updateEmail;
    static bool _updatePhone;
    static bool _updatePassword;
    static bool _updateBalance;
   
    static void _PrintClient1(clsBankClient Client)
    {
        cout << endl;
        cout << setw(33) << left << "" << "\tClient Card: \033[1;93m" << Client.FullName() << "\033[0m\n";
        cout << setw(33) << left << "" << "\033[1;96m\t====================================\033[0m\n";
        cout << setw(33) << left << "" << "\tPassword   : " << "\033[1;93m" << Client.PinCode << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tFirst Name : " << "\033[1;93m" << Client.FirstName << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tLast Name  : " << "\033[1;93m" << Client.LastName << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tFull Name  : " << "\033[1;93m" << Client.FullName() << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tEmail      : " << "\033[1;93m" << Client.Email << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tPhone      : " << "\033[1;93m" << Client.Phone << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tBalance    : " << "\033[1;93m" << Client.AccountBalance << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\033[1;96m\t====================================\033[0m\n";
    }
        
    static void _ReadClientInfo(clsBankClient& Client)
    {
        cout << "\n" << setw(33) << left << "" << "\033[40;91m\tDo You Want To Update Password  ?\033[0m[Y/N]: ";
        _updatePassword = clsInputValidate::ReadYesOrNo();
        if (_updatePassword)
        {
            cout << setw(33) << left << "" << "\033[1;93m\tEnter PinCode   : \033[0m";
            cout << "\033[1;32m"; Client.PinCode = clsInputValidate::ReadString(); cout << "\033[0m";
        }

        cout << "\n" << setw(33) << left << "" << "\033[40;91m\tDo You Want To Update First Name?\033[0m[Y/N]: ";
        _updateFirstName = clsInputValidate::ReadYesOrNo();
        if (_updateFirstName)
        {
            cout << setw(33) << left << "" << "\033[1;93m\tEnter First Name: \033[0m";
            cout << "\033[1;32m"; Client.FirstName = clsInputValidate::ReadString(); cout << "\033[0m";
        }

        cout << "\n" << setw(33) << left << "" << "\033[40;91m\tDo You Want To Update Last Name ?\033[0m[Y/N]: ";
        _updateLastName = clsInputValidate::ReadYesOrNo();
        if (_updateLastName)
        {
            cout << setw(33) << left << "" << "\033[1;93m\tEnter Last Name : \033[0m";
            cout << "\033[1;32m"; Client.LastName = clsInputValidate::ReadString(); cout << "\033[0m";
        }

        cout << "\n" << setw(33) << left << "" << "\033[40;91m\tDo You Want To Update Email     ?\033[0m[Y/N]: ";
        _updateEmail = clsInputValidate::ReadYesOrNo();
        if (_updateEmail)
        {
            cout << setw(33) << left << "" << "\033[1;93m\tEnter Email     : \033[0m";
            cout << "\033[1;32m"; Client.Email = clsInputValidate::ReadString(); cout << "\033[0m";
        }

        cout << "\n" << setw(33) << left << "" << "\033[40;91m\tDo You Want To Update Phone     ?\033[0m[Y/N]: ";
        _updatePhone = clsInputValidate::ReadYesOrNo();
        if (_updatePhone)
        {
            cout << setw(33) << left << "" << "\033[1;93m\tEnter Phone     : \033[0m";
            cout << "\033[1;32m"; Client.Phone = clsInputValidate::ReadString(); cout << "\033[0m";
        }

       

        cout << "\n" << setw(33) << left << "" << "\033[40;91m\tDo You Want To Update Balance   ?\033[0m[Y/N]: ";
        _updateBalance = clsInputValidate::ReadYesOrNo();
        if (_updateBalance)
        {
            cout << setw(33) << left << "" << "\033[1;93m\tEnter Balance   : \033[0m";
            cout << "\033[1;32m"; Client.AccountBalance = clsInputValidate::ReadFloatNumber(); cout << "\033[0m";
        }
    }


    static void _PrintClient3(clsBankClient Client)
    {
        cout << endl;
        cout << setw(33) << left << "" << "\tClient Card: \033[1;93m" << Client.FullName() << "\033[0m\n";
        cout << setw(33) << left << "" << "\033[1;96m\t====================================\033[0m\n";
        // تغيير لون النص بناءً على المتغيرات
        cout << setw(33) << left << "" << "\tPassword   : " << (_updatePassword ? "\033[1;32m" : "\033[1;93m") << Client.PinCode << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tFirst Name : " << (_updateFirstName ? "\033[1;32m" : "\033[1;93m") << Client.FirstName << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tLast Name  : " << (_updateLastName ? "\033[1;32m" : "\033[1;93m") << Client.LastName << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tFull Name  : " << (_updateFullName ? "\033[1;32m" : "\033[1;93m") << Client.FullName() << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tEmail      : " << (_updateEmail ? "\033[1;32m" : "\033[1;93m") << Client.Email << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tPhone      : " << (_updatePhone ? "\033[1;32m" : "\033[1;93m") << Client.Phone << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tBalance    : " << (_updateBalance ? "\033[1;32m" : "\033[1;93m") << Client.AccountBalance << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\033[1;96m\t====================================\033[0m\n";
    }
    

public:  
    
    static void ShowUpdateClientScreen()
    {
        if (!CheckAccessRights(clsUser::enPermissions::pUpdateClients))
        {
            return;
        }

        PlaySound(TEXT("mixkit-fairy-arcade-sparkle-866.wav"), NULL, SND_ASYNC);

        string Title = "\t           Update Client Screen          ";
        _DrawScreenHeader(Title);
               
        string AccountNumber = "";

        cout << setw(33) << left << "" << "\033[1;93m\tPlease Enter Account Number: \033[0m";
        cout << "\033[1;92m"; AccountNumber = clsInputValidate::ReadString(); cout << "\033[1;0m";

        while (!clsBankClient::IsClientExist(AccountNumber))
        {
            cout << endl;
            PlaySound(TEXT("mixkit-game-show-buzz-in-3090.wav"), NULL, SND_ASYNC);
            cout << setw(33) << left << "" << "\033[1;91m\tAccount number was not found,\033[0m\n";
            cout << setw(33) << left << "" << "\033[1;93m\tEnter another one: \033[0m";

            cout << "\033[1;92m"; AccountNumber = clsInputValidate::ReadString(); cout << "\033[1;0m";
        }


        clsBankClient Client1 = clsBankClient::Find(AccountNumber);
        _PrintClient1(Client1);

        cout << "\n" << setw(33) << left << "" << "\033[40;92m\tDo You Want To Update Client Data?\033[0m[Y/N]: ";
        if (clsInputValidate::ReadYesOrNo())
        {
            cout << "\n";
            cout << setw(33) << left << "" << "\033[1;40m\t____________________________________\033[0m\n\n";
            cout << setw(33) << left << "" << "\033[107;30m\t         Update Client Info         \033[0m\n";
            cout << setw(33) << left << "" << "\033[1;40m\t____________________________________\033[0m\n";

            _ReadClientInfo(Client1);

            clsBankClient::enSaveResults SaveResult;

            SaveResult = Client1.Save();

            switch (SaveResult)
            {
            case  clsBankClient::enSaveResults::svSucceeded:
            {
                cout << "\n";
                cout << setw(33) << left << "" << "\033[1;45m\tClient data updated successfully :-)\033[0m";
                PlaySound(TEXT("mixkit-fairy-teleport-868.wav"), NULL, SND_ASYNC);
                system("pause>0");
                cout << "\n";

                _PrintClient3(Client1);
                break;
            }
            case clsBankClient::enSaveResults::svFailedEmptyObject:
            {
                cout << "\n";
                cout << setw(33) << left << "" << "\033[1;31m\tError account was not saved because it's Empty\033[0m\n";
                break;
            }
            }
        }
    }
};