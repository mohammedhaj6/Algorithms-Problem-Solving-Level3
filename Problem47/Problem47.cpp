#include <iostream>
#include <string>
#include <cctype>
#include <vector>
#include<fstream>

using namespace std;

struct stClientData
{
	string accountNumber;
	string pinCode;
	string name;
	string phone;
	double accountBalance = 0.0;

};

const string clientsFile = "C:/Users/ETO/Desktop/Client.txt";


string convertRecordToLine(stClientData client, string sparetor = "#//#") {

	string line = "";

	line += client.accountNumber + sparetor;
	line += client.pinCode + sparetor;
	line += client.name + sparetor;
	line += client.phone + sparetor;
	line += to_string(client.accountBalance);

	return line;

}
stClientData readClientDataFromUser() {
	stClientData client;

	cout << "\nEnter Account Number ? ";
	getline(cin >> ws, client.accountNumber);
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
		
	} else
	{
		cout << "Error: File could not be opened!";
	}
	
}

void addNewClient() {

	char answer = 'n';

	do {
		system("cls");
		cout << "Adding New Client:\n";
		stClientData client =  readClientDataFromUser();
		string lineOfClient = convertRecordToLine(client);
		saveClientToFile(lineOfClient);
		cout << "\nClient Added Successfully, Do You Want To Add More Clients? ";
		cin >> answer;

	} while (answer == 'y'||answer=='Y');


}





int main() {
	

	addNewClient();

}