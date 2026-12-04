#pragma once
#include<iostream>
#include<iomanip>
#include"clsCurrency.h"
#include"clsInputValidate.h"
#include"clsScreen.h"

using namespace std;

class clsCurrencyCalculatorScreen : protected clsScreen
{
private:

	static float _ReadAmount()
	{
		float Amount = 0;
		//cout << endl;
		cout << setw(33) << left << "" << "\033[1;96m\tEnter Amount To Exchange: \033[0m";
		cout << "\033[1;91m"; Amount = clsInputValidate::ReadFloatNumber();	cout << "\033[0m";

		return Amount;
	}


	static void _PrintCurrencyCard1(clsCurrency Currency, string Title = " ")
	{
		cout << setw(33) << left << "" << "\t" << Title;
		cout << "\n";
		cout << setw(33) << left << "" << "\033[1;91m\t====================================\033[0m\n";
		cout << setw(33) << left << "" << "\tCountry  : " << "\033[1;93m" << Currency.Country() << "\033[0m" << endl;
		cout << setw(33) << left << "" << "\tCode     : " << "\033[1;91m" << Currency.CurrencyCode() << "\033[0m" << endl;
		cout << setw(33) << left << "" << "\tName     : " << "\033[1;93m" << Currency.CurrencyName() << "\033[0m" << endl;
		cout << setw(33) << left << "" << "\tRate(1$) = " << "\033[1;92m" << Currency.Rate() << "\033[0m" << endl;
		cout << setw(33) << left << "" << "\033[1;91m\t====================================\033[0m\n";
	}

	static void _PrintCurrencyCard2(clsCurrency Currency, string Title = " ")
	{
		cout << setw(33) << left << "" << "\t" << Title;
		cout << "\n";
		cout << setw(33) << left << "" << "\033[1;92m\t====================================\033[0m\n";
		cout << setw(33) << left << "" << "\tCountry  : " << "\033[1;93m" << Currency.Country() << "\033[0m" << endl;
		cout << setw(33) << left << "" << "\tCode     : " << "\033[1;92m" << Currency.CurrencyCode() << "\033[0m" << endl;
		cout << setw(33) << left << "" << "\tName     : " << "\033[1;93m" << Currency.CurrencyName() << "\033[0m" << endl;
		cout << setw(33) << left << "" << "\tRate(1$) = " << "\033[1;92m" << Currency.Rate() << "\033[0m" << endl;
		cout << setw(33) << left << "" << "\033[1;92m\t====================================\033[0m\n";
	}

	static clsCurrency _GetCurrency(string Message)
	{
		string CurrencyCode = "";
		
		//cout << "\n";
		cout << setw(33) << left << "" << "\033[1;93m" << Message << "\033[0m";
		cout << "\033[1;92m"; CurrencyCode = clsInputValidate::ReadString(); cout << "\033[0m";
		
		while (!clsCurrency::IsCurrencyExist(CurrencyCode))
		{
			//cout << endl;
			cout << setw(33) << left << "" << "\a\033[1;91m\tCurrency Code is not found,\033[0m\n";
			cout << setw(33) << left << "" << "\033[1;93m\tEnter another one: \033[0m";

			cout << "\033[1;92m"; CurrencyCode = clsInputValidate::ReadString(); cout << "\033[0m\n";
		}
		
		clsCurrency Currency = clsCurrency::FindByCode(CurrencyCode);
		
		return Currency;
	}

	static void _PrintCalculationsResults(float Amount, clsCurrency Currency1, clsCurrency Currency2)
	{
		// اضافة من عندي
		cout << endl;
		cout << setw(33) << left << "" << "\t------------------------------------\n";
		cout << setw(33) << left << "" << "\tConvert From \033[1;91m" << Currency1.CurrencyCode();
		cout << "\033[0m To \033[1;92mUSD\033[0m";
		// --------------
		_PrintCurrencyCard1(Currency1);

		//_PrintCurrencyCard1(Currency1, "Convert From");
		float AmountInUSD = Currency1.ConvertToUSD(Amount);
		
		//cout << endl;
		
		cout << setw(33) << left << "" << "\033[102;30m\t " << Amount << " " << Currency1.CurrencyCode() 
			<< " = " << AmountInUSD << " " << "USD \033[0m\n";
		
		if (Currency2.CurrencyCode() == "USD")
		{
			return;
		}
		
		// اضافة من عندي
		cout << endl;
		cout << setw(33) << left << "" << "\t------------------------------------\n";
		cout << setw(33) << left << "" << "\tConvert From \033[1;91m" << Currency1.CurrencyCode();
		cout << "\033[0m To \033[1;92m" << Currency2.CurrencyCode() << "\033[0m";
		// --------------
		
		//cout << "\nConverting from USD to:\n";
		//_PrintCurrencyCard1(Currency2, "Convert To");
		_PrintCurrencyCard2(Currency2);

		float AmountInCurrency2 = Currency1.ConvertToOtherCurrencty(Amount, Currency2);

		//cout << endl;
		
		cout << setw(33) << left << "" << "\033[102;30m\t " << Amount << " " << Currency1.CurrencyCode() 
			<< " = " << AmountInCurrency2 << " " << Currency2.CurrencyCode() << " \033[0m\n";
	}

public:

	static void ShowCurrencyCalculatorScreen()
	{
		char Continue = 'y';

		while (Continue == 'Y' || Continue == 'y')
		{
			system("cls");
			string Title = "\t        Currency Calculator Screen       ";
			_DrawScreenHeader(Title);

			clsCurrency CurrencyFrom = _GetCurrency("\tEnter Currency Code From: ");
			clsCurrency CurrencyTo = _GetCurrency("\tEnter Currency Code To  : ");
			float Amount = _ReadAmount();

			_PrintCalculationsResults(Amount, CurrencyFrom, CurrencyTo);

			PlaySound(TEXT("mixkit-uplifting-bells-notification-938.wav"), NULL, SND_ASYNC);

			cout << "\n";
			cout << setw(33) << left << "" << "\033[1;91m\tDo you want to do another calculation?\033[0m[Y/N]: ";
			cin >> Continue;
		}		
	}
};

