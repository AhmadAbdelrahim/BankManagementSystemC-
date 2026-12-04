#pragma once
#include<iostream>
#include<iomanip>
#include"clsScreen.h"
#include"clsBankClient.h"
#include"clsUser.h"

using namespace std;

class clsClientListScreen : protected clsScreen
{

private:

    static void _PrintClientRecordLine(clsBankClient Client)
    {
        cout << setw(8) << left << "";
        cout << "\033[1;96m";
        cout << "| " << setw(15) << left << Client.AccountNumber();
        cout << "| " << setw(23) << left << Client.FullName();
        cout << "| " << setw(12) << left << Client.Phone;
        cout << "| " << setw(20) << left << Client.Email;
        cout << "| " << setw(10) << left << Client.PinCode;
        cout << "| " << setw(12) << left << Client.AccountBalance;
        cout << "\033[0m";
    }

public:

	static void ShowClientsList()
	{
        if (!CheckAccessRights(clsUser::enPermissions::pListClients))
        {
            return;
        }

        PlaySound(TEXT("mixkit-fairy-arcade-sparkle-866.wav"), NULL, SND_ASYNC);

        vector <clsBankClient> vClients = clsBankClient::GetClientsList();

        
        string Title = "\t           Clients List Screen           ";
        //string SupTitle = "\n\t\t\t\t\tClient List(" + to_string(vClients.size()) + ") Client(s).";
        _DrawScreenHeader(Title);

       // cout << "\033[1;32m";
        cout << "\033[1;32m\n\t\t\t\t\t\tClient List (" << vClients.size() << ") Client(s)" << "\033[0m";

        cout << "\033[1;33m";
        cout << setw(8) << left << "" << "\n\t_______________________________________________________"
            "______________________________________________\n\n";        
        cout << "\033[0m";

        cout << "\033[1;31m";
        cout << setw(8) << left << "";
        cout << "| " << left << setw(15) << "Accout Number";
        cout << "| " << left << setw(23) << "Client Name";
        cout << "| " << left << setw(12) << "Phone";
        cout << "| " << left << setw(20) << "Email";
        cout << "| " << left << setw(10) << "Pin Code";
        cout << "| " << left << setw(12) << "Balance";
        cout << "\033[0m";
        cout << "\033[1;33m";
        cout << setw(8) << left << "" << "\n\t_______________________________________________________"
            "______________________________________________\n\n";
        cout << "\033[0m";
        
        if (vClients.size() == 0)
        {
            cout << "\t\t\t\tNo Clients Available In the System!";
        }
        else
        {
            for (clsBankClient Client : vClients)
            {
                _PrintClientRecordLine(Client);
                cout << "\n";
            }
            cout << "\033[1;33m";
            cout << setw(8) << left << "" << "_______________________________________________________"
            "______________________________________________\n\n";
            cout << "\033[0m";
        }
    }

};

