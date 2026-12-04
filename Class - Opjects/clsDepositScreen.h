#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsTransactionsMenu.h"
#include"clsBankClient.h"
#include"clsInputValidate.h"

using namespace std;

class clsDepositScreen : protected clsScreen
{
private:

	static void _PrintClientCard1(clsBankClient Client)
	{
		cout << endl;
		cout << setw(33) << left << "" << "\tClient Card\033[1;93m : " << Client.FullName() << "\033[0m\n";
		cout << setw(33) << left << "" << "\033[1;96m\t====================================\033[0m\n";
		//cout << setw(33) << left << "" << "\tFirst Name : " << Client.FirstName << "\033[0m" << endl;
		//cout << setw(33) << left << "" << "\tLast Name  : " << Client.LastName << "\033[0m" << endl;
		//cout << setw(33) << left << "" << "\tFull Name  : " << Client.FullName() << "\033[0m" << endl;
		//cout << setw(33) << left << "" << "\tEmail      : " << Client.Email << "\033[0m" << endl;
		//cout << setw(33) << left << "" << "\tPhone      : " << Client.Phone << "\033[0m" << endl;
		//cout << setw(33) << left << "" << "\tAcc. Number: " << Client.AccountNumber() << "\033[0m" << endl;
		//cout << setw(33) << left << "" << "\tPassword   : " << Client.PinCode << "\033[0m" << endl;
		cout << setw(33) << left << "" << "\tBalance    : " << "\033[1;91m" << Client.AccountBalance << "\033[0m" << endl;
		cout << setw(33) << left << "" << "\033[1;96m\t====================================\033[0m\n";
	}

	static void _PrintClientCard2(clsBankClient Client)
	{
		cout << endl;
		cout << setw(33) << left << "" << "\033[1;92m\tClient Card\033[1;93m : " << Client.FullName() << "\033[0m\n";	
		cout << setw(33) << left << "" << "\033[1;96m\t====================================\033[0m\n";
		cout << setw(33) << left << "" << "\tBalance    : " << "\033[1;92m" << Client.AccountBalance << "\033[0m" << endl;
		cout << setw(33) << left << "" << "\033[1;96m\t====================================\033[0m\n";
	}

	static string _ReadAccountNumber()
	{
		cout << setw(33) << left << "" << "\033[1;93m\tPlease Enter Acount Number:\033[1;91m ";
		string AccountNumber = clsInputValidate::ReadString();
		return AccountNumber;
	}

public:
	
	static void ShowDepositSrceen()
	{
		_DrawScreenHeader("\t              Deposit Screen             ");

		double Amount = 0;			// DepositAmount = قيمة الإيداع

		string AccountNumber = _ReadAccountNumber();

		while (!clsBankClient::IsClientExist(AccountNumber))
		{
			cout << endl;
			cout << setw(33) << left << "" << "\tClient with [\033[1;31m" << AccountNumber << "\033[0m] does not exist.\n";
			AccountNumber = _ReadAccountNumber();
		}

		clsBankClient Client = clsBankClient::Find(AccountNumber);

		_PrintClientCard1(Client);

		cout << endl;
		cout << setw(33) << left << "" << "\033[1;93m\tPlease enter deposit amount\033[0m: ";
		cout << "\033[1;32m"; Amount = clsInputValidate::ReadDblNumber(); cout << "\033[0m";

		char Answer = 'Y';

		cout << endl;
		cout << setw(33) << left << "" << "\033[1;92m\tDo you want perfrom this transaction?\033[0m[Y/N]: ";
		cin >> Answer;

		if (toupper(Answer) == 'Y')
		{
			Client.Deposit(Amount);
			cout << endl;
			cout << setw(33) << left << "" << "\033[102;30m\t    Amount Deposited Successfully   \033[0m\n\n";		
			cout << setw(33) << left << "" << "\tNew Balance is : \033[1;32m" << Client.AccountBalance << "\033[0m";
			PlaySound(TEXT("mixkit-uplifting-bells-notification-938.wav"), NULL, SND_ASYNC);
			system("pause>0");
			cout << "\n";
			_PrintClientCard2(Client);
		}
		else
		{
			cout << setw(33) << left << "" << "\033[1;33m\tOperation was cancelled\033[0m\n";
		}				
	}

};

