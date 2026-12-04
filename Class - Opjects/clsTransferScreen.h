#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsBankClient.h"

#include<Windows.h>


using namespace std;

class clsTransferScreen : protected clsScreen
{
private:

	static void _PrintClientCard1(clsBankClient Client)
	{
		cout << endl;
		cout << setw(33) << left << "" << "\033[1;91m\tClient Card\033[1;93m: " << Client.FullName() << "\033[0m\n";
		cout << setw(33) << left << "" << "\033[1;96m\t====================================\033[0m\n";	
		//cout << setw(33) << left << "" << "\tFull Name  : " << Client.FullName() << endl;
		//cout << setw(33) << left << "" << "\tAcc. Number: " << Client.AccountNumber() << endl;
		cout << setw(33) << left << "" << "\tBalance    : " << "\033[1;91m" << Client.AccountBalance << "\033[0m" << endl;
		cout << setw(33) << left << "" << "\033[1;96m\t====================================\033[0m\n";
	}

	static void _PrintClientCard2(clsBankClient Client)
	{
		cout << endl;
		cout << setw(33) << left << "" << "\033[1;92m\tClient Card\033[1;93m: " << Client.FullName() << "\033[0m\n";
		cout << setw(33) << left << "" << "\033[1;96m\t====================================\033[0m\n";
		//cout << setw(33) << left << "" << "\tFull Name  : " << Client.FullName() << endl;
		//cout << setw(33) << left << "" << "\tAcc. Number: " << Client.AccountNumber() << endl;
		cout << setw(33) << left << "" << "\tBalance    : " << "\033[1;92m" << Client.AccountBalance << "\033[0m" << endl;
		cout << setw(33) << left << "" << "\033[1;96m\t====================================\033[0m\n";
	}

	static string _ReadAccountNumberFrom()
	{
		string AccountNumber;
		cout << setw(33) << left << "" << "\033[1;33m\tEnter Acc. Number to Transfer from:\033[1;91m ";
		cout << "\033[1;91m"; AccountNumber = clsInputValidate::ReadString(); cout << "\033[0m";

		while (!clsBankClient::IsClientExist(AccountNumber))
		{
			PlaySound(TEXT("mixkit-game-show-buzz-in-3090.wav"), NULL, SND_ASYNC);

			cout << endl;
			cout << setw(33) << left << "" << "\t\033[1;91mAccount Number [\033[1;91m" << AccountNumber << "\033[1;91m] was not found,\033[0m\n";
			cout << setw(33) << left << "" << "\t\033[1;93mEnter another one:\033[0m ";

			cout << "\033[1;91m"; AccountNumber = clsInputValidate::ReadString(); cout << "\033[0m";
		}
		return AccountNumber;
	}

	static string _ReadAccountNumberTo()
	{
		string AccountNumber;
		cout << endl;
		cout << setw(33) << left << "" << "\033[1;33m\tEnter Acc. Number to Transfer To  :\033[1;91m ";
		cout << "\033[1;92m"; AccountNumber = clsInputValidate::ReadString(); cout << "\033[0m";

		while (!clsBankClient::IsClientExist(AccountNumber))
		{
			PlaySound(TEXT("mixkit-game-show-buzz-in-3090.wav"), NULL, SND_ASYNC);

			cout << endl;
			cout << setw(33) << left << "" << "\t\033[1;91mAccount Number [\033[1;92m" << AccountNumber << "\033[1;91m] was not found,\033[0m\n";
			cout << setw(33) << left << "" << "\t\033[1;93mEnter another one:\033[0m ";

			cout << "\033[1;92m"; AccountNumber = clsInputValidate::ReadString(); cout << "\033[0m";
		}
		return AccountNumber;
	}

	static double _ReadAmount(clsBankClient SourceClient)
	{
		double Amount;
		cout << "\n";
		cout << setw(33) << left << "" << "\t\033[1;93mEnter Transfer Amount: ";
		cout << "\033[1;92m"; Amount = clsInputValidate::ReadDblNumber(); cout << "\033[0m";

		while (Amount > SourceClient.AccountBalance)
		{
			PlaySound(TEXT("Sound.wav"), NULL, SND_ASYNC);

			cout << setw(33) << left << "" << "\t\033[1;91mAmount exceeds the available balance,\033[0m\n";
			cout << setw(33) << left << "" << "\t\033[1;93mEnter Another Amount: ";

			cout << "\033[1;92m"; Amount = clsInputValidate::ReadDblNumber(); cout << "\033[0m";
		}
		return Amount;		
	}
	
public:

	static void ShowTransferScreen()
	{
		string Title = "\t             Transfer Screen             ";
		_DrawScreenHeader(Title);

		clsBankClient SourceClient = clsBankClient::Find(_ReadAccountNumberFrom());
		_PrintClientCard1(SourceClient);

		
		clsBankClient DestinationClient = clsBankClient::Find(_ReadAccountNumberTo());
		_PrintClientCard2(DestinationClient);


		double Amount = _ReadAmount(SourceClient);

		cout << "\n";
		cout << setw(33) << left << "" << "\t\033[1;91mDo you want to perform this operation?\033[0m[Y/N]: ";
		if (clsInputValidate::ReadYesOrNo())
		{
			if (SourceClient.Transfer(Amount, DestinationClient, CurrentUser.UserName))
			{
				PlaySound(TEXT("mixkit-uplifting-bells-notification-938.wav"), NULL, SND_ASYNC);

				cout << endl;
				cout << setw(33) << left << "" << "\t\033[1;45m    Transfer Done Successfully...   \033[0m";
				system("pause>0");
				cout << endl;
			}
			else
			{
				cout << setw(33) << left << "" << "\t\033[1;31mTransfer Failed...\n";
			}
			_PrintClientCard1(SourceClient);
			_PrintClientCard2(DestinationClient);
		}
	}	
};

