#include <iostream>
#include <string>
#include <cctype>
#include <vector>
#include<fstream>
#include <iomanip>
#include <cstdlib>
#include <conio.h>


using namespace std;

struct stClientData
{
	string accountNumber;
	string pinCode;
	string name;
	string phone;
	double accountBalance = 0.0;
	bool markForUpdate = false;
	bool markForDelete = false;

};

const string clientsFile = "C:/Users/ETO/Desktop/Client.txt";

void mainManueScreen();
void transactionsManueScreen();

vector<string>spiltString(string line, string sparetor = "#//#") {
	string word;
	int pos = line.find(sparetor);
	vector<string> vRecord;
	while (pos != string::npos) {
		word = line.substr(0, pos);
		vRecord.push_back(word);
		line.erase(0, pos + sparetor.length());
		word = "";
		pos = line.find(sparetor);

	}
	vRecord.push_back(line);

	return vRecord;


}

stClientData convertLineToRecord(string line) {

	vector<string> vRecord = spiltString(line);
	stClientData client;

	client.accountNumber = vRecord[0];
	client.pinCode = vRecord[1];
	client.name = vRecord[2];
	client.phone = vRecord[3];
	client.accountBalance = stod(vRecord[4]);

	return client;

}

vector<stClientData> getClientFromFile() {
	fstream myFile;
	vector<stClientData> vClients;
	myFile.open(clientsFile, ios::in);

	string line;

	if (myFile.is_open()) {
		while (getline(myFile, line)) {

			stClientData client = convertLineToRecord(line);
			vClients.push_back(client);

		}

		myFile.close();

	}

	return vClients;

}

void showAllClients() {

	vector<stClientData> vClients = getClientFromFile();

	cout << "\n\t\t\tClient List (" << vClients.size() << ") Client(s).\n\n";

	cout << "________________________________________________________________________________________________________\n";

	cout << "| " << left
		<< setw(15) << "Account Number" << "| "
		<< setw(10) << "Pin Code" << "| "
		<< setw(22) << "Client Name" << "| "
		<< setw(15) << "Phone" << "| "
		<< setw(15) << "Balance" << "|\n";

	cout << "________________________________________________________________________________________________________\n";

	for (const stClientData& client : vClients) {

		cout << "| " << left
			<< setw(15) << client.accountNumber << "| "
			<< setw(10) << client.pinCode << "| "
			<< setw(22) << client.name << "| "
			<< setw(15) << client.phone << "| "
			<< fixed << setprecision(2)
			<< setw(15) << client.accountBalance << "|\n";

		cout << "________________________________________________________________________________________________________\n";

	}

}

string convertRecordToLine(stClientData client, string sparetor = "#//#") {

	string line = "";

	line += client.accountNumber + sparetor;
	line += client.pinCode + sparetor;
	line += client.name + sparetor;
	line += client.phone + sparetor;
	line += to_string(client.accountBalance);

	return line;

}

bool isAccountNumberExists(string accountNumber) {

	vector<stClientData> vClients = getClientFromFile();


	for (stClientData c : vClients) {
		if (c.accountNumber == accountNumber) {
			return true;

		}
	}
	return false;



}

stClientData readClientDataFromUser() {
	stClientData client;

	cout << "\nEnter Account Number ? ";
	getline(cin >> ws, client.accountNumber);

	while (isAccountNumberExists(client.accountNumber)) {
		cout << "\nClient With [" << client.accountNumber << "] Already Exists, Enter Another Account Number? ";
		getline(cin >> ws, client.accountNumber);
	}
	

	cout << "\nEnter Pin Code ? ";
	getline(cin, client.pinCode);
	cout << "\nEnter Name ? ";
	getline(cin, client.name);
	cout << "\nEnter Phone ? ";
	getline(cin, client.phone);
	cout << "\nEnter Account Balance ? ";
	cin >> client.accountBalance;

	return client;

}

void saveClientToFile(string lineOfClient) {

	fstream myFile;
	myFile.open(clientsFile, ios::out | ios::app);

	if (myFile.is_open()) {

		myFile << lineOfClient << endl;

		myFile.close();

	}
	else
	{
		cout << "Error: File could not be opened!";
	}

}

void addNewClient() {

	char answer = 'n';

	do {
		
		cout << "\nAdding New Client:\n";
		stClientData client = readClientDataFromUser();
		string lineOfClient = convertRecordToLine(client);
		saveClientToFile(lineOfClient);
		cout << "\nClient Added Successfully, Do You Want To Add More Clients? ";
		cin >> answer;

	} while (answer == 'y' || answer == 'Y');


}

void printClientCard(stClientData client) {

	cout << "\n------------------------------------\n";
	cout << "       Client Information\n";
	cout << "------------------------------------\n";

	cout << "Account Number  : " << client.accountNumber << endl;
	cout << "Pin Code        : " << client.pinCode << endl;
	cout << "Client Name     : " << client.name << endl;
	cout << "Phone           : " << client.phone << endl;
	cout << "Account Balance : " << fixed << setprecision(2)
		<< client.accountBalance << endl;

	cout << "------------------------------------\n";

}

string readAccountNumberFromUser() {
	string accountNumber;
	cout << "Please Enter Your AccountNumber : ";
	cin >> accountNumber;

	return accountNumber;
}

bool findClientByAccountNumber(stClientData& client, string accountNumber) {

	vector<stClientData> vClients = getClientFromFile();


	for (stClientData c : vClients) {
		if (c.accountNumber == accountNumber) {

			client = c;
			return true;

		}
	}
	return false;



}

bool markClientForDeleted(vector <stClientData>& vClients, string accountNumber) {



	for (stClientData& c : vClients) {

		if (c.accountNumber == accountNumber) {

			c.markForDelete = true;
			return true;

		}

	}
	return false;

}

void saveClientToFileAfterDeleting(vector <stClientData>& vClients) {

	fstream myFile;


	myFile.open(clientsFile, ios::out);

	string lineOfClient;

	if (myFile.is_open()) {


		for (stClientData c : vClients) {

			if (c.markForDelete == false) {

				lineOfClient = convertRecordToLine(c);
				myFile << lineOfClient << endl;

			}

		}
		myFile.close();



	}
	else
	{
		cout << "Error: File could not be opened!";
	}


}

void deleteClientFromFile(vector <stClientData>& vClients, string accountNumber) {

	char answer = 'n';
	stClientData client;
	if (findClientByAccountNumber(client, accountNumber)) {

		printClientCard(client);
		cout << "Are You Sure You Want Delete This Client ? y/n ? ";
		cin >> answer;

		if (answer == 'y') {

			markClientForDeleted(vClients, accountNumber);
			saveClientToFileAfterDeleting(vClients);
			cout << "\n\nClient Deleted Successfully.\n";
			vClients = getClientFromFile();


		}

	}

	else
	{
		cout << "\nClient With Account Number (" << accountNumber << ") Not Found !\n";
	}





}

stClientData changeClientData(string accountNumber) {


	stClientData Client;
	Client.accountNumber = accountNumber;
	cout << "\n\nEnter PinCode? ";
	getline(cin >> ws, Client.pinCode);
	cout << "Enter Name? ";
	getline(cin, Client.name);
	cout << "Enter Phone? ";
	getline(cin, Client.phone);
	cout << "Enter AccountBalance? ";
	cin >> Client.accountBalance;
	return Client;


}

bool markClientForUpdate(vector <stClientData>& vClients, string accountNumber) {



	for (stClientData& c : vClients) {

		if (c.accountNumber == accountNumber) {

			c.markForUpdate = true;
			return true;

		}

	}
	return false;

}

void saveClientToFileAfterUpdating(vector <stClientData>& vClients) {

	fstream myFile;


	myFile.open(clientsFile, ios::out);

	string lineOfClient;

	if (myFile.is_open()) {


		for (stClientData c : vClients) {



			lineOfClient = convertRecordToLine(c);
			myFile << lineOfClient << endl;





		}
		myFile.close();



	}
	else
	{
		cout << "Error: File could not be opened!";
	}


}

void UpdateClientFromFile(vector <stClientData>& vClients, string accountNumber) {

	char answer = 'n';
	stClientData client;
	if (findClientByAccountNumber(client, accountNumber)) {
		markClientForUpdate(vClients, accountNumber);

		printClientCard(client);
		cout << "Are You Sure You Want Update This Client ? y/n ? ";
		cin >> answer;

		if (answer == 'y') {


			for (stClientData& c : vClients) {

				if (c.markForUpdate == true) {
					c = changeClientData(accountNumber);

				}

			}



			saveClientToFileAfterUpdating(vClients);
			cout << "\n\nClient Updated Successfully.\n";
			vClients = getClientFromFile();


		}

	}

	else
	{
		cout << "\nClient With Account Number (" << accountNumber << ") Not Found !\n";
	}





}

void deposit(vector <stClientData>& vClients, string accountNumber) {

	stClientData client;
	if (findClientByAccountNumber(client, accountNumber)) {


		printClientCard(client);
		double depositAmount = 0.0;
		cout << "Please Enter Deposit Amount ? ";
		cin >> depositAmount;
		char answer = 'n';
		cout << "Are You Sure You Want Perform This Transaction? y/n ?";
		cin >> answer;


		if (answer == 'y') {


			for (stClientData& c : vClients) {

				if (c.accountNumber == accountNumber) {

					c.accountBalance += depositAmount;
					cout << "\n\nDone Successfully :-) , New Balance: " << c.accountBalance << "\n";
					break;
				}

			}



			saveClientToFileAfterUpdating(vClients);

			vClients = getClientFromFile();


		}
		

	}

	else
	{
		cout << "\nClient With Account Number (" << accountNumber << ") Not Found !\n";
	}



}

void withdraw(vector <stClientData>& vClients, string accountNumber) {


	stClientData client;
	char answer = 'n';
	double WithdrawAmount = 0.0;
	if (findClientByAccountNumber(client, accountNumber)) {


		printClientCard(client);
	
		cout << "Please Enter Withdraw Amount ? ";
		cin >> WithdrawAmount;
	



			for (stClientData& c : vClients) {

				if (c.accountNumber == accountNumber) {

					while (c.accountBalance < WithdrawAmount) {
						cout << "Amount Exceeds The Balance , You Can Withdraw Up To : "<<c.accountBalance <<endl;
						cout << "Please Enter Another Amount ? ";
						cin >> WithdrawAmount;
					
					}

					cout << "Are You Sure You Want Perform This Transaction? y/n ?";
					cin >> answer;

					if (answer == 'y') {
						
					c.accountBalance -= WithdrawAmount;
					cout << "\n\nDone Successfully :-) , New Balance: " << c.accountBalance << "\n";
					break;
				}

			}



			     


		}
			saveClientToFileAfterUpdating(vClients);

			vClients = getClientFromFile();

	}

	else
	{
		cout << "\nClient With Account Number (" << accountNumber << ") Not Found !\n";
	}




}

void showTotalBalncesList() {
	vector<stClientData> vClients = getClientFromFile();

	cout << "\n\t\t\t Balances List (" << vClients.size() << ") Client(s).\n\n";

	cout << "________________________________________________________________________________________________________\n";

	cout << "| " << left
		<< setw(15) << "Account Number" << "| "
		
		<< setw(22) << "Client Name" << "| "
		
		<< setw(15) << "Balance" << "\n";

	cout << "________________________________________________________________________________________________________\n";
	double totalBalances = 0.0;
	for (const stClientData& client : vClients) {

		cout << "| " << left
			<< setw(15) << client.accountNumber << "| "
			<< setw(22) << client.name << "| "
			<< fixed << setprecision(2)
			<< setw(15) <<   client.accountBalance << "\n";

		cout << "________________________________________________________________________________________________________\n";


	

		totalBalances += client.accountBalance;


		
	}
	cout << "\n\n\t\t\t Total Balances = " << totalBalances << endl;
}

void transactionsManueScreen() {
	system("cls");
	int chooseT;
	cout << "-----------------------------------------\n";
	cout << "-----------------------------------------\n";
	cout << "\t Transactions Manue Screen \n";
	cout << "-----------------------------------------\n";
	cout << "-----------------------------------------\n";

	cout << "\t [1] Deposit.\n";
	cout << "\t [2] Withdraw.\n";
	cout << "\t [3] Total Balances.\n";
	cout << "\t [4] Main Manue.\n";
	cout << "-----------------------------------------\n";
	cout << "-----------------------------------------\n";
	cout << "Choose What Do You Want To Do ? [1 to 4]? ";
	cin >> chooseT;

	while (true) {
		if (chooseT == 1) {
			system("cls");
			cout << "-----------------------------------------\n";
			cout << "\t Deposit Screen\n";
			cout << "-----------------------------------------\n";
			vector <stClientData> vClients = getClientFromFile();

			string accountNumber = readAccountNumberFromUser();
			deposit(vClients,accountNumber);
			break;

		}
		else if (chooseT == 2) {
			system("cls");
			cout << "-----------------------------------------\n";
			cout << "\t Withdraw Screen\n";
			cout << "-----------------------------------------\n";
			vector <stClientData> vClients = getClientFromFile();

			string accountNumber = readAccountNumberFromUser();
			withdraw(vClients, accountNumber);
			break;


		}
		else if (chooseT == 3) {
			system("cls");
			showTotalBalncesList();
			break;



		}
		else if (chooseT == 4) {
			
			mainManueScreen();
		}


	}
	cout << "\n\nPress any key to go back to main manue...";
	_getch();
	transactionsManueScreen();

}

void mainManueScreen() {
	system("cls");
	int choose;

	cout << "-----------------------------------------------\n";
	cout << "-----------------------------------------------\n";
	cout << "\t\t Main Manue Screen\n";
	cout << "-----------------------------------------------\n";
	cout << "-----------------------------------------------\n";
	cout << "\t [1] Show Client List.\n";
	cout << "\t [2] Add New Client.\n";
	cout << "\t [3] Delete Client.\n";
	cout << "\t [4] Update Client Info.\n";
	cout << "\t [5] Find Client.\n";
	cout << "\t [6] Transactions.\n";
	cout << "\t [7] Exit.\n";
	cout << "-----------------------------------------------\n";
	cout << "-----------------------------------------------\n";

	cout << "Choose What Do You Want To Do ? [1 to 6]? ";
	cin >> choose;

	while (true) {



		if (choose == 1) {

			system("cls");
			showAllClients();
			break;


		}
		else if (choose == 2) {
			system("cls");
			cout << "-----------------------------------------\n";
			cout << "\t Add New Clients Screen\n";
			cout << "-----------------------------------------\n";

			addNewClient();
			break;
			


		}
		else if (choose == 3) {
			system("cls");
			cout << "-----------------------------------------\n";
			cout << "\t Delete Client Screen\n";
			cout << "-----------------------------------------\n";

			vector <stClientData> vClients = getClientFromFile();

			string accountNumber = readAccountNumberFromUser();

			deleteClientFromFile(vClients, accountNumber);
			break;
		}
		else if (choose == 4) {
			system("cls");
			cout << "-----------------------------------------\n";
			cout << "\t Update Client Info Screen\n";
			cout << "-----------------------------------------\n";
			vector <stClientData> vClients = getClientFromFile();

			string accountNumber = readAccountNumberFromUser();

			UpdateClientFromFile(vClients, accountNumber);
			break;
		}
		else if (choose == 5) {
			system("cls");
			cout << "-----------------------------------------\n";
			cout << "\t Find Client Screen\n";
			cout << "-----------------------------------------\n";
			string accountNumber = readAccountNumberFromUser();
			stClientData client;

			if (findClientByAccountNumber(client, accountNumber)) {
				printClientCard(client);
				break;

			}
			else
			{
				cout << "\nClient With Account Number (" << accountNumber << ") Not Found !\n";
				break;
			}

		}
		else if(choose == 6){
			system("cls");
			
			transactionsManueScreen();

		}
		else if (choose == 7) {
			system("cls");
			cout << "-----------------------------------------\n";
			cout << "\t Program Ends :-)\n";
			cout << "-----------------------------------------\n";
			exit(0);



		}



	}

	cout << "\n\nPress any key to go back to main manue...";
	_getch();
	mainManueScreen();
}





int main() {
	mainManueScreen();
}