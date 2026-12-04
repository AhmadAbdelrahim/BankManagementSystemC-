#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsInputValidate.h"

using namespace std;

class clsFindCurrencyScreen : protected clsScreen
{
private:
   
    enum enChoice { eCode = 1, eCountry = 2 };

    static void __PrintCurrencyCard1(clsCurrency Currency)
    {
        cout << endl;
        cout << setw(33) << left << "" << "\tCurrency Card : \033[1;92m" << Currency.CurrencyCode() << "\033[0m\n";
        cout << setw(33) << left << "" << "\033[1;92m\t====================================\033[0m\n";
        cout << setw(33) << left << "" << "\tCountry  : " << "\033[1;92m" << Currency.Country() << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tCode     : " << "\033[1;92m" << Currency.CurrencyCode() << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tName     : " << "\033[1;92m" << Currency.CurrencyName() << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tRate(1$) = " << "\033[1;92m" << Currency.Rate() << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\033[1;92m\t====================================\033[0m";
        system("pause>0");
        cout << endl;
    }

    static void __PrintCurrencyCard2(clsCurrency Currency)
    {
        cout << endl;
        cout << setw(33) << left << "" << "\tCurrency Card : \033[1;91m" << Currency.Country() << "\033[0m\n";
        cout << setw(33) << left << "" << "\033[1;91m\t====================================\033[0m\n";
        cout << setw(33) << left << "" << "\tCountry  : " << "\033[1;91m" << Currency.Country() << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tCode     : " << "\033[1;91m" << Currency.CurrencyCode() << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tName     : " << "\033[1;91m" << Currency.CurrencyName() << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tRate(1$) = " << "\033[1;91m" << Currency.Rate() << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\033[1;91m\t====================================\033[0m";
        system("pause>0");
        cout << endl;

    }

    static void _ShowResult(clsCurrency Currency)
    {
        if (!Currency.IsEmpty())
        {
            cout << endl;
            cout << setw(33) << left << "" << "\033[1;32m\tCureency has been found...\033[0m\n";
            PlaySound(TEXT("mixkit-magic-festive-melody-2986.wav"), NULL, SND_ASYNC);

            __PrintCurrencyCard1(Currency);
        }
        else
        {
            cout << endl;
            cout << setw(33) << left << "" << "\a\033[1;31m\tCurrency counld not be found...\033[0m\n";
            __PrintCurrencyCard2(Currency);
        }
    }
    static void _ByCode()
    {
        string CurrencyCode = "";
        cout << setw(33) << left << "" << "\033[1;33m\tPlease Enter Courrency Code: \033[0m";
        CurrencyCode = clsInputValidate::ReadString();
        clsCurrency Currency = clsCurrency::FindByCode(CurrencyCode);
        _ShowResult(Currency);       
    }

    static void _ByCountry()
    {
        string Country = "";
        cout << setw(33) << left << "" << "\033[1;33m\tPlease Enter Country Name: \033[0m";
        Country = clsInputValidate::ReadString();
        clsCurrency Currency = clsCurrency::FindByCountry(Country);
        _ShowResult(Currency);        
    }

public:

    static void ShowFindCurrencyScreen()
    {
        string Title = "\t           Find Currency Screen          ";
        _DrawScreenHeader(Title);
        
        cout << "\n";
        cout << setw(33) << left << "" << "\tFind By: [1]\033[1;32mCode\033[0m / [2]\033[1;32mCountry\033[0m: ";
        
        enChoice ChoiceCurrency = (enChoice)clsInputValidate::ReadShortNumberBetween(1, 2, "\033[31m\t\t\t\t\tEnter Number Between [1 to 2]\033[0m: ");

        cout << "\n";
        switch (ChoiceCurrency)
        {
            case enChoice::eCode:
            {
               _ByCode();
               break;
            }
            case enChoice::eCountry:
            {
               _ByCountry();
               break;
            }
        }        
    }
};

