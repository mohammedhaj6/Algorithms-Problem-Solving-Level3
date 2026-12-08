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
		while (getline(myFile,line)) {

			stClientData client =  convertLineToRecord(line);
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

	








int main() {


	showAllClients();

}