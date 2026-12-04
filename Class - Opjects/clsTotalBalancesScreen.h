#pragma once
#include <iostream>
#include "clsBankClient.h"
#include "clsInputValidate.h"
#include <iomanip>
#include "clsUtil.h"
#include "clsScreen.h"

using namespace std;

class clsTotalBalancesScreen : protected clsScreen
{
private:

    static void _PrintClientRecordBalanceLine(clsBankClient Client)
    {
        cout << setw(25) << left << "" << "\033[1;31m| \033[0m" << setw(15) << left << Client.AccountNumber();
        cout << "\033[1;31m| \033[0m" << setw(40) << left << Client.FullName();
        cout << "\033[1;31m| \033[0m" << "\033[1;32m" << setw(12) << left << Client.AccountBalance << "\033[0m";
    }

public:

    static void ShowTotalBalancesScreen()
    {
        vector <clsBankClient> vClients = clsBankClient::GetClientsList();

        string Title = "\t          Balances List Screen           ";
        _DrawScreenHeader(Title);

        // cout << "\033[1;32m";
        cout << "\033[1;32m\n\t\t\t\t\t\t  (" << vClients.size() << ") Client(s)" << "\033[0m";
        
        cout << setw(25) << left << "" << "\n\t\t\033[1;31m_______________________________________________________";
        cout << "__________________________\033[0m\n" << endl;

        cout << setw(25) << left << "" << "\033[1;31m| \033[0m" << left << setw(15) << "Accout Number";
        cout << "\033[1;31m| \033[0m" << left << setw(40) << "Client Name";
        cout << "\033[1;31m| \033[0m" << left << setw(12) << "Balance";
        
        cout << setw(25) << left << "" << "\t\t\033[1;31m_______________________________________________________";
        cout << "__________________________\033[0m\n" << endl;

        double TotalBalances = clsBankClient::GetTotalBalances();

        if (vClients.size() == 0)
            cout << "\t\t\t\t\tNo Clients Available In the System!";
        else

            for (clsBankClient Client : vClients)
            {
                _PrintClientRecordBalanceLine(Client);
                cout << endl;
            }
                
        cout << setw(16) << left << "" << "\033[1;31m_______________________________________________________";
        cout << "__________________________\033[0m\n\n";
               
        cout << setw(16) << left << "" << "Total Balances = " << "\033[1;32m" << TotalBalances << "\033[0m" 
            << " \033[1;33m( " << clsUtil::NumberToText(TotalBalances) << ")\033[0m";
        system("pause>0");
        cout << endl;
    }
};

