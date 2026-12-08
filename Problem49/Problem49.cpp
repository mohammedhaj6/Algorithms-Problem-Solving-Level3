#include <iostream>
#include <string>
#include <cctype>
#include <vector>
#include<fstream>
#include <iomanip>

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


bool findClientByAccountNumber(stClientData &client , string accountNumber) {

	  vector<stClientData> vClients = getClientFromFile();


	  for (stClientData c : vClients) {
		  if (c.accountNumber == accountNumber) {

			  client = c;
			  return true;

		  }
	  }
	  return false;



}





int main() {


	string accountNumber = readAccountNumberFromUser();
	stClientData client;

	if (findClientByAccountNumber(client,accountNumber)) {
		 printClientCard(client);

	}
	else
	{
		cout << "\nClient With Account Number (" << accountNumber << ") Not Found !\n";
	}




}


