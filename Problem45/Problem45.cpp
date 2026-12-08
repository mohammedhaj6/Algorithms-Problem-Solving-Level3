#include <iostream>
#include <string>
#include <cctype>

using namespace std;

struct stClientData
{
	string accountNumber;
	string pinCode;
	string name;
	string phone;
	double accountBalance = 0.0;

};



stClientData readClientDataFromUser() {
	stClientData client;

	cout << "\nEnter Account Number ? ";
	getline(cin, client.accountNumber);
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


string convertRecordToLine(stClientData &client,string sparetor = "#//#") {

	string line = "";

	line += client.accountNumber + sparetor;
	line += client.pinCode + sparetor;
	line += client.name + sparetor;
	line += client.phone + sparetor;
	line +=  to_string(client.accountBalance);

	return line;

}




int main() {

	cout << "Please Enter Client Data:\n";
	stClientData client = readClientDataFromUser();
	string line = convertRecordToLine(client);
	cout << "\n\nClient Record for Saving is: \n";
	cout << line << endl;


}