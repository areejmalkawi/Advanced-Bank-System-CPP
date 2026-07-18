#include<iostream>
#include"MyBankProjectLib.h"
#include<iomanip>
#include<fstream>
#include<vector>
#include<string>

using namespace std;
//using namespace MyBankProjectLib;

struct stUser {
	string UserName = "";
	string Password = "";
	short Permissions = 0;
	bool DeleteRecord = false;
};

string UsersFileName = "Users.txt";
string ClientsFileName = "Clients.txt";

void ShowMainMenu(stUser);
void ShowTransactionsMenu(stUser);
void ShowLoginScreen(stUser&);
void ShowManageUsersScreen(stUser);

const short pShowList = 1;
const short pAddNew = 2;
const short pDelete = 4;
const short pUpdate = 8;
const short pFind = 16;
const short pTransactions = 32;
const short pManageUsers = 64;


struct stClient {

	string AccountNumber = "";
	string PINCode = "";
	string Name = "";
	string Phone = "";
	double Balance = 0;
	bool DeleteRecord = false;
};

enum enMainMenuOptions {
	eListClients = 1, eAddNewClient = 2,
	eDeleteClient = 3, eUpdateClient = 4,
	eFindClient = 5, eTransactions = 6,
	eManageUsers = 7, eLogOut = 8
};

enum enTransactionsMenuOptions {
	eDeposit = 1, eWithDraw = 2,
	eTotalBalances = 3, eBackToMainMenu = 4
};

enum enManageUsersOptions {
	eListUsers = 1, eAddNewUser = 2,
	eDeleteUser = 3, eUpdateUser = 4,
	eFindUser = 5, eMainMenu = 6
};

vector <string> SplitText(string S1, string dilem) {

	vector <string> vString;

	short pos = 0;
	string sWord;

	while ((pos = S1.find(dilem)) != std::string::npos) {

		sWord = S1.substr(0, pos);

		if (sWord != "") {

			vString.push_back(sWord);
		}

		S1.erase(0, pos + dilem.length());
	}

	if (S1 != "") {

		vString.push_back(S1);
	}

	return vString;
}


stClient ConvertLineToRecord(string stLine, string Separator = "#//#") {

	stClient Client;
	vector <string> vLine = SplitText(stLine, Separator);

	Client.AccountNumber = vLine[0];
	Client.PINCode = vLine[1];
	Client.Name = vLine[2];
	Client.Phone = vLine[3];
	Client.Balance = stod(vLine[4]);

	return Client;

}

vector <stClient> LoadClientsDataFromFile() {

	vector <stClient> vClients;
	stClient MyClient;

	fstream Clients;
	Clients.open("Clients.txt", ios::in);

	if (Clients.is_open()) {

		string Line;

		while (getline(Clients, Line)) {

			MyClient = ConvertLineToRecord(Line, "#//#");
			vClients.push_back(MyClient);
		}

		Clients.close();
	}

	return vClients;
}

void PrintClientTableRecord(stClient ClientData) {

	cout << "|" << setw(15) << left << ClientData.AccountNumber;
	cout << "|" << setw(10) << left << ClientData.PINCode;
	cout << "|" << setw(40) << left << ClientData.Name;
	cout << "|" << setw(12) << left << ClientData.Phone;
	cout << "|" << setw(12) << left << ClientData.Balance;

}

void ShowClientsDataTable() {

	vector <stClient> vClients = LoadClientsDataFromFile();

	cout << "\n\t\t\t\t\tClient List (" << vClients.size() << ") Client(s)\t\t\t\t";
	cout << "\n__________________________________________________________________";
	cout << "______________________________\n";

	cout << "|" << setw(15) << left << "Account Number";
	cout << "|" << setw(10) << left << "PIN Code";
	cout << "|" << setw(40) << left << "Client Name";
	cout << "|" << setw(12) << left << "Phone";
	cout << "|" << setw(12) << left << "Balance";

	cout << "\n__________________________________________________________________";
	cout << "______________________________\n";

	for (stClient& ClientData : vClients) {

		PrintClientTableRecord(ClientData);
		cout << endl;
	}


	cout << "\n__________________________________________________________________";
	cout << "______________________________\n";


}

bool CheckIfAccountNumberExistsInFile(string FileName, string AccountNumber) {

	vector <stClient> vClients;
	fstream Clients;
	Clients.open(FileName, ios::in);

	if (Clients.is_open()) {

		string Line;
		while (getline(Clients, Line)) {
			stClient Client;
			Client = ConvertLineToRecord(Line);

			if (Client.AccountNumber == AccountNumber) {

				return true;

			}
			vClients.push_back(Client);
		}

		Clients.close();
	}

	return false;
}

string ConvertRecordToLine(stClient Client, string Separator = "#//#") {

	string RecordsLine = "";

	RecordsLine += Client.AccountNumber + Separator;
	RecordsLine += Client.PINCode + Separator;
	RecordsLine += Client.Name + Separator;
	RecordsLine += Client.Phone + Separator;
	RecordsLine += to_string(Client.Balance);

	return RecordsLine;
}


stClient ReadNewClientData() {

	stClient Client;

	cout << "Enter Account Number : ";
	getline(cin >> ws, Client.AccountNumber);

	while (CheckIfAccountNumberExistsInFile(ClientsFileName, Client.AccountNumber)) {

		cout << "\nClient With [" << Client.AccountNumber << "] Already Exisits ";
		cout << "Enter Another Account Number : ";
		getline(cin, Client.AccountNumber);
	}


	cout << "Enter PIN Code : ";
	getline(cin, Client.PINCode);

	cout << "Enter your Name : ";
	getline(cin, Client.Name);

	cout << "Enter Your Phone : ";
	getline(cin, Client.Phone);

	cout << "Enter Your Balance : ";
	cin >> Client.Balance;

	return Client;
}

void AddLineToFile(string stringClient, string FileName) {

	fstream Client;
	Client.open(FileName, ios::out | ios::app);

	if (Client.is_open()) {

		Client << stringClient << endl;
		Client.close();

	}
}

string AddNewClient() {


	string stringClient = "";

	stringClient = ConvertRecordToLine(ReadNewClientData());
	AddLineToFile(stringClient, ClientsFileName);

	return stringClient;

}

void AddNewClients() {

	char AddMore = 'y';

	do {

		cout << "\nAdding New Client : \n\n";

		AddNewClient();

		cout << "\n\nClient Added Succesfully! Do You Want To Add More Clients? ";
		cin >> AddMore;
	} while (tolower(AddMore) == 'y');

}

string ReadString() {

	string S1;

	cout << "Please Enter Account Number : ";
	getline(cin >> ws, S1);

	return S1;
}

void PrintRecord(stClient Client) {

	cout << "\nThe Following Are The Client Detailes : \n";
	cout << "------------------------------------------------\n";
	cout << "AccountNumber:" << Client.AccountNumber << endl;
	cout << "PIN Code     :" << Client.PINCode << endl;
	cout << "Name         :" << Client.Name << endl;
	cout << "Phone        :" << Client.Phone << endl;
	cout << "Accout Balance :" << Client.Balance << endl;


}


bool FindClientByAccountNumber(stClient& Client, string AccountNumber, vector <stClient> vClient) {


	for (stClient& EachClient : vClient) {

		if (EachClient.AccountNumber == AccountNumber) {

			Client = EachClient;
			return true;
		}
	}

	return false;
}

bool MarkRecordIfDelete(string AccountNumber, vector <stClient>& vClient) {



	for (stClient& Line : vClient) {

		if (Line.AccountNumber == AccountNumber) {

			Line.DeleteRecord = true;
			return true;
		}

	}

	return false;
}

vector <stClient> DeleteRecordFromFile(string FileName, vector <stClient> vClient) {

	fstream MyClient;
	MyClient.open(FileName, ios::out);

	if (MyClient.is_open()) {

		string Line;
		for (stClient& Client : vClient) {

			if (Client.DeleteRecord != true) {

				MyClient << ConvertRecordToLine(Client) << endl;
			}
		}

		MyClient.close();
	}

	return vClient;
}

bool DeleteClientByAccountNumber(stClient Client, string AccountNumber) {

	char SureToDelete = 'n';
	vector <stClient> vClient = LoadClientsDataFromFile();

	if (FindClientByAccountNumber(Client, AccountNumber, vClient)) {

		PrintRecord(Client);

		cout << "\nAre You Sure To Delete This Client ? (y or n) ? ";
		cin >> SureToDelete;

		if (tolower(SureToDelete) == 'y') {
			MarkRecordIfDelete(AccountNumber, vClient);
			DeleteRecordFromFile(ClientsFileName, vClient);

			vClient = LoadClientsDataFromFile();

			cout << "\nClient Deleted Succesfully!" << endl;
		}

		return true;

	}
	else {
		cout << "\nClient With Account Number (" << AccountNumber << ") Not Found!\n";
	}

	return false;
}

void ReadTheUpdatedRecord(stClient& EachClient, string AccountNumber) {

	EachClient.AccountNumber = AccountNumber;

	cout << "Enter PIN Code : ";
	getline(cin >> ws, EachClient.PINCode);


	cout << "Enter Name : ";
	getline(cin, EachClient.Name);


	cout << "Enter Phone : ";
	getline(cin, EachClient.Phone);


	cout << "Enter Balance : ";
	cin >> EachClient.Balance;


}


vector <stClient> SaveTheUpdatedDataToFile(string FileName, vector <stClient> vClients) {

	fstream MyClient;
	MyClient.open(FileName, ios::out);

	if (MyClient.is_open()) {

		for (stClient& Client : vClients) {

			MyClient << ConvertRecordToLine(Client) << endl;
		}

		MyClient.close();
	}

	return vClients;
}

bool UpdateClientByAccountNumber(string AccountNumber, vector <stClient> vClients) {

	char UpdateData = 'n';
	stClient Client;

	if (FindClientByAccountNumber(Client, AccountNumber, vClients)) {

		PrintRecord(Client);

		cout << "\nAre You Sure You Want To Update This Client Data ? (y/n) ";
		cin >> UpdateData;

		if (tolower(UpdateData) == 'y') {

			for (stClient& EachClient : vClients) {

				if (EachClient.AccountNumber == AccountNumber) {

					ReadTheUpdatedRecord(EachClient, AccountNumber);
					break;
				}
			}

			SaveTheUpdatedDataToFile(ClientsFileName, vClients);

			vClients = LoadClientsDataFromFile();

			cout << "\nClient Updated Succesfully!\n";

			return true;
		}

	}
	else {

		cout << "\nClient With Account Number (" << AccountNumber << ") Not Found!\n";
		return false;
	}
}


bool DepositByAccountNumber(double Amount, string AccountNumber, vector <stClient> vClients) {

	char SureToDeposit = 'n';
	cout << "\nAre You Sure To Perform This Transacton ? (y/n)? ";
	cin >> SureToDeposit;

	if (tolower(SureToDeposit) == 'y') {

		for (stClient& EachClient : vClients) {

			if (EachClient.AccountNumber == AccountNumber) {
				EachClient.Balance += Amount;
				cout << "\nDone Succesfully. The Updated Balance Is : " << EachClient.Balance << endl;
				SaveTheUpdatedDataToFile(ClientsFileName, vClients);
				return true;
			}
		}
	}

	return false;

}


void ShowDepositScreen() {

	cout << "\n------------------------------------------\n";
	cout << "\t\tDeposit Screen";
	cout << "\n------------------------------------------\n";

	string AccountNumber = ReadString();
	stClient Client;
	vector <stClient> vClients = LoadClientsDataFromFile();

	while (!FindClientByAccountNumber(Client, AccountNumber, vClients)) {

		cout << "\nClient with [" << AccountNumber << "] Does Not Exist!\n";
		AccountNumber = ReadString();
	}

	PrintRecord(Client);

	double Amount = 0;
	cout << "\nPlease Enter Deposit Amount? ";
	cin >> Amount;

	DepositByAccountNumber(Amount, AccountNumber, vClients);
}



void ShowWhithdrawScreen() {

	cout << "\n------------------------------------------\n";
	cout << "\t\tDeposit Screen";
	cout << "\n------------------------------------------\n";

	string AccountNumber = ReadString();
	stClient Client;
	vector <stClient> vClients = LoadClientsDataFromFile();

	while (!FindClientByAccountNumber(Client, AccountNumber, vClients)) {

		cout << "\nClient with [" << AccountNumber << "] Does Not Exist!\n";
		AccountNumber = ReadString();
	}

	PrintRecord(Client);

	double Amount = 0;
	cout << "\nPlease Enter Withdaraw Amount? ";
	cin >> Amount;

	while (Client.Balance < Amount) {
		cout << "\nAmount Exceeds The Balance, You Can Withdraw Up To "
			<< Client.Balance << endl;
		cout << "\nPlease Enter Another Amount? ";
		cin >> Amount;
	}

	DepositByAccountNumber(Amount * -1, AccountNumber, vClients);

}




void PrintTotalBalanceRecord(stClient ClientData) {

	cout << "|" << setw(15) << left << ClientData.AccountNumber;
	cout << "|" << setw(40) << left << ClientData.Name;
	cout << "|" << setw(12) << left << ClientData.Balance;

}


void ShowTotalBlalancesTable() {

	vector <stClient> vClients = LoadClientsDataFromFile();

	cout << "\n\t\t\t\t\tBalances List (" << vClients.size() << ") Client(s)\t\t\t\t";
	cout << "\n__________________________________________________________________";
	cout << "______________________________\n";

	cout << "|" << setw(15) << left << "Account Number";
	cout << "|" << setw(40) << left << "Client Name";
	cout << "|" << setw(12) << left << "Balance";

	cout << "\n__________________________________________________________________";
	cout << "______________________________\n";

	double TotalBalancesSum = 0;

	for (stClient& ClientData : vClients) {

		PrintTotalBalanceRecord(ClientData);
		cout << endl;
		TotalBalancesSum += ClientData.Balance;
	}


	cout << "\n__________________________________________________________________";
	cout << "______________________________\n";

	cout << "\n\t\t\t\t\tTotalBalances = " << TotalBalancesSum << endl;

}

void ShowTotalBalancesScreen() {

	ShowTotalBlalancesTable();
}

void GoBackToTransactionsMenu(stUser CurrentUser) {

	cout << "\nPress Any Key To Go Back To Transactions Menu ... ";
	system("pause>0");
	system("cls");
	ShowTransactionsMenu(CurrentUser);
}

short ReadTransactionsMenuOption() {

	short TChoice = 0;
	cout << "Choose What do You Want to Do ? ";
	cin >> TChoice;

	return TChoice;
}

void PerformTransactionsMenuOption(stUser CurrentUser, enTransactionsMenuOptions TransactionOption) {

	switch (TransactionOption) {

	case(enTransactionsMenuOptions::eDeposit):
		system("cls");
		ShowDepositScreen();
		GoBackToTransactionsMenu(CurrentUser);
		break;

	case(enTransactionsMenuOptions::eWithDraw):
		system("cls");
		ShowWhithdrawScreen();
		GoBackToTransactionsMenu(CurrentUser);
		break;

	case(enTransactionsMenuOptions::eTotalBalances):
		system("cls");
		ShowTotalBalancesScreen();
		GoBackToTransactionsMenu(CurrentUser);
		break;

	case(enTransactionsMenuOptions::eBackToMainMenu):
		system("cls");
		ShowMainMenu(CurrentUser);
		break;
	}
}

void ShowTransactionsMenu(stUser CurrentUser) {

	system("cls");
	cout << "============================================\n";
	cout << "\tTransactions Menu Screen\n";
	cout << "============================================\n";
	cout << "\t[1] Deposit.\n";
	cout << "\t[2] Withdraw.\n";
	cout << "\t[3] Total Balances.\n";
	cout << "\t[4] Main Menu.\n";
	cout << "============================================\n";

	PerformTransactionsMenuOption(CurrentUser, (enTransactionsMenuOptions)ReadTransactionsMenuOption());
}

void ShowAddNewClientsScreen() {

	cout << "-----------------------------------\n";
	cout << "\tAdd New Client Screen\n";
	cout << "-----------------------------------\n";

	AddNewClients();

}

void ShowDeleteClientScreen() {

	cout << "-----------------------------------\n";
	cout << "\tDelete Client Screen\n";
	cout << "-----------------------------------\n";

	stClient Client;
	string AccountNumber = ReadString();

	DeleteClientByAccountNumber(Client, AccountNumber);

}

void ShowUpdateClientScreen() {

	cout << "-----------------------------------\n";
	cout << "\tUpdate Client Screen\n";
	cout << "-----------------------------------\n";

	vector <stClient> vClients = LoadClientsDataFromFile();
	string AccountNumber = ReadString();

	UpdateClientByAccountNumber(AccountNumber, vClients);
}

void ShowFindClientScreen() {

	cout << "-----------------------------------\n";
	cout << "\tUpdate Client Screen\n";
	cout << "-----------------------------------\n";

	string AccountNumber = ReadString();
	stClient Client;
	vector <stClient> vClients = LoadClientsDataFromFile();

	if (FindClientByAccountNumber(Client, AccountNumber, vClients)) {

		PrintRecord(Client);
	}
	else {
		cout << "Client Not Found!\n";
	}

}

void ShowEndScreen() {

	cout << "-----------------------------------\n";
	cout << "\tProgram Ends :-)\n";
	cout << "-----------------------------------\n";
}


void GoBackToMainMenu(stUser CurrentUser) {

	cout << "\nPress Any Key To Go Back To Main Menu ... ";
	system("pause>0");
	system("cls");
	ShowMainMenu(CurrentUser);
}

short ReadMainMenuOption() {

	short Choice = 0;
	cout << "Choose What Do You Want to Do : ";
	cin >> Choice;

	return Choice;
}

void ShowAccessDeniedMessage() {

	cout << "\n-------------------------------------------\n";
	cout << "Access Denied,\n";
	cout << "You Don't Have Permission To Do This,\n";
	cout << "Please Contact Your Admin.\n";
	cout << "-------------------------------------------\n";
}

void PerformMainMenuOption(stUser CurrentUser, enMainMenuOptions MainMenuOption) {

	switch (MainMenuOption) {

	case(enMainMenuOptions::eListClients):
		if (CurrentUser.Permissions & pShowList) {
			system("cls");
			ShowClientsDataTable();
			GoBackToMainMenu(CurrentUser);
		}
		else {
			system("cls");
			ShowAccessDeniedMessage();
			GoBackToMainMenu(CurrentUser);
		}
		break;


	case(enMainMenuOptions::eAddNewClient):
		if (CurrentUser.Permissions & pAddNew) {
			system("cls");
			ShowAddNewClientsScreen();
			GoBackToMainMenu(CurrentUser);
		}
		else {
			system("cls");
			ShowAccessDeniedMessage();
			GoBackToMainMenu(CurrentUser);
		}
		break;

	case(enMainMenuOptions::eDeleteClient):
		if (CurrentUser.Permissions & pDelete) {
			system("cls");
			ShowDeleteClientScreen();
			GoBackToMainMenu(CurrentUser);
		}
		else {
			system("cls");
			ShowAccessDeniedMessage();
			GoBackToMainMenu(CurrentUser);
		}
		break;

	case(enMainMenuOptions::eUpdateClient):
		if (CurrentUser.Permissions & pUpdate) {
			system("cls");
			ShowUpdateClientScreen();
			GoBackToMainMenu(CurrentUser);
		}
		else {
			system("cls");
			ShowAccessDeniedMessage();
			GoBackToMainMenu(CurrentUser);
		}
		break;

	case(enMainMenuOptions::eFindClient):
		if (CurrentUser.Permissions & pFind) {
			system("cls");
			ShowFindClientScreen();
			GoBackToMainMenu(CurrentUser);
		}
		else {
			system("cls");
			ShowAccessDeniedMessage();
			GoBackToMainMenu(CurrentUser);
		}
		break;

	case(enMainMenuOptions::eTransactions):
		if (CurrentUser.Permissions & pTransactions) {
			system("cls");
			ShowTransactionsMenu(CurrentUser);
		}
		else {
			system("cls");
			ShowAccessDeniedMessage();
			GoBackToMainMenu(CurrentUser);
		}
		break;

	case(enMainMenuOptions::eManageUsers):
		if (CurrentUser.Permissions & pManageUsers) {
			system("cls");
			ShowManageUsersScreen(CurrentUser);
		}
		else {
			system("cls");
			ShowAccessDeniedMessage();
			GoBackToMainMenu(CurrentUser);
		}
		break;

	case(enMainMenuOptions::eLogOut):
		system("cls");
		ShowLoginScreen(CurrentUser);
		break;
	}
}

void ShowMainMenu(stUser CurrentUser) {

	system("cls");
	cout << "============================================\n";
	cout << "\t\tMain Menu Screen\n";
	cout << "============================================\n";
	cout << "\t[1]Show Client List.\n";
	cout << "\t[2]Add New Client.\n";
	cout << "\t[3]Delete Client.\n";
	cout << "\t[4]Update Client Info.\n";
	cout << "\t[5]Find Client.\n";
	cout << "\t[6]Transactions.\n";
	cout << "\t[7]Manage Users.\n";
	cout << "\t[8]Logout.\n";
	cout << "============================================\n";

	PerformMainMenuOption(CurrentUser, (enMainMenuOptions)ReadMainMenuOption());
}



stUser ConvertUsersLineToRecord(string stLine, string Separator = "#//#") {

	stUser User;
	vector <string> vLine = SplitText(stLine, Separator);

	User.UserName = vLine[0];
	User.Password = vLine[1];
	User.Permissions = stoi(vLine[2]);
	
	return User;

}

vector <stUser> LoadUsersDataFromFile() {

	vector <stUser> vUser;
	stUser MyUser;

	fstream Users;
	Users.open("Users.txt", ios::in);

	if (Users.is_open()) {

		string Line;

		while (getline(Users, Line)) {

			MyUser = ConvertUsersLineToRecord(Line, "#//#");
			vUser.push_back(MyUser);
		}

		Users.close();
	}

	return vUser;
}

string ReadUsername() {

	string Username = "";
	cout << "Enter Username? ";
	getline(cin >> ws, Username);

	return Username;
}

string ReadPassword() {

	string Password = "";
	cout << "Enter Password? ";
	getline(cin >> ws, Password);

	return Password;
}

bool FindUserByUserName(stUser &User, string UserName, vector <stUser> vUser) {

	for (stUser EachUser : vUser) {

		if (EachUser.UserName == UserName) {
			User = EachUser;
			return true;
		}
	}

	return false;
}

void GoBackToManageUsersMenu(stUser CurrentUser) {

	cout << "\nPress Any Key To Go Back To Manage Users Menu ... ";
	system("pause>0");
	system("cls");
	ShowManageUsersScreen(CurrentUser);
}


void PrintUserTableRecord(stUser UserData) {

	cout << "|" << setw(15) << left << UserData.UserName;
	cout << "|" << setw(10) << left << UserData.Password;
	cout << "|" << setw(40) << left << UserData.Permissions;
	
}

void ShowUsersDataTable() {

	vector <stUser> vUser = LoadUsersDataFromFile();

	cout << "\n\t\t\t\t\tUsers List (" << vUser.size() << ") User(s)\t\t\t\t";
	cout << "\n__________________________________________________________________";
	cout << "______________________________\n";

	cout << "|" << setw(15) << left << "Username";
	cout << "|" << setw(10) << left << "Password";
	cout << "|" << setw(40) << left << "Permissions";

	cout << "\n__________________________________________________________________";
	cout << "______________________________\n";

	for (stUser& UserData : vUser) {

		PrintUserTableRecord(UserData);
		cout << endl;
	}


	cout << "\n__________________________________________________________________";
	cout << "______________________________\n";


}

short ReadPermissions() {

	char Answer = 'y';
	short Permissions = 0;

	cout << "\nDo You Want to Give Full Access? (Y/N)? ";
	cin >> Answer;

	if (tolower(Answer) == 'n') {

		cout << "\n\nDo You Want to Give Access To : \n";
		cout << "\nShow Client List? (y/n)?";
		cin >> Answer;
		if (tolower(Answer) == 'y') {
			Permissions = Permissions | pShowList;
		}
		cout << "\n\nAdd New Client? y/n? ";
		cin >> Answer;
		if (tolower(Answer) == 'y') {
			Permissions = Permissions | pAddNew;
		}
		cout << "\n\nDelete Client? y/n? ";
		cin >> Answer;
		if (tolower(Answer) == 'y') {
			Permissions = Permissions | pDelete;
		}
		cout << "\n\nUpdate Client? y/n? ";
		cin >> Answer;
		if (tolower(Answer) == 'y') {
			Permissions = Permissions | pUpdate;
		}
		cout << "\n\nFind Client? y/n? ";
		cin >> Answer;
		if (tolower(Answer) == 'y') {
			Permissions = Permissions | pFind;
		}
		cout << "\n\nTransactions? y/n? ";
		cin >> Answer;
		if (tolower(Answer) == 'y') {
			Permissions = Permissions | pTransactions;
		}
		cout << "\n\nManage Users? y/n? ";
		cin >> Answer;
		if (tolower(Answer) == 'y') {
			Permissions = Permissions | pManageUsers;
		}
	}
	else if (tolower(Answer) == 'y') {
		Permissions = -1;
	}

	return Permissions;

}

stUser ReadNewUserData() {

	vector <stUser> vUser = LoadUsersDataFromFile();
	stUser User;
	char Answer = 'y';

	cout << "Enter Username : ";
	getline(cin >> ws, User.UserName);

	while (FindUserByUserName(User, User.UserName, vUser)) {

		cout << "\nUser With [" << User.UserName << "] Already Exisits ";
		cout << "Enter Another Username : ";
		getline(cin, User.UserName);
	}


	cout << "Enter Password : ";
	getline(cin, User.Password);

	User.Permissions = ReadPermissions();
	
	return User;
}

string ConvertUserRecordToLine(stUser User, string Separator = "#//#") {

	string RecordsLine = "";

	RecordsLine += User.UserName + Separator;
	RecordsLine += User.Password + Separator;
	RecordsLine += to_string(User.Permissions);

	return RecordsLine;
}

string AddNewUser() {


	string stringUser = "";

	stringUser = ConvertUserRecordToLine(ReadNewUserData());
	AddLineToFile(stringUser, UsersFileName);

	return stringUser;

}

void AddNewUsers() {

	
	char AddMore = 'y';

	do {

		cout << "\nAdding New User : \n\n";

		AddNewUser();

		cout << "\n\nUser Added Succesfully! Do You Want To Add More Users? ";
		cin >> AddMore;
	} while (tolower(AddMore) == 'y');

}

bool MarkUserRecordIfDelete(string UserName, vector <stUser>& vUser) {



	for (stUser& Line : vUser) {

		if (Line.UserName == UserName) {

			Line.DeleteRecord = true;
			return true;
		}

	}

	return false;
}

vector <stUser> DeleteUserRecordFromUserFile(string FileName, vector <stUser> vUser) {

	fstream MyUser;
	MyUser.open(FileName, ios::out);

	if (MyUser.is_open()) {

		string Line;
		for (stUser& User : vUser) {

			if (User.DeleteRecord != true) {

				MyUser << ConvertUserRecordToLine(User) << endl;
			}
		}

		MyUser.close();
	}

	return vUser;
}

void PrintUsersRecord(stUser User) {

	cout << "\nThe Following Are The User Detailes : \n";
	cout << "------------------------------------------------\n";
	cout << "User Name    :" << User.UserName << endl;
	cout << "Password     :" << User.Password << endl;
	cout << "Permissions  :" << User.Permissions << endl;
	
}

bool DeleteUserByUserName(stUser User, string UserName) {

	char SureToDelete = 'n';
	vector <stUser> vUser = LoadUsersDataFromFile();

	if (FindUserByUserName(User, UserName, vUser)) {

		PrintUsersRecord(User);

		cout << "\nAre You Sure To Delete This User ? (y or n) ? ";
		cin >> SureToDelete;

		if (tolower(SureToDelete) == 'y') {
			MarkUserRecordIfDelete(UserName, vUser);
			DeleteUserRecordFromUserFile(UsersFileName, vUser);

			vUser = LoadUsersDataFromFile();

			cout << "\nUser Deleted Succesfully!" << endl;
		}

		return true;

	}
	else {
		cout << "\nUser With Username [" << UserName << "] Not Found!\n";
	}

	return false;
}

void ReadTheUpdatedUserRecord(stUser& EachUser, string UserName) {

	EachUser.UserName = UserName;

	cout << "Enter Password : ";
	cin.ignore();
	getline(cin, EachUser.Password);

	EachUser.Permissions = ReadPermissions();
}

vector <stUser> SaveTheUpdatedUserDataToFile(string FileName, vector <stUser> vUser) {

	fstream MyUser;
	MyUser.open(FileName, ios::out);

	if (MyUser.is_open()) {

		for (stUser& User : vUser) {

			MyUser << ConvertUserRecordToLine(User) << endl;
		}

		MyUser.close();
	}

	return vUser;
}

bool UpdateUserByUserName(string UserName, vector <stUser> vUser) {

	char UpdateData = 'n';
	stUser User;

	if (FindUserByUserName(User, UserName, vUser)) {

		PrintUsersRecord(User);

		cout << "\nAre You Sure You Want To Update This User Data ? (y/n) ";
		cin >> UpdateData;

		if (tolower(UpdateData) == 'y') {

			for (stUser& EachUser : vUser) {

				if (EachUser.UserName == UserName) {

					ReadTheUpdatedUserRecord(EachUser, UserName);
					break;
				}
			}

			SaveTheUpdatedUserDataToFile(UsersFileName, vUser);

			vUser = LoadUsersDataFromFile();

			cout << "\nUser Updated Succesfully!\n";

			return true;
		}

	}
	else {

		cout << "\nUser With Username [" << UserName << "] Not Found!\n";
		return false;
	}
}

void ShowAddNewUsersScreen() {

	cout << "-----------------------------------\n";
	cout << "\tAdd New User Screen\n";
	cout << "-----------------------------------\n";

	AddNewUsers();

}

void ShowDeleteUserScreen() {

	cout << "-----------------------------------\n";
	cout << "\tDelete User Screen\n";
	cout << "-----------------------------------\n";

	stUser User;
	string UserName = ReadUsername();

	if (UserName == "Admin") 
		cout << "\n\nYou Cannot Delete This User\n\n";
	else 
		DeleteUserByUserName(User, UserName);
}

void ShowUpdateUserScreen() {

	cout << "-----------------------------------\n";
	cout << "\tUpdate User Screen\n";
	cout << "-----------------------------------\n";

	vector <stUser> vUser = LoadUsersDataFromFile();
	string UserName = ReadUsername();

	if (UserName == "Admin")
		cout << "\n\nYou Cannot Update This User\n\n";
	else
		UpdateUserByUserName(UserName, vUser);

}

void ShowFindUserScreen() {

	cout << "-----------------------------------\n";
	cout << "\tFind User Screen\n";
	cout << "-----------------------------------\n";

	stUser User;
	vector <stUser> vUser = LoadUsersDataFromFile();
	string UserName = ReadUsername();

	if (FindUserByUserName(User, UserName, vUser)) {
		PrintUsersRecord(User);
	}
	else {
		cout << "User Not Found!\n";
	}
}

short ReadManageUsersMenuChoice() {

	short ManageChoice = 0;
	cout << "Choose What Do You Want to Do : ";
	cin >> ManageChoice;

	return ManageChoice;
}




void PerformManageUsersScreenChoice(stUser CurrentUser, enManageUsersOptions UsersMenuOption) {

	switch (UsersMenuOption) {
	case(enManageUsersOptions::eListUsers):
		system("cls");
		ShowUsersDataTable();
		GoBackToManageUsersMenu(CurrentUser);
		break;

	case(enManageUsersOptions::eAddNewUser):
		system("cls");
		ShowAddNewUsersScreen();
		GoBackToManageUsersMenu(CurrentUser);
		break;

	case(enManageUsersOptions::eDeleteUser):
		system("cls");
		ShowDeleteUserScreen();
		GoBackToManageUsersMenu(CurrentUser);
		break;

	case(enManageUsersOptions::eUpdateUser):
		system("cls");
		ShowUpdateUserScreen();
		GoBackToManageUsersMenu(CurrentUser);
		break;

	case(enManageUsersOptions::eFindUser):
		system("cls");
		ShowFindUserScreen();
		GoBackToManageUsersMenu(CurrentUser);
		break;

	case(enManageUsersOptions::eMainMenu):
		system("cls");
		ShowMainMenu(CurrentUser);
	}
}

void ShowManageUsersScreen(stUser CurrentUser) {

	system("cls");
	cout << "============================================\n";
	cout << "\tManage Users Menu Screen\n";
	cout << "============================================\n";
	cout << "\t[1]List Users.\n";
	cout << "\t[2]Add New User.\n";
	cout << "\t[3]Delete User.\n";
	cout << "\t[4]Update User.\n";
	cout << "\t[5]Find User.\n";
	cout << "\t[6]MainMenu.\n";
	cout << "============================================\n";

	PerformManageUsersScreenChoice(CurrentUser, (enManageUsersOptions)ReadManageUsersMenuChoice());
}

stUser PerformLogin() {

	stUser User;
	string Username = ReadUsername();
	string Password = ReadPassword();

	vector <stUser> vUser = LoadUsersDataFromFile();

	while (!FindUserByUserName(User, Username, vUser) || User.Password != Password) {

		cout << "Invalid Username/ Password!" << endl;
		Username = ReadUsername();
		Password = ReadPassword();
	}

	return User;
}

void ShowLoginScreen(stUser& CurrentUser) {
	system("cls");

	cout << "-----------------------------------\n";
	cout << "\t\tLogin Screen\n";
	cout << "-----------------------------------\n";

	CurrentUser = PerformLogin();
	ShowMainMenu(CurrentUser);
}



int main() {
	stUser CurrentUser;

	ShowLoginScreen(CurrentUser);
	system("pause>0");
	return 0;
}