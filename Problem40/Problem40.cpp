#include <iostream>
#include <string>
#include<vector>


using namespace std;


string readStringFromUser() {

    string text;
    cout << "Please Enter Your String ?\n\n";
    getline(cin, text);

    return text;
}

vector<string> split(string text, char specialChar) {
    string word = "";

    vector<string> vWord;



    for (int i = 0; i < text.length(); i++) {

        if (text[i] != specialChar) {
            word += text[i];
        }
        else {

            vWord.push_back(word);
            word = "";

        }

    }
    if (word != "") {
        vWord.push_back(word);


    }

    return vWord;
}
string join(vector<string>& vText, char specialChar) {

    string text = "";

    for (int i = 0; i < vText.size(); i++) {

        text += vText[i];

        if (i < vText.size() - 1) {
            text += specialChar;
        }
    }

    return text;
}

string join(string arr[], char specialChar, int length) {

    string text = "";

    for (int i = 0; i < length; i++) {

        text += arr[i];

        if (i < length - 1) {
            text += specialChar;
        }
    }

    return text;
}






int main()
{

    vector<string> vText;



    string text = readStringFromUser();

    vText = split(text, ' ');
    cout << "\nTokens = " << vText.size() << endl << endl;

    for (string& s : vText) {
        cout << s << endl;
    }

    cout << "Vector after join :\n";
    cout << join(vText, '@') << endl;
    string arr[] = { "Mohammed", "Alhaj", "Mohammed" };
    cout << "Array after join :\n";
    cout << join(arr, '@',3) << endl;




}

