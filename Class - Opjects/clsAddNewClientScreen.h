#pragma once
#include<iostream>
#include<iomanip>
#include<windows.h>
#include"clsUtil.h"
#include"clsScreen.h"
#include"clsBankClient.h"
#include"clsInputValidate.h"

using namespace std;

class clsAddNewClientScreen : protected clsScreen
{
private:

    static void _ReadClientInfo(clsBankClient& Client)
    {
        //clsUtil::ESC_To_ReturnToMainMenu();

        cout << "\n";
        cout << setw(33) << left << "" << "\033[1;93m\tEnter PinCode   : \033[0m";
        cout << "\033[1;92m"; Client.PinCode = clsInputValidate::ReadString(); cout << "\033[1;0m";

        cout << setw(33) << left << "" << "\033[1;93m\tEnter First Name: \033[0m";
        cout << "\033[1;92m"; Client.FirstName = clsInputValidate::ReadString(); cout << "\033[1;0m";

        cout << setw(33) << left << "" << "\033[1;93m\tEnter Last Name : \033[0m";
        cout << "\033[1;92m"; Client.LastName = clsInputValidate::ReadString(); cout << "\033[1;0m";

        cout << setw(33) << left << "" << "\033[1;93m\tEnter Email     : \033[0m";
        cout << "\033[1;92m"; Client.Email = clsInputValidate::ReadString(); cout << "\033[1;0m";

        cout << setw(33) << left << "" << "\033[1;93m\tEnter Phone     : \033[0m";
        cout << "\033[1;92m"; Client.Phone = clsInputValidate::ReadString(); cout << "\033[1;0m";
      
        cout << setw(33) << left << "" << "\033[1;93m\tEnter Balance   : \033[0m";
        cout << "\033[1;92m"; Client.AccountBalance = clsInputValidate::ReadDblNumber(); cout << "\033[1;0m";
    }

    static void _PrintClient(clsBankClient Client)
    {
        cout << endl;
        cout << setw(33) << left << "" << "\tClient Card: \033[1;92m" << Client.FullName() << "\033[0m\n";
        cout << setw(33) << left << "" << "\033[1;95m\t====================================\033[0m\n";
        cout << setw(33) << left << "" << "\tAcc. Number: " << "\033[1;92m" << Client.AccountNumber() << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tPassword   : " << "\033[1;92m" << Client.PinCode << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tFirst Name : " << "\033[1;92m" << Client.FirstName << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tLast Name  : " << "\033[1;92m" << Client.LastName << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tFull Name  : " << "\033[1;92m" << Client.FullName() << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tEmail      : " << "\033[1;92m" << Client.Email << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tPhone      : " << "\033[1;92m" << Client.Phone << "\033[0m" << endl;      
        cout << setw(33) << left << "" << "\tBalance    : " << "\033[1;92m" << Client.AccountBalance << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\033[1;95m\t====================================\033[0m\n";        
    }

public:
	static void ShowAddNewClientScreen()
	{
        if (!CheckAccessRights(clsUser::enPermissions::pAddNewClient))
        {
            return;
        }

        PlaySound(TEXT("mixkit-fairy-arcade-sparkle-866.wav"), NULL, SND_ASYNC);

        string Title = "\t          Add New Client Screen          ";
        //string SupTitle = "\n\t\t\t\t\tClient List(" + to_string(vClients.size()) + ") Client(s).";
        _DrawScreenHeader(Title);

            string AccountNumber = "";

            cout << setw(33) << left << "" << "\033[1;36m\tPlease Enter Account Number: \033[0m";
            cout << "\033[1;92m"; AccountNumber = clsInputValidate::ReadString(); cout << "\033[1;0m";

            while (clsBankClient::IsClientExist(AccountNumber))
            {
                cout << endl;
                cout << setw(33) << left << "" << "\a\033[1;91m\tAccount Number Is Already Used,\033[0m";

                /*
                system("pause>0");
                system("cls");

                string Title = "\t          Add New Client Screen          ";
                _DrawScreenHeader(Title);
                */

                cout << setw(33) << left << "" << "\033[1;93m\tEnter another one: \033[0m";

                cout << "\033[1;92m"; AccountNumber = clsInputValidate::ReadString(); cout << "\033[1;0m";
            }

            clsBankClient NewClient = clsBankClient::GetAddNewClientObject(AccountNumber);

            _ReadClientInfo(NewClient);

            clsBankClient::enSaveResults SaveResult;

            SaveResult = NewClient.Save();

            switch (SaveResult)
            {
            case  clsBankClient::enSaveResults::svSucceeded:
            {
                cout << "\n\n";
                cout << setw(33) << left << "" << "\033[1;44m\t  Account Addeded Successfully :-)  \033[0m";
                PlaySound(TEXT("mixkit-uplifting-bells-notification-938.wav"), NULL, SND_ASYNC);
                system("pause>0");
                cout << "\n";
                _PrintClient(NewClient);
                break;
            }
            case clsBankClient::enSaveResults::svFailedEmptyObject:
            {
                cout << "\n";
                cout << setw(33) << left << "" << "\033[1;31m\\atError account was not saved because it's Empty\033[0m";
                break;
            }
            case clsBankClient::enSaveResults::svFailedAccountNumberExist:
            {
                cout << "\n";
                cout << setw(33) << left << "" << "\033[1;31m\a\tError account was not saved because account number is used!\033[0m\n";
                break;
            }
            }
	}
};

