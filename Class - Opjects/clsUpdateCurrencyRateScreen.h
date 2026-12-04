#pragma once
#include<iostream>
#include<iomanip>
#include"clsCurrency.h"
#include"clsScreen.h"
#include"clsInputValidate.h"

using namespace std;

class clsUpdateCurrencyRateScreen : protected clsScreen
{
private:  

    static float _ReadRate()
    {
        float _NewRate = 0;
        cout << endl;
        cout << setw(33) << left << "" << "\033[1;93m\tEnter New Rate: \033[0m";
        cout << "\033[1;32m"; _NewRate = clsInputValidate::ReadFloatNumber(); cout << "\033[0m";
        return _NewRate;
    }

    static void _PrintCurrencyCard1(clsCurrency Currency)
    {
        cout << endl;
        cout << setw(33) << left << "" << "\tCurrency Card: \033[1;92m" << Currency.CurrencyCode() << "\033[0m\n";
        cout << setw(33) << left << "" << "\033[1;92m\t====================================\033[0m\n";
        cout << setw(33) << left << "" << "\tCountry      : " << "\033[1;93m" << Currency.Country() << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tCode         : " << "\033[1;93m" << Currency.CurrencyCode() << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tName         : " << "\033[1;93m" << Currency.CurrencyName() << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tRate(1$)     = " << "\033[1;93m" << Currency.Rate() << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\033[1;92m\t====================================\033[0m\n";
    }   

    static void _PrintCurrencyCard2(clsCurrency Currency)
    {
        cout << endl;
        cout << setw(33) << left << "" << "\tCurrency Card: \033[1;92m" << Currency.CurrencyCode() << "\033[0m\n";
        cout << setw(33) << left << "" << "\033[1;92m\t====================================\033[0m\n";
        cout << setw(33) << left << "" << "\tCountry      : " << "\033[1;93m" << Currency.Country() << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tCode         : " << "\033[1;93m" << Currency.CurrencyCode() << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tName         : " << "\033[1;93m" << Currency.CurrencyName() << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\tRate(1$)     = " << "\033[1;92m" << Currency.Rate() << "\033[0m" << endl;
        cout << setw(33) << left << "" << "\033[1;92m\t====================================\033[0m\n";
    }

public:

    static void ShowUpdateCurrencyRateScreen()
    {
        string Title = "\t         Update Currency Screen          ";
        _DrawScreenHeader(Title);


        string CurrencyCode = "";
        cout << setw(33) << left << "" << "\033[1;33m\tPlease Enter Courrency Code: \033[0m";
        CurrencyCode = clsInputValidate::ReadString();                   

        while (!clsCurrency::IsCurrencyExist(CurrencyCode))
        {
            cout << endl;
            cout << setw(33) << left << "" << "\033[1;31m\tCurrency Code is not found, choose another one: \033[0m";
            CurrencyCode = clsInputValidate::ReadString();
        }

        clsCurrency Currency = clsCurrency::FindByCode(CurrencyCode);
        _PrintCurrencyCard1(Currency);

        cout << "\n";
        cout << setw(33) << left << "" << "\033[1;31m\tDo You Want To Update The Rate?\033[0m[Y/N]: ";

        if (clsInputValidate::ReadYesOrNo())
        {
            //cout << "\n";
            cout << setw(33) << left << "" << "\033[1;40m\t____________________________________\033[0m\n\n";
            cout << setw(33) << left << "" << "\033[103;30m\t        Update Currency Rate        \033[0m\n";
            cout << setw(33) << left << "" << "\033[1;40m\t____________________________________\033[0m\n";

            
            //cout << setw(33) << left << "" << "\033[1;33m\tEnter New Rate: \033[0m";  // هذا حلي
            //Currency.UpdateRate(clsInputValidate::ReadFloatNumber());                 // هذا حلي
            
            Currency.UpdateRate(_ReadRate());                                           // حل ابوهدهود
                       
            cout << "\n";
            cout << setw(33) << left << "" << "\033[1;45m\t  The Rate Updated Successfully :-) \033[0m";            
            PlaySound(TEXT("mixkit-fairy-teleport-868.wav"), NULL, SND_ASYNC);
            system("pause>0");
            cout << "\n";

            _PrintCurrencyCard2(Currency);
        }
    }

};

