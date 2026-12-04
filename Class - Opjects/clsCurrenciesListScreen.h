#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsCurrency.h"

using namespace std;

class clsCurrenciesListScreen : protected clsScreen
{
private:

    static void _PrintCurrencyRecordLine(clsCurrency Currency)
    {
        cout << setw(8) << left << "";
        cout << "\033[1;96m";
        cout << "| " << setw(30) << left << Currency.Country();
        cout << "\033[1;93m";
        cout << "| " << setw(6) << left << Currency.CurrencyCode();
        cout << "| " << setw(40) << left << Currency.CurrencyName();
        cout << "\033[1;92m";
        cout << "| " << setw(10) << left << Currency.Rate();
        cout << "\033[0m";
    }

public:
	static void ShowCurrenciesListScreen()
	{
        vector <clsCurrency> vCurrency = clsCurrency::GetCurrencyList();


        string Title = "\t          Currencies List Screen         ";
        //string SupTitle = "\n\t\t\t\t\tClient List(" + to_string(vClients.size()) + ") Client(s).";
        _DrawScreenHeader(Title);

        // cout << "\033[1;32m";
        cout << "\n\t\t\t\t\t\t     [\033[1;91m" << vCurrency.size() << "\033[0m] Currencies";

        cout << "\033[1;33m";
        cout << setw(8) << left << "" << "\n\t_______________________________________________________"
            "________________________________________________\n\n";
        cout << "\033[0m";

        cout << "\033[1;31m";
        cout << setw(8) << left << "";
        cout << "| " << left << setw(30) << "Country";
        cout << "| " << left << setw(6) << "Code";
        cout << "| " << left << setw(40) << "Name";
        cout << "| " << left << setw(10) << "Rate/(1$)";       
        cout << "\033[0m";
        cout << "\033[1;33m";
        cout << setw(8) << left << "" << "\n\t_______________________________________________________"
            "________________________________________________\n\n";
        cout << "\033[0m";

        if (vCurrency.size() == 0)
        {
            cout << "\t\t\t\tNo Currencies Available In the System!";
        }
        else
        {
            for (clsCurrency Currency : vCurrency)
            {
                _PrintCurrencyRecordLine(Currency);
                cout << "\n";
            }
            cout << "\033[1;33m";
            cout << setw(8) << left << "" << "_______________________________________________________"
                "________________________________________________\n\n";
            cout << "\033[0m";
        }
	}
};

