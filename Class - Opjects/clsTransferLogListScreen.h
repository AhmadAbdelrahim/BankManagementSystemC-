#pragma once
#include<iostream>
#include<iomanip>
#include"clsScreen.h"
#include"clsBankClient.h"
#include"clsDate.h"

using namespace std;

class clsTransferLogListScreen : protected clsScreen
{
private:

    static void _PrintRegisterRecordLine(clsBankClient::stTransferLogRecord Record)
    {
        cout << setw(8) << left << "";
        cout << "\033[1;96m";
        cout << "| " << setw(23) << left << clsDate::GetSystemDateTimeString();
        cout << "| " << setw(10) << left << Record.SourceAccountNumber;
        cout << "| " << setw(10) << left << Record.DestinationAccountNumber;
        cout << "| " << setw(10) << left << Record.Amount;
        cout << "| " << setw(12) << left << Record.SourceBalanceAfter;
        cout << "| " << setw(12) << left << Record.DestinationBalanceAfter;
        cout << "| " << setw(10) << left << Record.Username;

        cout << "\033[0m";
    }

public:
    static void ShowTransferLogListScreen()
    {        
        vector <clsBankClient::stTransferLogRecord> vRecord = clsBankClient::GetTransferLogList();

        string Title = "\t        Transfer Log List Screen         ";
        _DrawScreenHeader(Title);

        cout << "\033[1;32m\n\t\t\t\t\t\t    ("<< vRecord.size() << ") Record(s)" << "\033[0m";

        cout << "\033[1;33m";
        cout << setw(8) << left << "" << "\n\t_______________________________________________________"
            "______________________________________________\n\n";
        cout << "\033[0m";

        cout << "\033[1;91m";
        cout << setw(8) << left << "";
        cout << "| " << left << setw(23) << "Date/Time";
        cout << "| " << left << setw(10) << "S. Acct";          // Source AccountNumber
        cout << "| " << left << setw(10) << "D. Acct";          // Destination AccountNumber
        cout << "| " << left << setw(10) << "Amount";
        cout << "| " << left << setw(12) << "S. Balance";       // Source AccountBalance
        cout << "| " << left << setw(12) << "D. Balance";       // Destination AccountBalance
        cout << "| " << left << setw(10) << "User";
        cout << "\033[0m";
        cout << "\033[1;33m";
        cout << setw(8) << left << "" << "\n\t_______________________________________________________"
            "______________________________________________\n\n";
        cout << "\033[0m";

        if (vRecord.size() == 0)
        {
            cout << "\t\t\t\tNo Transfer Available In the System!";
        }
        else
        {
            for (clsBankClient::stTransferLogRecord Record : vRecord)
            {
                _PrintRegisterRecordLine(Record);
                cout << "\n";
            }
            cout << "\033[1;33m";
            cout << setw(8) << left << "" << "_______________________________________________________"
                "______________________________________________\n\n";
            cout << "\033[0m";            
        }
        system("pause>0");
    }
};

