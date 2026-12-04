#pragma once
#include<iostream>
#include<iomanip>
#include"clsScreen.h"
#include"clsUser.h"
#include"clsInputValidate.h"

using namespace std;

class clsUpdateUserScreen : protected clsScreen
{
    private:

        static bool _updateFirstName;
        static bool _updateLastName;
        static bool _updateFullName;
        static bool _updateEmail;
        static bool _updatePhone;
        static bool _updatePassword;
        static bool _updatePermission;

        static int _ReadPermissionsToSet() // مــــهـــــم جـــــــداً
        {
            int Permissions = 0;

            cout << "\033[4;1;31mDo you want to give full access?\033[0m[Y/N]: ";

            if (clsInputValidate::ReadYesOrNo())
            {
                return  -1;
            }
            cout << "\n";
            cout << setw(33) << left << "" << "\t\033[4;1;92mChoose which you want to give access to:\033[0m\n";

            cout << setw(33) << left << "" << "\t\033[1;93mShow Client List?    \033[0m [Y/N]: ";
            if (clsInputValidate::ReadYesOrNo())
            {
                Permissions += clsUser::enPermissions::pListClients;
            }

            cout << setw(33) << left << "" << "\t\033[1;93mAdd New Client?      \033[0m [Y/N]: ";
            if (clsInputValidate::ReadYesOrNo())
            {
                Permissions += clsUser::enPermissions::pAddNewClient;
            }

            cout << setw(33) << left << "" << "\t\033[1;93mDelete Client?       \033[0m [Y/N]: ";
            if (clsInputValidate::ReadYesOrNo())
            {
                Permissions += clsUser::enPermissions::pDeleteClient;
            }

            cout << setw(33) << left << "" << "\t\033[1;93mUpdate Client?       \033[0m [Y/N]: ";
            if (clsInputValidate::ReadYesOrNo())
            {
                Permissions += clsUser::enPermissions::pUpdateClients;
            }

            cout << setw(33) << left << "" << "\t\033[1;93mFind Client?         \033[0m [Y/N]: ";
            if (clsInputValidate::ReadYesOrNo())
            {
                Permissions += clsUser::enPermissions::pFindClient;
            }

            cout << setw(33) << left << "" << "\t\033[1;93mTransactions?        \033[0m [Y/N]: ";
            if (clsInputValidate::ReadYesOrNo())
            {
                Permissions += clsUser::enPermissions::pTranactions;
            }

            cout << setw(33) << left << "" << "\t\033[1;93mManage Users?        \033[0m [Y/N]: ";
            if (clsInputValidate::ReadYesOrNo())
            {
                Permissions += clsUser::enPermissions::pManageUsers;
            }

            cout << setw(33) << left << "" << "\t\033[1;93mShow Login Register? \033[0m [Y/N]: ";
            if (clsInputValidate::ReadYesOrNo())
            {
                Permissions += clsUser::enPermissions::pShowLogInRegister;
            }
            return Permissions;
        }

        static void _ReadUserInfo(clsUser& User)
        {          
            cout << "\n" << setw(33) << left << "" << "\033[40;91m\tDo You Want To Update Password  ?\033[0m[Y/N]: ";
            _updatePassword = clsInputValidate::ReadYesOrNo();
            if (_updatePassword)
            {
                cout << setw(33) << left << "" << "\033[1;93m\tEnter PinCode   : \033[0m";
                cout << "\033[1;32m"; User.Password = clsInputValidate::ReadString(); cout << "\033[0m";
            }

            cout << "\n" << setw(33) << left << "" << "\033[40;91m\tDo You Want To Update First Name?\033[0m[Y/N]: ";
            _updateFirstName = clsInputValidate::ReadYesOrNo();
            if (_updateFirstName)
            {
                cout << setw(33) << left << "" << "\033[1;93m\tEnter First Name: \033[0m";
                cout << "\033[1;32m"; User.FirstName = clsInputValidate::ReadString(); cout << "\033[0m";
            }

            cout << "\n" << setw(33) << left << "" << "\033[40;91m\tDo You Want To Update Last Name ?\033[0m[Y/N]: ";
            _updateLastName = clsInputValidate::ReadYesOrNo();
            if (_updateLastName)
            {
                cout << setw(33) << left << "" << "\033[1;93m\tEnter Last Name : \033[0m";
                cout << "\033[1;32m"; User.LastName = clsInputValidate::ReadString(); cout << "\033[0m";
            }

            cout << "\n" << setw(33) << left << "" << "\033[40;91m\tDo You Want To Update Email     ?\033[0m[Y/N]: ";
            _updateEmail = clsInputValidate::ReadYesOrNo();
            if (_updateEmail)
            {
                cout << setw(33) << left << "" << "\033[1;93m\tEnter Email     : \033[0m";
                cout << "\033[1;32m"; User.Email = clsInputValidate::ReadString(); cout << "\033[0m";
            }

            cout << "\n" << setw(33) << left << "" << "\033[40;91m\tDo You Want To Update Phone     ?\033[0m[Y/N]: ";
            _updatePhone = clsInputValidate::ReadYesOrNo();
            if (_updatePhone)
            {
                cout << setw(33) << left << "" << "\033[1;93m\tEnter Phone     : \033[0m";
                cout << "\033[1;32m"; User.Phone = clsInputValidate::ReadString(); cout << "\033[0m";
            }           

            cout << "\n" << setw(33) << left << "" << "\033[40;91m\tDo You Want To Update Permission?\033[0m[Y/N]: ";
            _updatePermission = clsInputValidate::ReadYesOrNo();
            if (_updatePermission)
            {               
                cout << setw(33) << left << "" << "\033[1;93m\tEnter Permission:\033[0m\n";
                cout << "\033[1;32m"; User.Permissions = _ReadPermissionsToSet(); cout << "\033[0m";
            }
        }

        static void _PrintUser1(clsUser User)
        {
            cout << endl;
            cout << setw(33) << left << "" << "\tUser Card  : \033[1;93m" << User.FullName() << "\033[0m\n";
            cout << setw(33) << left << "" << "\033[1;96m\t====================================\033[0m\n";
            cout << setw(33) << left << "" << "\tPassword   : " << "\033[1;93m" << User.Password << "\033[0m" << endl;
            cout << setw(33) << left << "" << "\tFirst Name : " << "\033[1;93m" << User.FirstName << "\033[0m" << endl;
            cout << setw(33) << left << "" << "\tLast Name  : " << "\033[1;93m" << User.LastName << "\033[0m" << endl;
            cout << setw(33) << left << "" << "\tFull Name  : " << "\033[1;93m" << User.FullName() << "\033[0m" << endl;
            cout << setw(33) << left << "" << "\tEmail      : " << "\033[1;93m" << User.Email << "\033[0m" << endl;
            cout << setw(33) << left << "" << "\tPhone      : " << "\033[1;93m" << User.Phone << "\033[0m" << endl;
            cout << setw(33) << left << "" << "\tPermission : " << "\033[1;93m" << User.Permissions << "\033[0m" << endl;
            cout << setw(33) << left << "" << "\033[1;96m\t====================================\033[0m\n";
        }

        static void _PrintUser2(clsUser User)
        {
            cout << endl;
            cout << setw(33) << left << "" << "\tUser Card  : \033[1;93m" << User.FullName() << "\033[0m\n";
            cout << setw(33) << left << "" << "\033[1;96m\t====================================\033[0m\n";
            // تغيير لون النص بناءً على المتغيرات
            cout << setw(33) << left << "" << "\tPassword   : " << (_updatePassword ? "\033[1;32m" : "\033[1;93m") << User.Password << "\033[0m" << endl;
            cout << setw(33) << left << "" << "\tFirst Name : " << (_updateFirstName ? "\033[1;32m" : "\033[1;93m") << User.FirstName << "\033[0m" << endl;
            cout << setw(33) << left << "" << "\tLast Name  : " << (_updateLastName ? "\033[1;32m" : "\033[1;93m") << User.LastName << "\033[0m" << endl;
            cout << setw(33) << left << "" << "\tFull Name  : " << (_updateFullName ? "\033[1;32m" : "\033[1;93m") << User.FullName() << "\033[0m" << endl;
            cout << setw(33) << left << "" << "\tEmail      : " << (_updateEmail ? "\033[1;32m" : "\033[1;93m") << User.Email << "\033[0m" << endl;
            cout << setw(33) << left << "" << "\tPhone      : " << (_updatePhone ? "\033[1;32m" : "\033[1;93m") << User.Phone << "\033[0m" << endl;
            cout << setw(33) << left << "" << "\tPermission : " << (_updatePermission ? "\033[1;32m" : "\033[1;93m") << User.Permissions << "\033[0m" << endl;
            cout << setw(33) << left << "" << "\033[1;96m\t====================================\033[0m\n";
        }

    public:

        static void ShowUpdateUserScreen()
        {
            string Title = "\t           Update User Screen            ";
            _DrawScreenHeader(Title);

            string Username = "";

            cout << setw(33) << left << "" << "\033[1;33m\tPlease Enter Username: \033[0m";
            cout << "\033[1;92m"; Username = clsInputValidate::ReadString(); cout << "\033[1;0m";

            while (!clsUser::IsUserExist(Username))
            {
                cout << endl;
                cout << setw(33) << left << "" << "\a\033[1;91m\tUsername was not found,\033[0m\n";
                cout << setw(33) << left << "" << "\033[1;93m\tEnter another one: \033[0m";
                               
                cout << "\033[1;92m"; Username = clsInputValidate::ReadString(); cout << "\033[1;0m";
            }

            clsUser User1 = clsUser::Find(Username);
            _PrintUser1(User1);

            cout << "\n" << setw(33) << left << "" << "\033[40;92m\tDo You Want To Update User Data?\033[0m[Y/N]: ";

            if (clsInputValidate::ReadYesOrNo())            
            {
                cout << "\n";
                cout << setw(33) << left << "" << "\033[1;40m\t____________________________________\033[0m\n\n";
                cout << setw(33) << left << "" << "\033[107;30m\t         Update User Info           \033[0m\n";
                cout << setw(33) << left << "" << "\033[1;40m\t____________________________________\033[0m\n";

                _ReadUserInfo(User1);

                clsUser::enSaveResults SaveResult;

                SaveResult = User1.Save();

                switch (SaveResult)
                {
                case  clsUser::enSaveResults::svSucceeded:
                {
                    cout << "\n";
                    cout << setw(33) << left << "" << "\033[1;45m\t User data updated successfully :-) \033[0m";
                    PlaySound(TEXT("mixkit-fairy-teleport-868.wav"), NULL, SND_ASYNC);
                    system("pause>0");
                    cout << "\n";

                    _PrintUser2(User1);
                    break;
                }
                case clsUser::enSaveResults::svFaildEmptyObject:
                {
                    cout << "\n";
                    cout << setw(33) << left << "" << "\033[1;31m\tError UserData was not saved because it's Empty\033[0m\n";
                    break;
                }
                }
            }
        }
};

