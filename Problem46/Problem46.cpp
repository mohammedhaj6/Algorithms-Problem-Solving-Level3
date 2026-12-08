#include <iostream>
#include <string>
#include <cctype>
#include <vector>

using namespace std;

struct stClientData
{
	string accountNumber;
	string pinCode;
	string name;
	string phone;
	double accountBalance = 0.0;

};


vector<string>spiltString(string line , string sparetor ="#//#") {
	string word;
	int pos = line.find(sparetor);
	vector<string> vRecord;
	while (pos!=string::npos) {
		word = line.substr(0,pos);
		vRecord.push_back(word);
		line.erase(0, pos + sparetor.length());
		word = "";
		 pos = line.find(sparetor);

	}
	vRecord.push_back(line);

	return vRecord;


}

stClientData convertLineToRecord(string line) {
	
	 vector<string> vRecord =  spiltString(line);
	 stClientData client;

		client.accountNumber = vRecord[0];
		client.pinCode = vRecord[1];
		client.name = vRecord[2];
		client.phone = vRecord[3];
		client.accountBalance = stod(vRecord[4]);
	
		return client;

}

void printClientCard(stClientData client) {

	cout << "\n\nThe following is the extracted client record:\n";
	cout << "\nAccout Number: " << client.accountNumber;
	cout << "\nPin Code : " << client.pinCode;
	cout << "\nName : " << client.name;
	cout << "\nPhone : " << client.phone;
	cout << "\nAccount Balance: " << client.accountBalance<<endl;

}




int main() {
	string line = "A1#//#1234#//#ahmed#//#05975233652#//#4000.000000";
	stClientData client =  convertLineToRecord(line);
	printClientCard(client);


}