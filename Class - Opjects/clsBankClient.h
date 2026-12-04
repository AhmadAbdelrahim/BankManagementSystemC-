#pragma once
#include<iostream>
#include<fstream>
#include<vector>
#include"clsPerson.h"
#include"clsString.h"

using namespace std;

class clsBankClient : public clsPerson
{
private:
	enum enMode { EmptyMode = 0, UpdateMode = 1, AddNewMode = 2 };

	enMode _Mode;
	string _AccountNumber;
	string _PinCode;
	float _AccountBalance;
	bool _MarkedForDelete = false;
	

	struct stTransferLogRecord;	

	static clsBankClient _GetEmptyObject()
	{
		return clsBankClient(enMode::EmptyMode, "", "", "", "", "", "", 0);
	}

	static clsBankClient _ConverLineToObject(string line, string seperator = "#//#")
	{
		vector<string>vClient = clsString::Split(line, seperator);

		return clsBankClient(enMode::UpdateMode, vClient[0], vClient[1], vClient[2], vClient[3],
			vClient[4], vClient[5], stof(vClient[6]));
	}

	vector<clsBankClient> _LoadObjectFromFile()
	{
		vector<clsBankClient>vClient;

		fstream MyFile;
		MyFile.open("Clients.txt", ios::in);

		if (MyFile.is_open())
		{
			string line;
			while (getline(MyFile, line))
			{
				clsBankClient Client = _ConverLineToObject(line);
				vClient.push_back(Client);
			}
			MyFile.close();
		}
		return vClient;
	}

	static string _ConvertObjectToLine(clsBankClient Client, string seperator = "#//#")
	{
		string Record = "";

		Record += Client.FirstName + seperator;
		Record += Client.LastName + seperator;
		Record += Client.Email + seperator;
		Record += Client.Phone + seperator;
		Record += Client.AccountNumber() + seperator;
		Record += Client.PinCode + seperator;
		Record += to_string(Client.AccountBalance);

		return Record;
	}

	static void _SaveLineToFile(vector<clsBankClient> vClient)
	{
		fstream MyFile;
		MyFile.open("Clients.txt", ios::out);

		if (MyFile.is_open())
		{
			string DataLine = "";

			for (clsBankClient C : vClient)
			{
				if (C._MarkedForDelete == false)
				{
					DataLine = _ConvertObjectToLine(C);
					MyFile << DataLine << endl;
				}
			}
			MyFile.close();
		}
	}

	void _Update()
	{
		vector<clsBankClient> vClient;

		vClient = _LoadObjectFromFile();

		for (clsBankClient& C : vClient)
		{
			if (C.AccountNumber() == AccountNumber())
			{
				C = *this;
				break;
			}
		}
		_SaveLineToFile(vClient);
	}

	void _AddDataLineToFile(string Dataline)
	{
		fstream MyFile;
		MyFile.open("Clients.txt", ios::out | ios::app);
		if (MyFile.is_open())
		{
			MyFile << Dataline << endl;

			MyFile.close();
		}
	}

	void _AddNew()
	{
		_AddDataLineToFile(_ConvertObjectToLine(*this));
	}

	static clsBankClient _ConvertLinetoClientObject(string Line, string Seperator = "#//#")
	{
		vector<string> vClientData;
		vClientData = clsString::Split(Line, Seperator);

		return clsBankClient(enMode::UpdateMode, vClientData[0], vClientData[1], vClientData[2],
			vClientData[3], vClientData[4], vClientData[5], stod(vClientData[6]));
	}

	static  vector <clsBankClient> _LoadClientsDataFromFile()
	{
		vector <clsBankClient> vClients;

		fstream MyFile;
		MyFile.open("Clients.txt", ios::in);//read Mode

		if (MyFile.is_open())
		{
			string Line;
			while (getline(MyFile, Line))
			{
				clsBankClient Client = _ConvertLinetoClientObject(Line);
				vClients.push_back(Client);
			}
			MyFile.close();
		}
		return vClients;
	}

	string _PrepareTransferLogRecord(double Amount, clsBankClient DestinationClient, 
		string Username, string seperator = "#//#")
	{
		string TransferLogRecord;
		TransferLogRecord += clsDate::GetSystemDateTimeString() + seperator;
		TransferLogRecord += to_string(Amount) + seperator;  // Amount  يأخذها من الخارج
		TransferLogRecord += AccountNumber() + seperator;   // SourceClient الاوبجكت اللي انا فيه حالياً
		TransferLogRecord += DestinationClient.AccountNumber() + seperator;  // يأخذه من الخارج
		TransferLogRecord += to_string(AccountBalance) + seperator;  // SourceClient الاوبجكت اللي انا فيه حالياً
		TransferLogRecord += to_string(DestinationClient.AccountBalance) + seperator; // يأخذه من الخارج
		TransferLogRecord += Username;   // Username  يأخذه من الخارج
		return TransferLogRecord;
	}

	void _RegisterTransferLog(double Amount, clsBankClient DestinationClient, string Username)
	{
		string Dataline = _PrepareTransferLogRecord(Amount, DestinationClient, Username);
		fstream MyFile;
		MyFile.open("TransferLog.txt", ios::out | ios::app);

		if (MyFile.is_open())
		{
			MyFile << Dataline << endl;

			MyFile.close();
		}		
	}

	static stTransferLogRecord _ConvertTransferLogLineToRecord(string line, string seperator = "#//#")
	{
		vector< string> vTransferLogRecord;

		stTransferLogRecord TransferLogRecord;

		vTransferLogRecord = clsString::Split(line, seperator);

		TransferLogRecord.DateTime = vTransferLogRecord[0];
		TransferLogRecord.Amount = stod(vTransferLogRecord[1]);
		TransferLogRecord.SourceAccountNumber = vTransferLogRecord[2];
		TransferLogRecord.DestinationAccountNumber = vTransferLogRecord[3];
		TransferLogRecord.SourceBalanceAfter = stod(vTransferLogRecord[4]);
		TransferLogRecord.DestinationBalanceAfter = stod(vTransferLogRecord[5]);
		TransferLogRecord.Username = vTransferLogRecord[6];

		return TransferLogRecord;
	}

	static  vector <stTransferLogRecord> _LoadTransferDataFromFile()
	{
		vector <stTransferLogRecord> vTransferRecord;

		fstream MyFile;
		MyFile.open("TransferLog.txt", ios::in);//read Mode

		if (MyFile.is_open())
		{
			string Line;
			while (getline(MyFile, Line))
			{
				stTransferLogRecord TransferRecord = _ConvertTransferLogLineToRecord(Line);

				vTransferRecord.push_back(TransferRecord);
			}
			MyFile.close();
		}
		return vTransferRecord;
	}

public:

	struct stTransferLogRecord
	{
		string DateTime;
		string SourceAccountNumber;
		string DestinationAccountNumber;
		double Amount;
		double SourceBalanceAfter;
		double DestinationBalanceAfter;
		string Username;

	};
	
	clsBankClient(enMode Mode, string FirstName, string LastName, string Email, string Phone,
		string AccountNumber, string PinCode, float AccountBalance) : clsPerson(FirstName, LastName, Email, Phone)
	{
		_Mode = Mode;
		_AccountNumber = AccountNumber;
		_PinCode = PinCode;
		_AccountBalance = AccountBalance;
	}

	bool IsEmpty()
	{
		return (_Mode == enMode::EmptyMode);
	}

	string AccountNumber()
	{
		return _AccountNumber;
	}

	void SetPinCode(string PinCode)
	{
		_PinCode = PinCode;
	}
	string GetPinCode()
	{
		return _PinCode;
	}
	_declspec(property(get = GetPinCode, put = SetPinCode)) string PinCode;

	void SetAccountBalance(float AccountBalance)
	{
		_AccountBalance = AccountBalance;
	}
	float GetAccountBalance()
	{
		return _AccountBalance;
	}
	_declspec(property(get = GetAccountBalance, put = SetAccountBalance)) float AccountBalance;

	/*void Print()
	{
		cout << "\n\tClient Card : " << FullName() << "\n";
		cout << "\t====================================\n";
		cout << "\tFirst Name : " << FirstName;
		cout << "\n\tLast Name  : " << LastName;
		cout << "\n\tFull Name  : " << FullName();
		cout << "\n\tEmail      : " << Email;
		cout << "\n\tPhone      : " << Phone;
		cout << "\n\tAcc. Number: " << _AccountNumber;
		cout << "\n\tPassword   : " << _PinCode;
		cout << "\n\tBalance    : " << _AccountBalance;
		cout << "\n\t====================================\n";
	}*/

	static clsBankClient Find(string AccountNumber)
	{
		fstream MyFile;
		MyFile.open("Clients.txt", ios::in);

		if (MyFile.is_open())
		{
			string line;
			while (getline(MyFile, line))
			{
				clsBankClient Client = _ConverLineToObject(line);
				if (Client.AccountNumber() == AccountNumber)
				{
					MyFile.close();
					return Client;
				}
			}
			MyFile.close();
		}
		return _GetEmptyObject();
	}

	static clsBankClient Find(string AccountNumber, string PinCode)
	{
		fstream MyFile;
		MyFile.open("Clients.txt", ios::in);

		if (MyFile.is_open())
		{
			string line;
			while (getline(MyFile, line))
			{
				clsBankClient Client = _ConverLineToObject(line);
				if (Client.AccountNumber() == AccountNumber && Client.PinCode == PinCode)
				{
					MyFile.close();
					return Client;
				}
			}
			MyFile.close();
		}
		return _GetEmptyObject();
	}

	static bool IsClientExist(string AccountNumber)
	{
		clsBankClient Client = clsBankClient::Find(AccountNumber);
		return (!Client.IsEmpty());
	}

	enum enSaveResults { svFailedEmptyObject = 0, svSucceeded = 1, svFailedAccountNumberExist = 2 };

	enSaveResults Save()
	{
		switch (_Mode)
		{
		case enMode::EmptyMode:
		{
			return enSaveResults::svFailedEmptyObject;
			break;
		}
		case enMode::UpdateMode:
		{
			_Update();
			return enSaveResults::svSucceeded;
			break;
		}
		case enMode::AddNewMode:
		{
			if (clsBankClient::IsClientExist(_AccountNumber))
			{
				return enSaveResults::svFailedAccountNumberExist;
			}
			else
			{
				_AddNew();
				_Mode = enMode::UpdateMode;
				return enSaveResults::svSucceeded;
			}
			break;
		}
		}
	}

	static clsBankClient GetAddNewClientObject(string AccountNumber)
	{
		return clsBankClient(enMode::AddNewMode, "", "", "", "", AccountNumber, "", 0);
	}

	bool Delete()
	{
		vector<clsBankClient> vClient = _LoadObjectFromFile();

		for (clsBankClient& C : vClient)
		{
			if (C.AccountNumber() == _AccountNumber)
			{
				C._MarkedForDelete = true;
				break;
			}
		}
		_SaveLineToFile(vClient);

		*this = _GetEmptyObject();

		return true;
	}

	static vector <clsBankClient> GetClientsList()
	{
		return _LoadClientsDataFromFile();
	}

	static float GetTotalBalances()
	{
		vector <clsBankClient> vClients = clsBankClient::GetClientsList();

		double TotalBalances = 0;

		for (clsBankClient Client : vClients)
		{

			TotalBalances += Client.AccountBalance;
		}
		return TotalBalances;
	}

	void Deposit(double Amount) // إيداع
	{
		_AccountBalance += Amount;
		Save();
	}

	bool Withdraw(double Amount)  // سحب
	{
		if (Amount > _AccountBalance)
		{
			return false;
		}
		else
		{
			_AccountBalance -= Amount;
			Save();
		}
	}

	bool Transfer(double Amount, clsBankClient& DestinationClient, string Username)
	{
		if (Amount > AccountBalance)
		{
			return false;
		}

		Withdraw(Amount); // سحب

		DestinationClient.Deposit(Amount); // ايداع للعميل 
		
		_RegisterTransferLog(Amount, DestinationClient, Username);
		
		return true;
	}

	static vector <stTransferLogRecord> GetTransferLogList()
	{
		return _LoadTransferDataFromFile();
	}
};